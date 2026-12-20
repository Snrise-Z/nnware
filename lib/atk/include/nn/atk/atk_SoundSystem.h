/**
 * @brief Sound system.
 */

#pragma once

#include <cstdint>

#include <nn/audio.h>

#include <nn/atk/atk_AuxBus.h>
#include <nn/atk/atk_EffectAux.h>
#include <nn/atk/atk_EffectBase.h>
#include <nn/atk/detail/HardwareManager.h>

namespace nn::atk {

class SoundSystem {
public:
    /// Settings the sound system is initialized with.
    struct SoundSystemParam {
        SoundSystemParam();

        int32_t mNumChannels;           // 0x00
        uint8_t _04[4];                 // 0x04
        uint64_t mSoundHeapSize;        // 0x08
        uint64_t mStreamReadCacheSize;  // 0x10
        uint64_t _18;                   // 0x18
        int32_t mHeapMode;              // 0x20
        uint8_t _24[4];                 // 0x24
        uint64_t mConeHeapSize;         // 0x28
        uint64_t _30;                   // 0x30
        uint8_t _38[8];                 // 0x38
        int32_t mSampleRate;            // 0x40
        int32_t _44;                    // 0x44
        int32_t mWorkerCount;           // 0x48
        int32_t _4c;                    // 0x4c
        uint8_t _50[4];                 // 0x50
        int32_t _54;                    // 0x54
        int32_t mSoundPlayerCount;      // 0x58
        int32_t mSoundPlayerCountMax;   // 0x5c
        uint8_t _60[9];                 // 0x60
        bool mEnable;                   // 0x69
        uint8_t _6a[2];                 // 0x6a
        uint8_t _6c;                    // 0x6c
    };
    static_assert(sizeof(SoundSystemParam) == 0x70,
                  "nn::atk::SoundSystem::SoundSystemParam size mismatch");

    /// Size of the work buffer Initialize() requires for the given settings.
    static uint64_t GetRequiredMemSize(const SoundSystemParam& param);

    /// Initializes the sound system inside the given work buffer.
    static bool Initialize(const SoundSystemParam& param, uint64_t buffer, uint64_t size);

    /// Whether the sound system has been initialized.
    static bool IsInitialized();

    /// Shuts the sound system down.
    static void Finalize();

    /// Attaches the given memory pool to the audio renderer.
    static void AttachMemoryPool(nn::audio::MemoryPoolType* pool, void* buffer, uint64_t size);

    /// Detaches the given memory pool from the audio renderer.
    static void DetachMemoryPool(nn::audio::MemoryPoolType* pool);

    /// Appends an effect object to the aux bus rendered to the given device.
    static bool AppendEffect(nn::atk::AuxBus bus, nn::atk::EffectBase* effect, void* buffer,
                             uint64_t bufferSize, nn::atk::OutputDevice device);

    /// Appends an aux bus effect object to the aux bus rendered to the TV output device.
    static bool AppendEffect(nn::atk::AuxBus bus, nn::atk::EffectAux* effect, void* buffer,
                             uint64_t bufferSize);

    /// Appends an aux bus effect object to the final mix.
    static bool AppendEffectToFinalMix(nn::atk::EffectAux* effect, void* buffer,
                                       uint64_t bufferSize);

    /// Size of the work buffer the given aux bus effect requires.
    static int32_t GetRequiredEffectAuxBufferSize(const nn::atk::EffectAux* effect);

    /// Clears the effect chain of the aux bus rendered to the given device.
    static void ClearEffect(nn::atk::AuxBus bus, nn::atk::OutputDevice device);

    /// Whether the effect chain of the aux bus has finished clearing.
    static bool IsClearEffectFinished(nn::atk::AuxBus bus, nn::atk::OutputDevice device);

    /// Number of samples the audio renderer produces per frame.
    static int32_t GetRendererSampleCount();

    /// Maximum number of channels the audio renderer can output.
    static int32_t GetRendererChannelCountMax();

    /// Size of the circular buffer that the audio renderer writes its output to.
    static uint64_t GetCircularBufferSinkBufferSize();
};

}  // namespace nn::atk
