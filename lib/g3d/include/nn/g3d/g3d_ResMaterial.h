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
    uint8_t _28[0x8C];                                   // 0x28
};

}  // namespace nn::g3d
