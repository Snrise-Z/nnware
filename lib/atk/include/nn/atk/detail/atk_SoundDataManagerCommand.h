/**
 * @brief Command that attaches or detaches the file address table of a sound data manager.
 */

#pragma once

#include <nn/atk/detail/atk_Command.h>

namespace nn::atk {

class SoundDataManager;

namespace detail {

/// Identifiers of the commands the sound data manager queues to the driver.
enum SoundDataManagerCommandId {
    SoundDataManagerCommandId_Initialize = 0x3c,
    SoundDataManagerCommandId_Finalize = 0x3d,
};

/// Queues attaching or detaching a sound data manager's file address table.
struct SoundDataManagerCommand : Command {
    SoundDataManager* mSoundDataManager;  // 0x18
};

static_assert(sizeof(SoundDataManagerCommand) == 0x20,
              "nn::atk::detail::SoundDataManagerCommand size mismatch");

}  // namespace detail
}  // namespace nn::atk
