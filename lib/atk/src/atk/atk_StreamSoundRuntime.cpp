#include <nn/atk/detail/atk_StreamSoundRuntime.h>

#include <nn/atk.h>

namespace nn::atk::detail {

uint64_t StreamSoundRuntime::GetRequiredStreamCacheSize(const SoundArchive* archive,
                                                        uint64_t cacheSize) {
    SoundArchive::SoundArchivePlayerInfo info;
    const bool success = archive->ReadSoundArchivePlayerInfo(&info);
    const int32_t streamSoundCount = success ? info.mStreamSoundCount : 0;
    return static_cast<uint64_t>(streamSoundCount) * cacheSize;
}

}  // namespace nn::atk::detail
