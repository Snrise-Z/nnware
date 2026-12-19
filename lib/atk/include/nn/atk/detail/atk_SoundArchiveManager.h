/**
 * @brief Sound archive manager implementation.
 */

#pragma once

#include <cstdint>

namespace nn::atk {

class SoundHandle;
class SoundArchive;
class SoundDataManager;

namespace detail {
class AddonSoundArchiveContainer;

class SoundArchiveManager {
public:
    SoundArchiveManager();
    ~SoundArchiveManager();

    void Initialize(const SoundArchive*, const SoundDataManager*);
    void ChangeTargetArchive(const char*);
    void Finalize();
    bool IsAvailable() const;
    AddonSoundArchiveContainer* GetAddonSoundArchive(const char*) const;

    const SoundArchive* mSoundArchive;          // 0x00
    const SoundDataManager* mSoundDataManager;  // 0x08
    uint8_t _10[0x10];                          // 0x10
    uint64_t _20;                               // 0x20
    uint64_t _28;                               // 0x28
};
static_assert(sizeof(SoundArchiveManager) == 0x30,
              "nn::atk::detail::SoundArchiveManager size mismatch");

}  // namespace detail
}  // namespace nn::atk
