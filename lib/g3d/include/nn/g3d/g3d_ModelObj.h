/**
 * @file g3d_ModelObj.h
 * @brief Model object of a model.
 */

#pragma once

#include <cstddef>
#include <cstdint>

#include <nn/g3d/detail/g3d_BufferInfo.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include <nn/util/util_MathTypes.h>

namespace nn::g3d {

class MaterialObj;
class ResModel;
class ShapeObj;
class SkeletonObj;
class Sphere;

/// The runtime model of a model resource. The object and the skeleton, shape and material objects
/// it owns are laid out inside the buffer by Initialize().
class ModelObj {
public:
    /// Clears the members that Initialize() sets up later, so that a model object that was not
    /// initialized yet can be destroyed and used by the visibility callbacks.
    ModelObj();

    /// The data required to set up a model object. CalculateMemorySize() computes the size and the
    /// layout of the internal buffers; the caller then provides a buffer of that size to
    /// Initialize().
    struct InitializeArgument {
        void CalculateMemorySize();

        /// The model resource the object is created from.
        const ResModel* mResModel;  // 0x00
        /// An already initialized skeleton object the model reuses; when null, Initialize()
        /// creates and initializes the skeleton inside the buffer.
        SkeletonObj* mSkeleton;  // 0x08
        /// The number of block buffers the skeleton allocates.
        int32_t mSkeletonBufferNum;  // 0x10
        /// The number of block buffers of a shape view; the number of LOD levels of the shapes.
        int32_t mShapeLodNum;  // 0x14
        /// The number of buffer sets of every material.
        int32_t mMaterialBufferNum;  // 0x18
        /// The number of views the shapes calculate their block buffers for; a shape whose
        /// buffers are split adds one more.
        int32_t mShapeViewNum;  // 0x1c
        /// The number of LOD levels of the model. CalculateMemorySize() replaces it with the
        /// smallest LOD count of the shapes when mEnableShapeBlockBuffer is set.
        int32_t mModelLodNum;  // 0x20
        int32_t _24;           // 0x24
        /// The size of the parameters that every shape block carries.
        uint64_t mShapeParamSize;  // 0x28
        /// Whether the shapes allocate their block buffer data and the model a bounding sphere
        /// for every LOD level.
        uint8_t mEnableShapeBlockBuffer;  // 0x30
        uint8_t _31[0x7];                 // 0x31
        uint64_t mMemorySize;             // 0x38
        uint64_t mBufferAlignment;        // 0x40
        /// The internal buffers, laid out in order; an empty buffer takes no space. The buffers
        /// hold the skeleton, the shapes and the materials, the skeleton, shape and material
        /// objects, the visibility bits of the bones and the materials, and the bounding sphere
        /// of every LOD level.
        detail::BufferInfo mBuffers[9];  // 0x48
    };
    static_assert(sizeof(InitializeArgument) == 0x168,
                  "nn::g3d::ModelObj::InitializeArgument size mismatch");

    /// The model resource the object was initialized from.
    const ResModel* GetResource() const { return m_ResModel; }

    SkeletonObj* GetSkeleton() const { return m_Skeleton; }

    /// The number of shapes of the model.
    int32_t GetNumShapes() const { return m_NumShapes; }
    /// The shape objects of the model, GetNumShapes() of them.
    ShapeObj* GetShapes() const { return m_Shapes; }

    /// The number of materials of the model.
    int32_t GetNumMaterials() const { return m_NumMaterials; }
    /// The material objects of the model, GetNumMaterials() of them.
    MaterialObj* GetMaterials() const { return m_Materials; }

    /// The bounding sphere of the whole model, which the bounds of the shapes are merged into.
    Sphere* GetBoundSphere() const { return m_BoundSphere; }

    /// Whether the block buffers of the shapes are split per view. The split is needed for shapes
    /// whose bounds are transformed by view-dependent matrices, so that every view gets its own
    /// block buffer.
    bool IsShapeBufferSplit() const { return m_ShapeBufferSplit; }

    /// Returns the shape at the given index. Defined out of line because the shape object is only
    /// forward declared here, so that including this header does not also pull in the shape
    /// object's definition.
    ShapeObj* GetShape(int32_t index) const;

    /// Returns the material at the given index. Defined out of line because the material object is
    /// only forward declared here, so that including this header does not also pull in the
    /// material object's definition.
    MaterialObj* GetMaterialObj(int32_t index) const;

    /// The number of LOD levels of the model.
    int32_t GetNumLods() const { return mNumLods; }

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t bufferSize);

    /// Calculates the world matrices of the skeleton for the given LOD level.
    void CalculateSkeleton(int lodLevel);
    /// Calculates the shapes of the given view and LOD level for the given view matrix.
    void CalculateView(int viewIndex, const nn::util::neon::MatrixRowMajor4x3fType& viewMtx,
                       int lodLevel);
    /// Calculates the shapes of the given LOD level from the current world matrices.
    void CalculateShape(int lodLevel);
    /// Converts the changed parameters of every material for the given LOD level.
    void CalculateMaterial(int lodLevel);

    /// Returns the alignment the block buffers of the skeleton, the shapes and the materials need.
    uint64_t GetBlockBufferAlignment(nn::gfx::TDevice<nn::gfx::ApiVariationNvn8>* device) const;
    /// Returns the size in bytes of the block buffers of the skeleton, the shapes and the
    /// materials.
    uint64_t CalculateBlockBufferSize(nn::gfx::TDevice<nn::gfx::ApiVariationNvn8>* device);
    /// Allocates the block buffers of the skeleton, the shapes and the materials in the given
    /// memory pool at the given offset.
    void SetupBlockBuffer(nn::gfx::TDevice<nn::gfx::ApiVariationNvn8>* device,
                          nn::gfx::TMemoryPool<nn::gfx::ApiVariationNvn8>* memoryPool,
                          int64_t offset, size_t size);
    /// Releases the block buffers of the skeleton, the shapes and the materials.
    void CleanupBlockBuffer(nn::gfx::TDevice<nn::gfx::ApiVariationNvn8>* device);

    /// Sets the callback every material invokes when one of its textures changes.
    void SetTextureChangeCallback(void (*callback)(MaterialObj*, int32_t));

    const ResModel* m_ResModel;  // 0x00
    /// The visibility bit of every bone.
    uint32_t* mBoneVisibilityFlags;  // 0x08
    /// The visibility bit of every material.
    uint32_t* mMaterialVisibilityFlags;  // 0x10
    uint8_t _18;                         // 0x18
    /// Whether the block buffers of the shapes are split per view. Initialize() derives the flag
    /// from the bones that the shapes follow.
    bool m_ShapeBufferSplit;  // 0x19
    /// The state of the object; bit 0 is set while the block buffers are set up.
    uint16_t mStateFlags;      // 0x1a
    void* _20;                 // 0x20
    void* _28;                 // 0x28
    uint16_t m_NumShapes;      // 0x30
    uint16_t m_NumMaterials;   // 0x32
    SkeletonObj* m_Skeleton;   // 0x38
    ShapeObj* m_Shapes;        // 0x40
    MaterialObj* m_Materials;  // 0x48
    /// The bounding sphere of the model, one per LOD level.
    Sphere* m_BoundSphere;  // 0x50
    /// The application data that is attached to the model.
    void* m_UserData;  // 0x58
    /// The buffer the object was initialized with.
    void* m_Buffer;  // 0x60
    /// The memory pool the block buffers are allocated from.
    nn::gfx::TMemoryPool<nn::gfx::ApiVariationNvn8>* mBlockBufferMemoryPool;  // 0x68
    /// The offset of the block buffers in the memory pool.
    int64_t mBlockBufferOffset;  // 0x70
    /// Invoked when the visibility of a bone changes.
    void (*mBoneVisibilityCallback)(ModelObj*, int32_t);  // 0x78
    /// Invoked when the visibility of a material changes.
    void (*mMaterialVisibilityCallback)(ModelObj*, int32_t);  // 0x80
    /// Whether shapes whose resource flags are set are recalculated.
    bool mEnableShapeUpdate;  // 0x88
    /// The number of LOD levels of the model.
    int32_t mNumLods;  // 0x8c
};
static_assert(sizeof(ModelObj) == 0x90, "nn::g3d::ModelObj size mismatch");
static_assert(offsetof(ModelObj, m_ShapeBufferSplit) == 0x19,
              "nn::g3d::ModelObj shape buffer split offset mismatch");
static_assert(offsetof(ModelObj, m_BoundSphere) == 0x50,
              "nn::g3d::ModelObj bound sphere offset mismatch");

inline ModelObj::ModelObj()
    : m_ResModel(nullptr), m_UserData(nullptr), m_Buffer(nullptr), mBoneVisibilityCallback(nullptr),
      mMaterialVisibilityCallback(nullptr), mEnableShapeUpdate(false) {}

}  // namespace nn::g3d
