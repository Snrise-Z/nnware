/**
 * @brief Command queue used to send commands to the audio driver.
 */

#pragma once

#include <cstdint>

#include <nn/atk/detail/atk_Command.h>

namespace nn::atk::detail {

/// Queues commands for the audio driver and tracks their replies.
class CommandManager {
public:
    CommandManager();
    ~CommandManager();

    void Initialize(void* buffer, uint64_t size, void (*processCommandList)(Command*));
    void Finalize();
    Command* AllocMemory(uint64_t size, bool flag);
    void PushCommand(Command* command);
    void RecvCommandReply();
    bool ProcessCommand();
    uint32_t FlushCommand(bool flag);
    uint32_t FlushCommand(bool flag, bool waitReply);
    void WaitCommandReply(uint32_t reply);
    bool IsFinishCommand(uint32_t reply) const;
};

}  // namespace nn::atk::detail
