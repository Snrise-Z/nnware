/**
 * @file g3d_ModelAnimObj.h
 * @brief Animation object that animates a model object.
 */

#pragma once

#include <nn/g3d/g3d_AnimObj.h>

namespace nn::g3d {

class AnimObj;

}

namespace nn::g3d {

/// An animation object that applies its animation to a model object.
class ModelAnimObj : public AnimObj {
public:
    /// Sets the bind flag that controls how one bone of the animation is applied.
    void SetBindFlagImpl(int boneIndex, AnimObj::BindFlag bindFlag);
};
static_assert(sizeof(ModelAnimObj) == 0x68, "ModelAnimObj size mismatch");

}  // namespace nn::g3d
