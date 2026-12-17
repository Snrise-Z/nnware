/**
 * @brief Resource shape of a model.
 */

#pragma once

#include <cstdint>

namespace nn::g3d {

class ResMesh;

/// Resource shape of a model. Only the fields the shape object and the game read are named.
struct ResShape {             // reconstructed from the SDK functions that use it
    uint8_t _00[0x20];        // 0x00
    ResMesh* mResMesh;        // 0x20
    uint8_t _28[0x28];        // 0x28
    void* mEx;                // 0x50: application extension attached to this shape
    uint8_t _58[0x6];         // 0x58
    uint16_t mMaterialIndex;  // 0x5e
    uint8_t _60[0x6];         // 0x60
    /// Per-shape flags. A shape whose flags are set is only recalculated while the model's shape
    /// update is enabled; the value is also copied into the shape's shader data.
    uint8_t mShapeFlags;  // 0x66
    /// The number of LOD levels the shape's sub mesh ranges are sized for.
    uint8_t mLod;      // 0x67
    uint8_t _68[0x8];  // 0x68
};
static_assert(sizeof(ResShape) == 0x70, "nn::g3d::ResShape size mismatch");

}  // namespace nn::g3d
