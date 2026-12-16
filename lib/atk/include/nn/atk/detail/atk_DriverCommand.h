/**
 * @brief Command manager the sound system sends commands to the audio driver through.
 */

#pragma once

#include <cstdint>

#include <nn/atk/detail/atk_Command.h>
#include <nn/atk/detail/atk_CommandManager.h>

namespace nn::atk::detail {

class DriverCommand : public CommandManager {
public:
    static DriverCommand* GetInstance();
    static DriverCommand* GetInstanceForTaskThread();

    void Initialize(void* buffer, uint64_t size);
    void RequestProcessCommand();

    static void ProcessCommandList(Command* command);
};

}  // namespace nn::atk::detail
