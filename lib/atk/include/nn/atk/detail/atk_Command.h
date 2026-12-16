/**
 * @brief Command queued to the audio driver.
 */

#pragma once

#include <cstdint>

namespace nn::atk::detail {

/// A command queued to a CommandManager. Queued commands are linked through pNext and dispatched
/// by their id.
struct Command {
    Command* pNext;     // 0x00
    uint32_t id;        // 0x08
    uint32_t reply;     // 0x0c
    uint8_t _10[0x08];  // 0x10
};

static_assert(sizeof(Command) == 0x18, "nn::atk::detail::Command size mismatch");

/// Identifiers of the effect commands the sound system queues to the driver.
enum EffectCommandId {
    EffectCommandId_AppendEffectBase = 0x3e,
    EffectCommandId_AppendEffectAux = 0x3f,
    EffectCommandId_AppendEffectToFinalMix = 0x40,
    EffectCommandId_ClearEffect = 0x46,
};

}  // namespace nn::atk::detail
