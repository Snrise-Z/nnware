/**
 * @brief Command that appends an aux bus effect object to the final mix.
 */

#pragma once

#include <cstdint>

#include <nn/atk/atk_EffectAux.h>
#include <nn/atk/detail/atk_Command.h>

namespace nn::atk::detail {

/// Queues appending an aux bus effect object to the final mix.
struct AppendEffectToFinalMixCommand : Command {
    nn::atk::EffectAux* effect;  // 0x18
    void* buffer;                // 0x20
    uint64_t bufferSize;         // 0x28
};

static_assert(sizeof(AppendEffectToFinalMixCommand) == 0x30,
              "nn::atk::detail::AppendEffectToFinalMixCommand size mismatch");

}  // namespace nn::atk::detail
