/**
 * @brief Resource shape of a model.
 */

#pragma once

#include <cstddef>
#include <cstdint>

namespace nn::g3d {

class Bounding;
class ResMesh;
class ResVertex;

/// Resource shape of a model. Only the fields the shape object and the game read are named.
struct ResShape {       // reconstructed from the SDK functions that use it
    uint8_t _00[0x18];  // 0x00
    /// The vertex resource the shape's meshes are drawn with.
    const ResVertex* mResVertex;  // 0x18
    ResMesh* mResMesh;            // 0x20
    /// The bones whose world matrices the bounds of a shape without vertex skinning follow.
    const uint16_t* mBoundBoneIndices;  // 0x28
    uint8_t _30[0x10];                  // 0x30
    /// The bounding volume of every LOD level and sub mesh of the shape.
    const Bounding* mBoundings;  // 0x40
    uint8_t _48[0x8];            // 0x48
    void* mEx;                   // 0x50: application extension attached to this shape
    uint8_t _58[0x6];            // 0x58
    uint16_t mMaterialIndex;     // 0x5e
    /// The bone whose world matrix the bounds of a shape follow when the shape is not skinned to
    /// several bones.
    uint16_t mBoundMtxIndex;  // 0x60
    uint8_t _62[0x2];         // 0x62
    /// The number of entries in mBoundBoneIndices.
    uint16_t mBoundBoneNum;  // 0x64
    /// Per-shape flags. A shape whose flags are set is only recalculated while the model's shape
    /// update is enabled; the value is also copied into the shape's shader data.
    uint8_t mShapeFlags;  // 0x66
    /// The number of LOD levels the shape's sub mesh ranges are sized for.
    uint8_t mLod;      // 0x67
    uint8_t _68[0x8];  // 0x68
};
static_assert(sizeof(ResShape) == 0x70, "nn::g3d::ResShape size mismatch");
static_assert(offsetof(ResShape, mResVertex) == 0x18, "nn::g3d::ResShape vertex offset mismatch");
static_assert(offsetof(ResShape, mBoundBoneIndices) == 0x28,
              "nn::g3d::ResShape bound bone offset mismatch");
static_assert(offsetof(ResShape, mBoundings) == 0x40,
              "nn::g3d::ResShape boundings offset mismatch");
static_assert(offsetof(ResShape, mBoundMtxIndex) == 0x60,
              "nn::g3d::ResShape bound matrix offset mismatch");
static_assert(offsetof(ResShape, mBoundBoneNum) == 0x64,
              "nn::g3d::ResShape bound bone count offset mismatch");

}  // namespace nn::g3d
