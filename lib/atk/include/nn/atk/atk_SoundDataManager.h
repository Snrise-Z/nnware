/**
 * @brief Sound data management implementation.
 */

#pragma once

#include <cstdint>

#include <nn/atk/detail/atk_SoundArchiveLoader.h>
#include <nn/atk/detail/driver/atk_DisposeCallback.h>
#include <nn/audio.h>

namespace nn::atk {

class SoundArchive;

/// Owns the file address table of the mounted sound archive and resolves the addresses the sound
/// system loads the archive's files from.
class SoundDataManager : public detail::driver::DisposeCallback, public detail::SoundArchiveLoader {
public:
    /// Table of file addresses, indexed by file id.
    struct FileAddressTable {
        struct Entry {
            const void* mAddress;                       // 0x00
            nn::audio::MemoryPoolType mMemoryPoolType;  // 0x08
        };

        uint32_t mCount;  // 0x00
        uint32_t _04;     // 0x04
        Entry mEntries[1];
    };

    SoundDataManager();
    ~SoundDataManager() override;

    void InvalidateData(const void* start, const void* end) override;
    const void* SetFileAddressToTable(uint32_t id, const void* address) override;
    const void* GetFileAddressFromTable(uint32_t id) const override;
    const void* GetFileAddressImpl(uint32_t id) const override;
    nn::audio::MemoryPoolType* GetMemoryPoolType(uint32_t id) const override;

    /// Size of the memory buffer Initialize() requires for the given archive.
    uint64_t GetRequiredMemSize(const SoundArchive* archive) const;
    /// Sets up the file address table and registers the archive with the driver.
    bool Initialize(const SoundArchive* archive, void* memory, uint64_t memorySize);
    /// Clears the file address table and unregisters the archive from the driver.
    void Finalize();

    detail::SoundArchiveLoader& getSoundArchiveLoader() { return *this; }
    const detail::SoundArchiveLoader& getSoundArchiveLoader() const { return *this; }

private:
    uint8_t _30[0x200];                   // 0x30
    FileAddressTable* mFileAddressTable;  // 0x230
    SoundArchive* mSoundArchive;          // 0x238
};
static_assert(sizeof(SoundDataManager) == 0x240, "nn::atk::SoundDataManager size mismatch");

}  // namespace nn::atk
