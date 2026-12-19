#pragma once

#include <cstddef>
#include <cstdint>

#include <nn/util/util_MathTypes.h>

namespace nn::g3d {

class MaterialObj;
class ResModel;
class ShapeObj;
class SkeletonObj;

// TODO
class ModelObj {
public:
    SkeletonObj* GetSkeleton() const { return m_Skeleton; }

    int32_t GetNumShapes() const { return m_NumShapes; }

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

private:
    struct InitializeArgument;

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t bufferSize);

    const ResModel* m_ResModel;
    void* _8;
    void* _10;
    uint8_t _18;
    uint8_t _19;
    uint16_t _1a;
    void* _20;
    void* _28;
    uint16_t m_NumShapes;
    uint16_t m_NumMaterials;
    SkeletonObj* m_Skeleton;
    ShapeObj* m_Shapes;
    MaterialObj* m_Materials;
    void* _50;
    void* m_UserData;
    void* _60;
    void* _68;
    void* _70;
    void* _78;
    void* _80;
    bool _88;
    int _8c;
};

}  // namespace nn::g3d
