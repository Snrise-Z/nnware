/**
 * @file g3d_BoneVisibilityAnimObj.h
 * @brief Bone visibility animation object of a model.
 */

#pragma once

#include <cstddef>
#include <cstdint>

#include <nn/g3d/detail/g3d_BufferInfo.h>
#include <nn/g3d/g3d_AnimObj.h>

namespace nn::g3d {

class ModelObj;

}

namespace nn::g3d {

class ResBoneVisibilityAnim;
class ResModel;

/// An animation object that animates the visibility of a model's bones.
class BoneVisibilityAnimObj : public AnimObj {
public:
    BoneVisibilityAnimObj() = default;

    struct InitializeArgument {
        InitializeArgument();

        void CalculateMemorySize();

        /// A frame cache buffer is allocated by CalculateMemorySize() when both mEnableFrameCache
        /// and mUseFrameCache are set.
        int32_t mModelBoneCount;         // 0x00
        int32_t mBoneCount;              // 0x04
        int32_t mFrameCount;             // 0x08
        uint8_t mEnableFrameCache;       // 0x0c
        uint8_t mUseFrameCache;          // 0x0d
        uint8_t _0e[0x2];                // 0x0e
        uint64_t mMemorySize;            // 0x10
        uint64_t mBufferAlignment;       // 0x18
        detail::BufferInfo mBuffers[3];  // 0x20
    };
    static_assert(sizeof(InitializeArgument) == 0x80, "InitializeArgument size mismatch");

    struct Builder : InitializeArgument {};

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t bufferSize);
    void SetResource(const ResBoneVisibilityAnim* res);

    void ClearResult() override;
    void Calculate() override;
    void Bind(const ResModel* resModel) override;
    void Bind(const ModelObj* modelObj) override;
    void BindFast(const ResModel* resModel) override;
    void ApplyTo(ModelObj* modelObj) const override;

    const ResBoneVisibilityAnim* mResAnim = nullptr;  // 0x68
    uint8_t _70[0x10];                                // 0x70
};
static_assert(sizeof(BoneVisibilityAnimObj) == 0x80, "BoneVisibilityAnimObj size mismatch");

inline BoneVisibilityAnimObj::InitializeArgument::InitializeArgument()
    : mMemorySize(0), mBufferAlignment(0) {}

}  // namespace nn::g3d
