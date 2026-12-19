#pragma once

#include <cstddef>
#include <cstdint>

#include <nn/util/util_MathTypes.h>

namespace nn::g3d {

class MaterialObj;
class ResModel;
class ShapeObj;
class SkeletonObj;
class Sphere;

// TODO
class ModelObj {
public:
    /// The model resource the object was initialized from.
    const ResModel* GetResource() const { return m_ResModel; }

    SkeletonObj* GetSkeleton() const { return m_Skeleton; }

    int32_t GetNumShapes() const { return m_NumShapes; }
    /// The shape objects of the model, GetNumShapes() of them.
    ShapeObj* GetShapes() const { return m_Shapes; }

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

    int32_t get_8c() const { return _8c; }

    /// Calculates the world matrices of the skeleton for the given LOD level.
    void CalculateSkeleton(int lodLevel);
    /// Calculates the shapes of the given view and LOD level for the given view matrix.
    void CalculateView(int viewIndex, const nn::util::neon::MatrixRowMajor4x3fType& viewMtx,
                       int lodLevel);
    /// Calculates the shapes of the given LOD level from the current world matrices.
    void CalculateShape(int lodLevel);
    /// Converts the changed parameters of every material for the given LOD level.
    void CalculateMaterial(int lodLevel);

    struct InitializeArgument;

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t bufferSize);

    const ResModel* m_ResModel;  // 0x00
    void* _8;                    // 0x08
    void* _10;                   // 0x10
    uint8_t _18;                 // 0x18
    /// Whether the block buffers of the shapes are split per view. Initialize() derives the flag
    /// from the bones that the shapes follow.
    bool m_ShapeBufferSplit;   // 0x19
    uint16_t _1a;              // 0x1a
    void* _20;                 // 0x20
    void* _28;                 // 0x28
    uint16_t m_NumShapes;      // 0x30
    uint16_t m_NumMaterials;   // 0x32
    SkeletonObj* m_Skeleton;   // 0x38
    ShapeObj* m_Shapes;        // 0x40
    MaterialObj* m_Materials;  // 0x48
    Sphere* m_BoundSphere;     // 0x50
    void* m_UserData;          // 0x58
    void* _60;                 // 0x60
    void* _68;                 // 0x68
    void* _70;                 // 0x70
    void* _78;                 // 0x78
    void* _80;                 // 0x80
    bool _88;                  // 0x88
    int _8c;                   // 0x8c
};
static_assert(sizeof(ModelObj) == 0x90, "nn::g3d::ModelObj size mismatch");
static_assert(offsetof(ModelObj, m_ShapeBufferSplit) == 0x19,
              "nn::g3d::ModelObj shape buffer split offset mismatch");
static_assert(offsetof(ModelObj, m_BoundSphere) == 0x50,
              "nn::g3d::ModelObj bound sphere offset mismatch");

}  // namespace nn::g3d
