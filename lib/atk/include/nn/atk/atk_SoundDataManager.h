/**
 * @brief Sound data management implementation.
 */

#pragma once

#include <cstdint>

#include <nn/atk/detail/atk_SoundArchiveLoader.h>

namespace nn::atk {

class SoundArchive;

class SoundDataManager {
public:
    /// Table of file addresses, indexed by file id.
    struct FileAddressTable {
        struct Entry {
            const void* mAddress;  // 0x00
            uint64_t _08;          // 0x08
        };

        uint32_t mCount;  // 0x00
        uint32_t _04;     // 0x04
        Entry mEntries[1];
    };

    SoundDataManager();
    virtual ~SoundDataManager();

    virtual void InvalidateData(void const*, void const*);
    virtual void SetFileAddressToTable(uint32_t, void const*);
    virtual uint64_t GetFileAddressFromTable(uint32_t) const;
    virtual uint32_t GetFileAddressImpl(uint32_t) const;

    /// Size of the memory buffer Initialize() requires for the given archive.
    uint64_t GetRequiredMemSize(const SoundArchive* archive) const;
    /// Sets up the file address table and registers the archive with the driver.
    bool Initialize(const SoundArchive* archive, void* memory, uint64_t memorySize);
    /// Clears the file address table and unregisters the archive from the driver.
    void Finalize();

    detail::SoundArchiveLoader& getSoundArchiveLoader() { return mSoundArchiveLoader; }
    const detail::SoundArchiveLoader& getSoundArchiveLoader() const { return mSoundArchiveLoader; }

private:
    uint8_t _08[0x10];                               // 0x08
    detail::SoundArchiveLoader mSoundArchiveLoader;  // 0x18
    uint8_t _30[0x200];                              // 0x30
    FileAddressTable* mFileAddressTable;             // 0x230
    SoundArchive* mSoundArchive;                     // 0x238
};
static_assert(sizeof(SoundDataManager) == 0x240, "nn::atk::SoundDataManager size mismatch");

}  // namespace nn::atk
