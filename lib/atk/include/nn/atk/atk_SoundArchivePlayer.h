/**
 * @brief Basic sound player from a sound archive.
 */

#pragma once

#include <cstdint>

#include <nn/audio.h>

#include <nn/atk/atk_SoundPlayer.h>
#include <nn/atk/detail/atk_AdvancedWaveSoundRuntime.h>
#include <nn/atk/detail/atk_SequenceSoundRuntime.h>
#include <nn/atk/detail/atk_SoundArchiveManager.h>
#include <nn/atk/detail/atk_StreamSoundRuntime.h>
#include <nn/atk/detail/atk_WaveSoundRuntime.h>

namespace nn::atk {

class SoundArchive;
class SoundDataManager;

namespace detail {
class AddonSoundArchiveContainer;
}

class SoundArchivePlayer {
public:
    SoundArchivePlayer();

    virtual ~SoundArchivePlayer();

    bool IsAvailable() const;
    void Finalize();
    void StopAllSound(int32_t, bool);
    void DisposeInstances();

    const SoundArchive* GetSoundArchive() const;

    /// Size of the memory buffer Initialize() requires for the given archive.
    static uint64_t GetRequiredMemSize(const SoundArchive* archive);
    static uint64_t GetRequiredMemSize(const SoundArchive* archive, uint64_t userParamSize);
    static uint64_t GetRequiredMemSize(const SoundArchive* archive, uint64_t userParamSize,
                                       int32_t addonSoundArchiveCount);
    uint64_t GetRequiredStreamBufferSize(const SoundArchive* archive) const;
    uint64_t GetRequiredStreamBufferTimes(const SoundArchive* archive) const;

    nn::atk::detail::SoundArchiveManager mArchiveManager;              // 0x08
    uint32_t mSoundPlayerCount;                                        // 0x38
    uint8_t _3c[4];                                                    // 0x3c
    nn::atk::SoundPlayer* mSoundPlayers;                               // 0x40
    nn::atk::detail::SequenceSoundRuntime mSeqSoundRuntime;            // 0x48
    nn::atk::detail::WaveSoundRuntime mWaveSoundRuntime;               // 0x128
    nn::atk::detail::AdvancedWaveSoundRuntime mAdvancedWaveSound;      // 0x1a8
    nn::atk::detail::StreamSoundRuntime mStreamSoundRuntime;           // 0x1d8
    uint64_t mUserParamSize;                                           // 0x288
    uint32_t mAddonSoundArchiveCount;                                  // 0x290
    uint8_t _294[4];                                                   // 0x294
    nn::atk::detail::AddonSoundArchiveContainer* mAddonSoundArchives;  // 0x298
    nn::audio::MemoryPoolType mStreamInstanceMemoryPool;               // 0x2a0
    bool mIsStreamInstanceMemoryPoolAttached;                          // 0x2a8
    uint8_t _2a9[7];                                                   // 0x2a9
    uint8_t _2b0[8];                                                   // 0x2b0
    bool mIsWarningLoggerEnabled;                                      // 0x2b8
    bool mIsInitialized;                                               // 0x2b9
    bool mIsAdvancedWaveSoundEnabled;                                  // 0x2ba
    uint8_t _2bb[5];                                                   // 0x2bb
};
static_assert(sizeof(SoundArchivePlayer) == 0x2c0, "nn::atk::SoundArchivePlayer size mismatch");

}  // namespace nn::atk
