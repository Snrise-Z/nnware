/**
 * @brief Font that is rasterised at runtime by a texture cache.
 */

#pragma once

#include <cstdint>
#include <nn/font/font_Font.h>

namespace nn::font {

class TextureCache;

/// A font that can be rasterised at runtime by a TextureCache.
class ScalableFont : public Font {
public:
    NN_RUNTIME_TYPEINFO(Font)

    /// Arguments describing how the font's glyphs are rasterised.
    struct InitializeArg {
        nn::font::TextureCache* mTextureCache;  // 0x00
        uint32_t mSize;                         // 0x08
        uint16_t mIndex;                        // 0x0c
        uint8_t mBorderEffect;                  // 0x0e
        uint8_t mStyle;                         // 0x0f
        uint32_t mFlags;                        // 0x10

        void SetDefault();
    };

    ScalableFont();
    ~ScalableFont() override;

    int32_t GetWidth() const override;
    int32_t GetHeight() const override;

    void Initialize(const InitializeArg& arg);

    /// Re-registers the glyphs of the alternate character set.
    void RegisterAlternateCharGlyph() const;

private:
    uint8_t _10[0x38 - 0x10];  // 0x10
};

}  // namespace nn::font
