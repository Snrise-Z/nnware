/**
 * @brief Basic sound player from a sound archive.
 */

#pragma once

#include <cstdint>

#include <nn/audio.h>

#include <nn/atk/atk_SoundPlayer.h>
#include <nn/atk/atk_SoundStartable.h>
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

class SoundArchivePlayer : public SoundStartable {
public:
    /// Buffers and archives the sound archive player is initialized with.
    struct InitializeParam {
        const SoundArchive* mSoundArchive;          // 0x00
        const SoundDataManager* mSoundDataManager;  // 0x08
        void* mMemory;                              // 0x10
        uint64_t mMemorySize;                       // 0x18
        void* mStreamBuffer;                        // 0x20
        uint64_t mStreamBufferSize;                 // 0x28
        void* mStreamCache;                         // 0x30
        uint64_t mStreamCacheSize;                  // 0x38
        bool mIsStreamInstanceMemoryAutoAllocated;  // 0x40
        uint8_t _41[7];                             // 0x41
        void* mStreamInstanceMemory;                // 0x48
        uint64_t mStreamInstanceMemorySize;         // 0x50
        uint64_t mUserParamSize;                    // 0x58
        int32_t mAddonSoundArchiveCount;            // 0x60
        uint8_t _64[4];                             // 0x64
    };
    static_assert(sizeof(InitializeParam) == 0x68,
                  "nn::atk::SoundArchivePlayer::InitializeParam size mismatch");

    SoundArchivePlayer();

    virtual ~SoundArchivePlayer();

    /// Sets up the sound with the given id on the given handle. The result is a StartResult
    /// widened to the type the SoundStartable interface uses.
    uint64_t detail_SetupSound(nn::atk::SoundHandle* handle, uint32_t id, bool holdFlag,
                               const char* soundName,
                               nn::atk::SoundStartable::StartInfo const* startInfo) override;

    bool IsAvailable() const;
    bool Initialize(const InitializeParam& param);
    void Finalize();
    void Update();
    void StopAllSound(int32_t, bool);
    void DisposeInstances();

    const SoundArchive* GetSoundArchive() const;

    /// Size of the memory buffer Initialize() requires for the given archive.
    static uint64_t GetRequiredMemSize(const SoundArchive* archive);
    static uint64_t GetRequiredMemSize(const SoundArchive* archive, uint64_t userParamSize);
    static uint64_t GetRequiredMemSize(const SoundArchive* archive, uint64_t userParamSize,
                                       int32_t addonSoundArchiveCount);
    uint64_t GetRequiredStreamBufferSize(const SoundArchive* archive) const;
    int32_t GetRequiredStreamBufferTimes(const SoundArchive* archive) const;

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

private:
    bool SetupMram(const SoundArchive* archive, void* memory, uint64_t memorySize,
                   uint64_t userParamSize, int32_t addonSoundArchiveCount,
                   void* streamInstanceMemory, uint64_t streamInstanceMemorySize);
};
static_assert(sizeof(SoundArchivePlayer) == 0x2c0, "nn::atk::SoundArchivePlayer size mismatch");

}  // namespace nn::atk
