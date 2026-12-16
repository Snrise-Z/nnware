/**
 * @brief Command that clears the effect chain of an aux bus.
 */

#pragma once

#include <cstdint>

#include <nn/atk/atk_AuxBus.h>
#include <nn/atk/detail/HardwareManager.h>
#include <nn/atk/detail/atk_Command.h>

namespace nn::atk::detail {

/// Queues clearing the effect chain of the aux bus rendered to the given device.
struct ClearEffectCommand : Command {
    nn::atk::AuxBus bus;           // 0x18
    uint8_t _1c[0x1c];             // 0x1c
    nn::atk::OutputDevice device;  // 0x38
    int32_t subMixIndex;           // 0x3c
};

static_assert(sizeof(ClearEffectCommand) == 0x40,
              "nn::atk::detail::ClearEffectCommand size mismatch");

}  // namespace nn::atk::detail
