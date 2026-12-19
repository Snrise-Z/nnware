#include <nn/atk/detail/atk_StreamSoundRuntime.h>

#include <nn/atk.h>

namespace nn::atk::detail {

uint64_t StreamSoundRuntime::GetRequiredStreamCacheSize(const SoundArchive* archive,
                                                        uint64_t cacheSize) {
    SoundArchive::SoundArchivePlayerInfo playerInfo;
    const bool readPlayerInfo = archive->ReadSoundArchivePlayerInfo(&playerInfo);
    const int32_t streamSoundCount = readPlayerInfo ? playerInfo.mStreamSoundCount : 0;
    return static_cast<uint64_t>(streamSoundCount) * cacheSize;
}

}  // namespace nn::atk::detail
