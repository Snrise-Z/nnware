/**
 * @brief Base class of the audio effects that can be inserted into an aux bus.
 */

#pragma once

#include <cstdint>

namespace nn::atk {

class EffectBase {
public:
    /// Sample rate an effect instance runs at.
    enum SampleRate {
        SampleRate_32000 = 0,
        SampleRate_48000 = 1,
    };

    virtual ~EffectBase() = default;

    /// Sample rate this effect was created for.
    SampleRate GetSampleRate() const;
};

}  // namespace nn::atk
