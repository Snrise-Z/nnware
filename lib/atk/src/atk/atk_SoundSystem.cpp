#include <nn/atk/atk_SoundSystem.h>

#include <nn/util.h>

#include <nn/atk/detail/Util.h>
#include <nn/atk/detail/atk_AppendEffectCommand.h>
#include <nn/atk/detail/atk_AppendEffectToFinalMixCommand.h>
#include <nn/atk/detail/atk_ClearEffectCommand.h>
#include <nn/atk/detail/atk_Command.h>
#include <nn/atk/detail/atk_DriverCommand.h>

namespace nn::atk {

/// Whether the sound system has been initialized.
bool sIsInitialized = false;

bool SoundSystem::IsInitialized() {
    return sIsInitialized;
}

bool SoundSystem::AppendEffect(nn::atk::AuxBus bus, nn::atk::EffectBase* effect, void* buffer,
                               uint64_t bufferSize, nn::atk::OutputDevice device) {
    switch (effect->GetSampleRate()) {
    case EffectBase::SampleRate_32000:
    case EffectBase::SampleRate_48000:
        break;
    default:
        NN_UNEXPECTED_DEFAULT;
    }

    detail::CommandManager* commandManager = detail::DriverCommand::GetInstance();
    detail::AppendEffectCommand* command = static_cast<detail::AppendEffectCommand*>(
        commandManager->AllocMemory(sizeof(detail::AppendEffectCommand), true));
    if (command == nullptr)
        return false;

    command->id = detail::EffectCommandId_AppendEffectBase;
    command->bus = bus;
    command->effect = effect;
    command->buffer = buffer;
    command->bufferSize = bufferSize;
    command->device = device;
    command->subMixIndex = 0;
    commandManager->PushCommand(command);
    return true;
}

bool SoundSystem::AppendEffect(nn::atk::AuxBus bus, nn::atk::EffectAux* effect, void* buffer,
                               uint64_t bufferSize) {
    detail::CommandManager* commandManager = detail::DriverCommand::GetInstance();
    detail::AppendEffectCommand* command = static_cast<detail::AppendEffectCommand*>(
        commandManager->AllocMemory(sizeof(detail::AppendEffectCommand), true));
    if (command == nullptr)
        return false;

    command->id = detail::EffectCommandId_AppendEffectAux;
    command->bus = bus;
    command->buffer = buffer;
    command->bufferSize = bufferSize;
    command->device = nn::atk::OutputDevice_TV;
    command->subMixIndex = 0;
    command->effect = effect;
    commandManager->PushCommand(command);
    return true;
}

bool SoundSystem::AppendEffectToFinalMix(nn::atk::EffectAux* effect, void* buffer,
                                         uint64_t bufferSize) {
    detail::CommandManager* commandManager = detail::DriverCommand::GetInstance();
    detail::AppendEffectToFinalMixCommand* command =
        static_cast<detail::AppendEffectToFinalMixCommand*>(
            commandManager->AllocMemory(sizeof(detail::AppendEffectToFinalMixCommand), true));
    if (command == nullptr)
        return false;

    command->id = detail::EffectCommandId_AppendEffectToFinalMix;
    command->effect = effect;
    command->buffer = buffer;
    command->bufferSize = bufferSize;
    commandManager->PushCommand(command);
    return true;
}

void SoundSystem::ClearEffect(nn::atk::AuxBus bus, nn::atk::OutputDevice device) {
    detail::CommandManager* commandManager = detail::DriverCommand::GetInstance();
    detail::ClearEffectCommand* command = static_cast<detail::ClearEffectCommand*>(
        commandManager->AllocMemory(sizeof(detail::ClearEffectCommand), true));
    if (command == nullptr)
        return;

    command->id = detail::EffectCommandId_ClearEffect;
    command->bus = bus;
    command->device = device;
    command->subMixIndex = 0;
    commandManager->PushCommand(command);
    commandManager->WaitCommandReply(commandManager->FlushCommand(true));
}

}  // namespace nn::atk
