/**
 * @brief Command that appends an effect object to an aux bus.
 */

#pragma once

#include <cstdint>

#include <nn/atk/atk_AuxBus.h>
#include <nn/atk/atk_EffectBase.h>
#include <nn/atk/detail/HardwareManager.h>
#include <nn/atk/detail/atk_Command.h>

namespace nn::atk::detail {

/// Queues appending an effect object to the aux bus rendered to the given device.
struct AppendEffectCommand : Command {
    nn::atk::AuxBus bus;           // 0x18
    uint8_t _1c[0x04];             // 0x1c
    nn::atk::EffectBase* effect;   // 0x20
    void* buffer;                  // 0x28
    uint64_t bufferSize;           // 0x30
    nn::atk::OutputDevice device;  // 0x38
    int32_t subMixIndex;           // 0x3c
};

static_assert(sizeof(AppendEffectCommand) == 0x40,
              "nn::atk::detail::AppendEffectCommand size mismatch");

}  // namespace nn::atk::detail
