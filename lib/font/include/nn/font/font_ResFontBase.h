/**
 * @brief Base class of the fonts stored in a resource archive.
 */

#pragma once

#include <nn/font/font_Font.h>
#include <nn/font/font_FontInformation.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Texture.h>

namespace nn::font {

/// Base class of the fonts stored in a resource archive.
class ResFontBase : public Font {
public:
    ~ResFontBase() override;

    int32_t GetWidth() const override;
    int32_t GetHeight() const override;

    /// Registers the font's texture views with the graphics device's descriptor pool.
    void RegisterTextureViewToDescriptorPool(
        bool (*callback)(nn::gfx::DescriptorSlot*,
                         const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>&, void*),
        void* user_data);

private:
    void* mResourceBuffer;              // 0x10
    void* mResource;                    // 0x18
    FontInformation* mFontInformation;  // 0x20
    uint8_t _28[0xa8 - 0x28];           // 0x28
};
static_assert(sizeof(ResFontBase) == 0xa8, "ResFontBase size mismatch");

}  // namespace nn::font
