/**
 * @file g3d_MaterialObj.h
 * @brief Material object of a model.
 */

#pragma once

#include <cstddef>
#include <cstdint>

#include <nn/g3d/detail/g3d_BufferInfo.h>
#include <nn/g3d/detail/g3d_FlagSet.h>
#include <nn/gfx/gfx_Common.h>

namespace nn::gfx::detail {
template <typename TApiVariation>
class BufferImpl;
}

namespace nn::g3d {

class ResMaterial;

/// The runtime material of a model. The object is laid out inside the model object's buffer by
/// Initialize().
class MaterialObj {
public:
    struct InitializeArgument {
        /// Computes the size and the layout of the object's internal buffers.
        void CalculateMemorySize();

        const ResMaterial* mResMaterial;  // 0x00
        int32_t mMaterialCount;           // 0x08
        uint32_t _0c;                     // 0x0c
        uint64_t mMemorySize;             // 0x10
        uint64_t mBufferAlignment;        // 0x18
        detail::BufferInfo mBuffers[5];   // 0x20
    };
    static_assert(sizeof(InitializeArgument) == 0xc0, "InitializeArgument size mismatch");

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t bufferSize);

    /// Patches the pointers of the copied shader parameters that reference another parameter.
    void InitializeDependPointer();

    /// Converts the shader parameters that changed for the given LOD level into the material's
    /// block buffer and clears the level's dirty bits.
    void CalculateMaterial(int lodLevel);

    /// The material resource the object was initialized from.
    const ResMaterial* GetResMaterial() const { return mResMaterial; }

    /// The application data that is attached to the material.
    void* GetUserData() const { return mUserData; }
    /// Attaches application data to the material.
    void SetUserData(void* userData) { mUserData = userData; }

private:
    /// The block buffer that holds the material's dynamic data for the given LOD level, or null if
    /// the material has no block buffer.
    nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* GetBuffer(int lodLevel);

    template <bool isStatic>
    void ConvertDirtyParams(void* buffer, uint32_t* dirtyParams);

    const ResMaterial* mResMaterial;  // 0x00
    uint16_t mFlags;                  // 0x08
    uint8_t mMaterialCount;           // 0x0a
    uint8_t _0b;                      // 0x0b
    uint32_t _0c;                     // 0x0c
    detail::FlagSet mFlagSet;         // 0x10
    void* mBlockBufferMemoryPool;     // 0x30
    uint64_t mBlockBufferOffset;      // 0x38

    /// The gfx buffers that hold the material's dynamic data.
    nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* mBufferArray;  // 0x40
    /// The copy of the shader parameter data the material converts.
    uint8_t* mShaderParamData;  // 0x48
    /// The texture views bound to the material.
    const nn::gfx::detail::TextureViewImpl<nn::gfx::ApiVariationNvn8>** mTextureViewArray;  // 0x50
    /// The descriptor slots of the bound textures.
    uint64_t* mDescriptorArray;  // 0x58
    /// The size of one material's dynamic data block.
    uint64_t mBufferSize;  // 0x60
    void* mUserData;       // 0x68
    void* mBuffer;         // 0x70
    /// Invoked whenever a texture binding changes.
    void (*mTextureViewChangeCallback)(MaterialObj*, int32_t);  // 0x78
};
static_assert(sizeof(MaterialObj) == 0x80, "nn::g3d::MaterialObj size mismatch");

}  // namespace nn::g3d
