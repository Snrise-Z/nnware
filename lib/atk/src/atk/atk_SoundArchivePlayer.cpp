#include <nn/atk/atk_SoundArchivePlayer.h>

#include <nn/atk.h>
#include <nn/atk/atk_SoundSystem.h>

namespace nn::atk {

namespace {

/// Alignment of the buffers the sound archive player divides its work memory into.
constexpr uint64_t cBufferAlignment = 0x1000;

}  // namespace

const SoundArchive* SoundArchivePlayer::GetSoundArchive() const {
    return mArchiveManager.mSoundArchive;
}

uint64_t SoundArchivePlayer::GetRequiredMemSize(const SoundArchive* archive) {
    return GetRequiredMemSize(archive, 0, 0);
}

uint64_t SoundArchivePlayer::GetRequiredStreamBufferSize(const SoundArchive* archive) const {
    return mStreamSoundRuntime.GetRequiredStreamBufferSize(archive);
}

int32_t SoundArchivePlayer::GetRequiredStreamBufferTimes(const SoundArchive* archive) const {
    return detail::StreamSoundRuntime::GetRequiredStreamBufferTimes(archive);
}

bool SoundArchivePlayer::Initialize(const InitializeParam& param) {
    if (mIsInitialized || !SoundSystem::IsInitialized())
        return false;

    void* memory = param.mMemory;
    uint64_t memorySize = param.mMemorySize;
    void* streamInstanceMemory;
    uint64_t streamInstanceMemorySize;

    if (param.mIsStreamInstanceMemoryAutoAllocated) {
        // The stream sound instances are allocated from the front of the work memory.
        SoundArchive::SoundArchivePlayerInfo info;
        streamInstanceMemory = param.mMemory;
        streamInstanceMemorySize = 0;
        if (param.mSoundArchive->ReadSoundArchivePlayerInfo(&info)) {
            const uint64_t requiredSize =
                detail::StreamSoundRuntime::GetRequiredStreamInstanceSize(info.mStreamSoundCount);
            streamInstanceMemorySize =
                (requiredSize + cBufferAlignment - 1) & ~(cBufferAlignment - 1);
        }

        if (streamInstanceMemorySize != 0) {
            memory = static_cast<uint8_t*>(memory) + streamInstanceMemorySize;
            memorySize -= streamInstanceMemorySize;
            SoundSystem::AttachMemoryPool(&mStreamInstanceMemoryPool, streamInstanceMemory,
                                          streamInstanceMemorySize);
            mIsStreamInstanceMemoryPoolAttached = true;
        }
    } else {
        streamInstanceMemory = param.mStreamInstanceMemory;
        streamInstanceMemorySize = param.mStreamInstanceMemorySize;
    }

    if (!SetupMram(param.mSoundArchive, memory, memorySize, param.mUserParamSize,
                   param.mAddonSoundArchiveCount, streamInstanceMemory, streamInstanceMemorySize))
        return false;

    if (!mStreamSoundRuntime.SetupStreamBuffer(param.mSoundArchive, param.mStreamBuffer,
                                               param.mStreamBufferSize))
        return false;

    mArchiveManager.Initialize(param.mSoundArchive, param.mSoundDataManager);
    mSeqSoundRuntime.mArchiveManager = &mArchiveManager;

    if (param.mStreamCache != nullptr) {
        if (!mStreamSoundRuntime.SetupStreamCacheBuffer(param.mSoundArchive, param.mStreamCache,
                                                        param.mStreamCacheSize))
            return false;
    }

    mIsInitialized = true;
    return true;
}

}  // namespace nn::atk
