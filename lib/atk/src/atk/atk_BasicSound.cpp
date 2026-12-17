#include <nn/atk/detail/atk_BasicSound.h>

namespace nn::atk::detail {

void BasicSound::SetMixMode(nn::atk::MixMode mixMode) {
    mMixMode = mixMode;
}

void BasicSound::SetFxSend(nn::atk::AuxBus bus, float volume) {
    mFxSend[static_cast<uint32_t>(bus)] = volume;
}

// NON_MATCHING: clang hoists the first parameter load above the index computation and schedules
// the field copies slightly differently.
void BasicSound::SetOutputChannelMixParameter(nn::atk::OutputDevice device, uint32_t channelIndex,
                                              nn::atk::MixParameter parameter) {
    nn::atk::MixParameter& mix = mOutputParam[device].mixParameter[channelIndex];
    for (uint32_t i = 0; i < 6; i++)
        mix.mVolume[i] = parameter.mVolume[i];
}

}  // namespace nn::atk::detail
