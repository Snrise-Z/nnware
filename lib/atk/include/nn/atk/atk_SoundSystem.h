/**
 * @brief Effect entry points of the sound system.
 */

#pragma once

#include <cstdint>

#include <nn/atk/atk_AuxBus.h>
#include <nn/atk/atk_EffectBase.h>
#include <nn/atk/detail/HardwareManager.h>

namespace nn::atk {

class SoundSystem {  // Extends the library declaration with the effect commands.
public:
    /// Appends an effect object to the aux bus rendered to the given device.
    static bool AppendEffect(nn::atk::AuxBus bus, nn::atk::EffectBase* effect, void* buffer,
                             uint64_t bufferSize, nn::atk::OutputDevice device);

    /// Clears the effect chain of the aux bus rendered to the given device.
    static void ClearEffect(nn::atk::AuxBus bus, nn::atk::OutputDevice device);

    /// Whether the effect chain of the aux bus has finished clearing.
    static bool IsClearEffectFinished(nn::atk::AuxBus bus, nn::atk::OutputDevice device);
};

}  // namespace nn::atk
