/**
 * @brief Resource material for models.
 */

#pragma once

#include <cstdint>

#include <nn/g3d/g3d_ResRenderInfo.h>
#include <nn/gfx/gfx_Types.h>
#include <nn/util/util_BinTypes.h>
#include <nn/util/util_ResDic.h>

namespace nn::g3d {

typedef void* TextureRef;

class ResShaderParam;

class ResMaterial {
public:
    uint64_t BindTexture(nn::g3d::TextureRef (*)(char const*, void*), void*);
    void ForceBindTexture(nn::g3d::TextureRef const&, char const*);
    void ReleaseTexture();
    void Setup(gfx::Device*);
    void Cleanup(gfx::Device*);
    void Reset();
    void Reset(uint32_t);
    const nn::g3d::ResRenderInfo* FindRenderInfo(char const* name) const;

    uint8_t _0[0x18];                                    // 0x00
    nn::util::BinTPtr<ResRenderInfo> pRenderInfoArray;   // 0x18
    nn::util::BinTPtr<nn::util::ResDic> pRenderInfoDic;  // 0x20
    uint8_t _28[0x8];                                    // 0x28
    /// The texture views of the material's texture slots.
    const nn::gfx::detail::TextureViewImpl<nn::gfx::ApiVariationNvn8>** mTextureViewArray;  // 0x30
    uint8_t _38[0x20];                                                                      // 0x38
    /// The shader parameters of the material.
    ResShaderParam* mShaderParams;  // 0x58
    uint8_t _60[0x8];               // 0x60
    /// The initial values of the shader parameters.
    uint8_t* mShaderParamData;  // 0x68
    uint8_t _70[0x28];          // 0x70
    /// The descriptor slots of the bound textures.
    uint64_t* mDescriptorArray;  // 0x98
    uint8_t _a0[0x9];            // 0xa0
    /// The number of texture slots.
    uint8_t mTextureCount;  // 0xa9
    /// The number of shader parameters.
    uint16_t mShaderParamCount;  // 0xaa
    /// When nonzero, CalculateMaterial() converts the material's shader parameters even if none of
    /// the dirty flags are set.
    uint16_t mShaderParamFlags;  // 0xac
    /// The size of the shader parameter data in bytes.
    uint16_t mShaderParamDataSize;  // 0xae
    uint8_t _b0[0x4];               // 0xb0
};

}  // namespace nn::g3d
