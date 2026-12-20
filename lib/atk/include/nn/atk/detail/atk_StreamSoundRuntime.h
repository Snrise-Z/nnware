/**
 * @brief Stream sound runtime information.
 */

#pragma once

#include <cstdint>

namespace nn::atk {
class SoundArchive;
}

namespace nn::atk::detail {

class StreamSoundRuntime {
public:
    StreamSoundRuntime();
    ~StreamSoundRuntime();

    void Update();
    uint64_t GetRequiredStreamBufferSize(const SoundArchive* archive) const;
    static uint64_t GetRequiredStreamBufferTimes(const SoundArchive* archive);
    /// Total stream cache size for the archive, given the cache size of one stream.
    static uint64_t GetRequiredStreamCacheSize(const SoundArchive* archive, uint64_t cacheSize);
    static uint64_t GetRequiredStreamInstanceSize(int count);
    bool SetupStreamBuffer(const SoundArchive* archive, void* buffer, uint64_t size);
    bool SetupStreamCacheBuffer(const SoundArchive* archive, void* cache, uint64_t size);

    uint8_t _0[0xA8];  // 0x00
    /// Number of stream sound instances the runtime allocates for each stream sound.
    int32_t mNumSoundSource;  // 0xA8
    uint8_t _ac[4];           // 0xAC
};
static_assert(sizeof(StreamSoundRuntime) == 0xB0,
              "nn::atk::detail::StreamSoundRuntime size mismatch");

}  // namespace nn::atk::detail
