#include <nn/g3d/g3d_Aabb.h>

#include <arm_neon.h>
#include <cmath>

namespace nn::g3d {

// NON_MATCHING: the compiler broadcasts the bounding center and extent components and schedules
// the vector arithmetic differently.
void Aabb::Transform(const Bounding& bounding, const nn::util::neon::MatrixRowMajor4x3fType& mtx) {
    // The NEON matrix stores every row as a four-float vector, so the transform is a row-major
    // 4x4 affine matrix even though only the first three columns are meaningful.
    const auto& matrix = reinterpret_cast<const nn::util::neon::MatrixRowMajor4x4fType&>(mtx);

    const float32x4_t row0 = vld1q_f32(&matrix.m[0][0]);
    const float32x4_t row1 = vld1q_f32(&matrix.m[1][0]);
    const float32x4_t row2 = vld1q_f32(&matrix.m[2][0]);
    const float32x4_t row3 = vld1q_f32(&matrix.m[3][0]);

    float32x4_t center = vmulq_n_f32(row0, bounding.mCenter.x);
    center = vfmaq_n_f32(center, row1, bounding.mCenter.y);
    center = vfmaq_n_f32(center, row2, bounding.mCenter.z);
    center = vaddq_f32(center, row3);

    const float32x4_t abs0 = {std::fabs(row0[0]), std::fabs(row0[1]), std::fabs(row0[2]), 0.0f};
    const float32x4_t abs1 = {std::fabs(row1[0]), std::fabs(row1[1]), std::fabs(row1[2]), 0.0f};
    const float32x4_t abs2 = {std::fabs(row2[0]), std::fabs(row2[1]), std::fabs(row2[2]), 0.0f};

    float32x4_t extent = vmulq_n_f32(abs0, bounding.mExtent.x);
    extent = vaddq_f32(extent, vmulq_n_f32(abs1, bounding.mExtent.y));
    extent = vaddq_f32(extent, vmulq_n_f32(abs2, bounding.mExtent.z));

    vst1q_f32(&mMin.v[0], vsubq_f32(center, extent));
    vst1q_f32(&mMax.v[0], vaddq_f32(center, extent));
}

}  // namespace nn::g3d
