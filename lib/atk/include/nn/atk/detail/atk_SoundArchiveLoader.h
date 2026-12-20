/**
 * @brief Loads sound data out of a sound archive.
 */

#pragma once

#include <cstdint>

namespace nn::atk {

class SoundArchive;
class SoundMemoryAllocatable;

namespace detail {

class SoundArchiveLoader {
public:
    SoundArchiveLoader();
    virtual ~SoundArchiveLoader();

    void SetSoundArchive(const SoundArchive* archive);
    bool IsAvailable() const;
    bool LoadData(uint32_t id, SoundMemoryAllocatable* heap, uint32_t flags, uint64_t offset);
    bool LoadData(const char* name, SoundMemoryAllocatable* heap, uint32_t flags, uint64_t offset);
    bool LoadSequenceSound(uint32_t id, SoundMemoryAllocatable* heap, uint32_t flags,
                           uint64_t offset);

private:
    const SoundArchive* mSoundArchive;  // 0x08
    uint8_t _10[0x08];                  // 0x10
};

}  // namespace detail
}  // namespace nn::atk
