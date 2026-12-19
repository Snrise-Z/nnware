#include <nn/atk/atk_SoundDataManager.h>

#include <nn/atk.h>
#include <nn/atk/detail/atk_DriverCommand.h>
#include <nn/atk/detail/atk_SoundDataManagerCommand.h>

namespace nn::atk {

uint64_t SoundDataManager::GetRequiredMemSize(const SoundArchive* archive) const {
    return 4 + (static_cast<uint64_t>(archive->detail_GetFileCount()) << 4);
}

bool SoundDataManager::Initialize(const SoundArchive* archive, void* memory, uint64_t memorySize) {
    uint8_t* end = static_cast<uint8_t*>(memory) + memorySize;
    const uint32_t fileCount = archive->detail_GetFileCount();
    uint8_t* tableEnd =
        static_cast<uint8_t*>(memory) + (4 + (static_cast<uint64_t>(fileCount) << 4));
    tableEnd = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(tableEnd) + 3) &
                                          ~static_cast<uintptr_t>(3));
    if (tableEnd - end > 0)
        return false;

    mFileAddressTable = static_cast<FileAddressTable*>(memory);
    mFileAddressTable->mCount = archive->detail_GetFileCount();
    for (uint32_t i = 0; i < mFileAddressTable->mCount; ++i)
        mFileAddressTable->mEntries[i].mAddress = nullptr;

    mSoundArchiveLoader.SetSoundArchive(archive);

    detail::DriverCommand* commandManager = detail::DriverCommand::GetInstance();
    detail::SoundDataManagerCommand* command = static_cast<detail::SoundDataManagerCommand*>(
        commandManager->AllocMemory(sizeof(detail::SoundDataManagerCommand), true));
    if (command == nullptr)
        return false;

    command->id = detail::SoundDataManagerCommandId_Initialize;
    command->mSoundDataManager = this;
    commandManager->PushCommand(command);
    return true;
}

void SoundDataManager::Finalize() {
    detail::DriverCommand* commandManager = detail::DriverCommand::GetInstance();
    detail::SoundDataManagerCommand* command = static_cast<detail::SoundDataManagerCommand*>(
        commandManager->AllocMemory(sizeof(detail::SoundDataManagerCommand), true));
    if (command == nullptr)
        return;

    command->id = detail::SoundDataManagerCommandId_Finalize;
    command->mSoundDataManager = this;
    commandManager->PushCommand(command);
    const uint32_t reply = commandManager->FlushCommand(true);
    commandManager->WaitCommandReply(reply);
    mSoundArchive = nullptr;
    mFileAddressTable = nullptr;
}

}  // namespace nn::atk
