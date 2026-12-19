/**
 * @brief Cache of the glyph textures of the scalable fonts.
 */

#pragma once

#include <cstdint>
#include <nn/font/font_FontBase.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include <nn/gfx/gfx_Texture.h>
#include <nn/gfx/gfx_Types.h>

namespace sead {
class Heap;
}

namespace nn::font {

/// Caches the glyph textures of the scalable fonts.
class TextureCache {
public:
    /// Arguments describing how the texture cache's memory should be set up.
    struct InitializeArg {
        uint32_t mGlyphCount;                                   // 0x00
        uint32_t _04;                                           // 0x04
        void* (*mAllocateFunction)(uint64_t, uint64_t, void*);  // 0x08
        sead::Heap* mHeap;                                      // 0x10
        uint8_t _18[0x4dd0 - 0x18];                             // 0x18
    };

    TextureCache();
    virtual ~TextureCache();

    void Initialize(nn::gfx::Device* device, const InitializeArg& arg, nn::gfx::MemoryPool* pool,
                    int64_t size, uint64_t offset);
    void RegisterTextureViewToDescriptorPool(
        bool (*callback)(nn::gfx::DescriptorSlot*,
                         const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>&, void*),
        void* user_data);

    void CompleteTextureCache();
    void ResetTextureCache();
    void UpdateTextureCache();

private:
    uint8_t _08[0x1bb8 - 0x08];  // 0x08
};

}  // namespace nn::font
