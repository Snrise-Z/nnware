/**
 * @file g3d_ShadingModelObj.h
 * @brief Runtime shading model of a material.
 */

#pragma once

#include <cstdint>

namespace nn::g3d {

class ResShadingModel;

/// Partial model of the runtime shading model of a material. The object is laid out inside a
/// buffer by Initialize(); only the back reference to the shading model resource is named here.
class ShadingModelObj {
public:
    /// The shading model resource the object was initialized from.
    const ResShadingModel* getResShadingModel() const { return mResShadingModel; }

private:
    const ResShadingModel* mResShadingModel;  // 0x00
    uint8_t _08[0x88 - 0x08];                 // 0x08
};
static_assert(sizeof(ShadingModelObj) == 0x88, "nn::g3d::ShadingModelObj size mismatch");

}  // namespace nn::g3d
