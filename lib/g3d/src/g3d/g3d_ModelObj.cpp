#include <nn/g3d/g3d_ModelObj.h>

#include <nn/g3d/g3d_SkeletonObj.h>

namespace nn::g3d {

void ModelObj::CalculateSkeleton(int lodLevel) {
    m_Skeleton->CalculateSkeleton(lodLevel);
}

}  // namespace nn::g3d
