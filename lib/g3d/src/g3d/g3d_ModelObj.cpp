#include <nn/g3d/g3d_ModelObj.h>

#include <nn/g3d/g3d_MaterialObj.h>
#include <nn/g3d/g3d_ShapeObj.h>
#include <nn/g3d/g3d_SkeletonObj.h>

namespace nn::g3d {

ShapeObj* ModelObj::GetShape(int32_t index) const {
    return &m_Shapes[index];
}

MaterialObj* ModelObj::GetMaterialObj(int32_t index) const {
    return &m_Materials[index];
}

void ModelObj::CalculateSkeleton(int lodLevel) {
    m_Skeleton->CalculateSkeleton(lodLevel);
}

}  // namespace nn::g3d
