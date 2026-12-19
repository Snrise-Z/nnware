/**
 * @brief Effect entry points of the sound system.
 */

#pragma once

#include <cstdint>

#include <nn/atk/atk_AuxBus.h>
#include <nn/atk/atk_EffectAux.h>
#include <nn/atk/atk_EffectBase.h>
#include <nn/atk/detail/HardwareManager.h>

namespace nn::atk {

class SoundSystem {  // Extends the library declaration with the effect commands.
public:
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
