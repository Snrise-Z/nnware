/**
 * @brief Aux bus effect that the sound system renders.
 */

#pragma once

#include <nn/atk/atk_EffectBase.h>

namespace nn::atk {

/// Effect object that can be appended to an aux bus. The sound system owns the effect; the caller
/// only provides the work buffer the effect is rendered into.
class EffectAux : public EffectBase {
public:
    ~EffectAux() override;
};

}  // namespace nn::atk
