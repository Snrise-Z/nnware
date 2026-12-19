/**
 * @file g3d_MaterialAnimObj.h
 * @brief Material animation object of a model.
 */

#pragma once

#include <cstddef>
#include <cstdint>

#include <nn/g3d/detail/g3d_BufferInfo.h>
#include <nn/g3d/g3d_AnimObj.h>
#include <nn/gfx/gfx_Common.h>

namespace nn::g3d {

class ModelObj;

}

namespace nn::g3d {

class ResMaterialAnim;
class ResModel;

/// An animation object that animates the materials of a model.
class MaterialAnimObj : public AnimObj {
public:
    MaterialAnimObj() = default;

    struct InitializeArgument {
        InitializeArgument();

        void CalculateMemorySize();

        /// A frame cache buffer is allocated by CalculateMemorySize() when both mEnableFrameCache
        /// and mUseFrameCache are set.
        int32_t mMaterialCount;          // 0x00
        int32_t mAnimCount;              // 0x04
        int32_t mNodeCount;              // 0x08
        int32_t mTextureCount;           // 0x0c
        int32_t mFrameCount;             // 0x10
        uint8_t mEnableFrameCache;       // 0x14
        uint8_t mUseFrameCache;          // 0x15
        uint8_t _16[0x2];                // 0x16
        uint64_t mMemorySize;            // 0x18
        uint64_t mBufferAlignment;       // 0x20
        detail::BufferInfo mBuffers[6];  // 0x28
    };
    static_assert(sizeof(InitializeArgument) == 0xe8, "InitializeArgument size mismatch");

    struct Builder : InitializeArgument {};

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t bufferSize);
    void SetResource(const ResMaterialAnim* res);

    void ClearResult() override;
    void Calculate() override;
    void Bind(const ResModel* resModel) override;
    void Bind(const ModelObj* modelObj) override;
    void BindFast(const ResModel* resModel) override;
    void ApplyTo(ModelObj* modelObj) const override;

    const ResMaterialAnim* mResAnim = nullptr;  // 0x68
    uint8_t _70[0x20];                          // 0x70
    /// The texture views bound to the animation.
    const nn::gfx::detail::TextureViewImpl<nn::gfx::ApiVariationNvn8>** mTextureViewArray;  // 0x90
    /// The descriptor slots of the bound textures.
    uint64_t* mDescriptorArray;  // 0x98
};
static_assert(sizeof(MaterialAnimObj) == 0xa0, "MaterialAnimObj size mismatch");

inline MaterialAnimObj::InitializeArgument::InitializeArgument()
    : mMemorySize(0), mBufferAlignment(8) {}

}  // namespace nn::g3d
