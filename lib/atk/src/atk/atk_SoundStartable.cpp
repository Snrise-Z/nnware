#include <nn/atk/atk_SoundStartable.h>

#include <nn/atk/SoundHandle.h>
#include <nn/atk/detail/atk_BasicSound.h>

namespace nn::atk {

// NON_MATCHING: the original zero-extends the narrowed setup result before returning it and
// materializes the success constant at the wider result type; clang returns the narrowed result
// unchanged.
SoundStartable::StartResult
SoundStartable::StartSound(nn::atk::SoundHandle* handle, uint32_t id,
                           nn::atk::SoundStartable::StartInfo const* startInfo) {
    StartResult result =
        static_cast<StartResult>(detail_SetupSound(handle, id, false, nullptr, startInfo));
    if (result != StartResult_Success)
        return result;

    if (handle->mSound != nullptr)
        handle->mSound->StartPrepared();

    return StartResult_Success;
}

// NON_MATCHING: the original zero-extends the narrowed setup result before returning it; clang
// returns the narrowed result unchanged.
SoundStartable::StartResult
SoundStartable::PrepareSound(nn::atk::SoundHandle* handle, uint32_t id,
                             nn::atk::SoundStartable::StartInfo const* startInfo) {
    return static_cast<StartResult>(detail_SetupSound(handle, id, false, nullptr, startInfo));
}

}  // namespace nn::atk
