/**
 * @file g3d_ResModelData.h
 * @brief Data block of a model resource.
 */

#pragma once

#include <cstdint>

#include <nn/g3d/g3d_ResMaterialData.h>
#include <nn/g3d/g3d_ResShape.h>
#include <nn/g3d/g3d_SkeletonData.h>
#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

/// Partial model of a g3d model resource's data block. Only the fields used by the game are
/// declared; the name is stored as a two-byte-length-prefixed string. The block is 0x78 bytes
/// long, which is also the stride of the model array in a resource file.
struct ResModelData {
    uint8_t _0[0x10];                      // 0x00
    nn::util::BinPtrToString mName;        // 0x10
    uint8_t _18[0x8];                      // 0x18
    nn::g3d::SkeletonData* mSkeleton;      // 0x20
    uint8_t _28[0x8];                      // 0x28
    nn::g3d::ResShape* mShapes;            // 0x30
    uint8_t _38[0x8];                      // 0x38
    nn::g3d::ResMaterialData* mMaterials;  // 0x40
    uint8_t _48[0x18];                     // 0x48
    /// The application extension attached to this model.
    void* mEx;                // 0x60
    uint8_t _68[0x2];         // 0x68
    uint16_t mShapeCount;     // 0x6a
    uint16_t mMaterialCount;  // 0x6c
    uint8_t _6e[0xa];         // 0x6e
};
static_assert(sizeof(ResModelData) == 0x78, "nn::g3d::ResModelData size mismatch");

}  // namespace nn::g3d
