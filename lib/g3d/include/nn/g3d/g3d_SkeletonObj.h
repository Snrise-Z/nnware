#pragma once

#include <nn/g3d/g3d_ResSkeleton.h>

namespace nn::g3d {

// TODO
class SkeletonObj {
public:
    const ResSkeleton* GetRes() const { return m_Res; }

    /// Calculates the world matrices of the given LOD level.
    void CalculateSkeleton(int lodLevel);

private:
    const ResSkeleton* m_Res;
    // TODO: the rest of the members
};

}  // namespace nn::g3d
