#include <nn/atk/atk_SoundArchivePlayer.h>

#include <nn/atk.h>

namespace nn::atk {

const SoundArchive* SoundArchivePlayer::GetSoundArchive() const {
    return mArchiveManager.mSoundArchive;
}

uint64_t SoundArchivePlayer::GetRequiredMemSize(const SoundArchive* archive) {
    return GetRequiredMemSize(archive, 0, 0);
}

uint64_t SoundArchivePlayer::GetRequiredStreamBufferSize(const SoundArchive* archive) const {
    return mStreamSoundRuntime.GetRequiredStreamBufferSize(archive);
}

uint64_t SoundArchivePlayer::GetRequiredStreamBufferTimes(const SoundArchive* archive) const {
    return detail::StreamSoundRuntime::GetRequiredStreamBufferTimes(archive);
}

}  // namespace nn::atk
