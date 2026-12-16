#include <nn/atk/atk_SoundStartable.h>

#include <nn/atk/SoundHandle.h>
#include <nn/atk/detail/atk_BasicSound.h>

namespace nn::atk {

SoundStartable::StartResult
SoundStartable::StartSound(nn::atk::SoundHandle* handle, uint32_t id,
                           nn::atk::SoundStartable::StartInfo const* startInfo) {
    StartResult result = detail_SetupSound(handle, id, false, nullptr, startInfo);
    if (result != StartResult_Success)
        return result;

    if (handle->mSound != nullptr)
        handle->mSound->StartPrepared();

    return StartResult_Success;
}

SoundStartable::StartResult
SoundStartable::PrepareSound(nn::atk::SoundHandle* handle, uint32_t id,
                             nn::atk::SoundStartable::StartInfo const* startInfo) {
    return detail_SetupSound(handle, id, false, nullptr, startInfo);
}

}  // namespace nn::atk
