/**
 * @brief Interface of objects that sounds are started through.
 */

#pragma once

#include <cstdint>

namespace nn::atk {

class SoundHandle;

class SoundStartable {
public:
    /// Result of a sound start request. The request succeeded when the result is zero.
    enum StartResult {
        StartResult_Success = 0,
    };

    /// Parameters of a sound start request. Defined by the sound archive player.
    struct StartInfo;

    virtual ~SoundStartable();

    /// Sets up the sound with the given id on the given handle. The result is narrowed to
    /// StartResult by the callers.
    virtual uint64_t detail_SetupSound(nn::atk::SoundHandle* handle, uint32_t id, bool holdFlag,
                                       const char* soundName,
                                       nn::atk::SoundStartable::StartInfo const* startInfo) = 0;

    /// Starts the sound with the given id.
    StartResult StartSound(nn::atk::SoundHandle* handle, uint32_t id,
                           nn::atk::SoundStartable::StartInfo const* startInfo);

    /// Sets up the sound with the given id without starting it.
    StartResult PrepareSound(nn::atk::SoundHandle* handle, uint32_t id,
                             nn::atk::SoundStartable::StartInfo const* startInfo);
};

}  // namespace nn::atk
