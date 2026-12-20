/**
 * @brief Shape object of a model.
 */

#pragma once

#include <cstdint>

#include <nn/g3d/g3d_ResShape.h>
#include <nn/gfx/detail/gfx_Buffer-api.nvn.8.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/util/util_MathTypes.h>

namespace nn::g3d {

class SkeletonObj;
class Sphere;

/// The shape object of a model.
class ShapeObj {  // reconstructed from the SDK functions that use it
public:
    enum Flag {
        Flag_BlockBuffer = 1 << 0,
    };

    /// The shape resource the object was initialized from.
    ResShape* GetResShape() const { return mResShape; }

    /// The bounding spheres of the shape, with two entries per LOD level: the bound transformed
    /// by the skeleton and the bound in the shape's own space.
    Sphere* GetBoundSphereArray() const { return mBoundSphereArray; }

    /// The bounding sphere of every sub mesh of the shape, which CalculateSubMeshBounding()
    /// calculates.
    Sphere* GetSubMeshBoundSphereArray() const { return mSubMeshBoundSphereArray; }

    /// Whether the shape has a block buffer that stores its shader data.
    bool IsBlockBufferValid() const { return (mFlags & Flag_BlockBuffer) != 0; }

    /// The block buffer that holds the shader data of the given view and LOD level, or null if the
    /// shape has no block buffer. When the block buffers are split per view, the buffer of the
    /// given view is returned.
    nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* GetBlockBuffer(int viewIndex,
                                                                           int lodLevel) const {
        if (!IsBlockBufferValid() || mBlockBuffer == nullptr)
            return nullptr;
        if (mSplitBlockBuffer)
            return &mBlockBuffer[mNumLod * viewIndex + lodLevel];
        return &mBlockBuffer[lodLevel];
    }

    /// Calculates the shader data of the shape for the given view and LOD level from the given view
    /// matrix.
    void CalculateShape(int viewIndex, const nn::util::neon::MatrixRowMajor4x3fType& viewMtx,
                        int lodLevel);
    /// Calculates the bounding sphere of the shape for the given LOD level.
    void CalculateBounding(const SkeletonObj* skeleton, int lodLevel);
    /// Calculates the bounding spheres of the shape's sub meshes for the given LOD level.
    void CalculateSubMeshBounding(const SkeletonObj* skeleton, int lodLevel);

private:
    /// The shader data of one shape block. The trailing region holds the shape's parameters, which
    /// CalculateShape copies from mShapeParamData.
    struct Block {
        nn::util::neon::MatrixColumnMajor4x3fType mMtx;  // 0x00
        uint32_t mShapeFlags;                            // 0x30
        uint8_t _34[0xc];                                // 0x34
        uint8_t mParams[0xc0];                           // 0x40
    };
    static_assert(sizeof(Block) == 0x100, "nn::g3d::ShapeObj::Block size mismatch");

    ResShape* mResShape;                                                   // 0x00
    uint32_t mFlags;                                                       // 0x08
    uint8_t _0c;                                                           // 0x0c
    bool mSplitBlockBuffer;                                                // 0x0d
    uint8_t mNumView;                                                      // 0x0e
    uint8_t mNumLod;                                                       // 0x0f
    uint8_t _10[0x10];                                                     // 0x10
    nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* mBlockBuffer;  // 0x20
    void* _28;                                                             // 0x28
    void* _30;                                                             // 0x30
    Sphere* mBoundSphereArray;                                             // 0x38
    Sphere* mSubMeshBoundSphereArray;                                      // 0x40
    void* mShapeParamData;                                                 // 0x48
    uint64_t mShapeParamSize;                                              // 0x50
    void* _58;                                                             // 0x58
    void* mBuffer;                                                         // 0x60
};
static_assert(sizeof(ShapeObj) == 0x68, "nn::g3d::ShapeObj size mismatch");

}  // namespace nn::g3d
