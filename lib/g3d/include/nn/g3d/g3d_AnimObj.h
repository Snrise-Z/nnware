/**
 * @file g3d_AnimObj.h
 * @brief Animation object of a model.
 */

#pragma once

#include <cstdint>

#include <nn/g3d/g3d_AnimFrameCtrl.h>

namespace nn::g3d {

class ModelObj;

}

namespace nn::g3d {

class ResModel;

/// The animation object that binds an animation resource to a model object.
class AnimObj {
public:
    /// How an animation binds to a model when only part of it is applied. The value is stored in
    /// two bits of the animation object's bind flags.
    enum BindFlag {
        BIND_FLAG_NONE = 0,
        BIND_FLAG_PARTIAL = 1,
        BIND_FLAG_ADD = 2,
        BIND_FLAG_ADD_PARTIAL = 3,
    };

    AnimObj();

    virtual ~AnimObj() = default;
    virtual void ClearResult();
    virtual void Calculate();
    virtual void Bind(const ResModel* resModel);
    virtual void Bind(const ModelObj* modelObj);
    virtual void BindFast(const ResModel* resModel);
    virtual void ApplyTo(ModelObj* modelObj) const;

    AnimFrameCtrl* mFrameCtrl;  // 0x08
    uint8_t _10[0x40];          // 0x10
    uint8_t* mBuffer;           // 0x50
    uint8_t _58[0x10];          // 0x58
};
static_assert(sizeof(AnimObj) == 0x68, "AnimObj size mismatch");

}  // namespace nn::g3d
