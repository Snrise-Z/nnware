/**
 * @brief Information about a resource font.
 */

#pragma once

#include <cstdint>
#include <nn/font/font_CharWidths.h>

namespace nn::font {

/// Information stored in the FINF block of a resource font.
struct FontInformation {
    uint8_t _00;                         // 0x00
    uint8_t mHeight;                     // 0x01
    uint8_t mWidth;                      // 0x02
    uint8_t mAscent;                     // 0x03
    int16_t mLineFeed;                   // 0x04
    uint16_t mDefaultGlyphIndex;         // 0x06
    CharWidths mDefaultCharWidths;       // 0x08
    uint8_t mCharacterCode;              // 0x0b
    uint32_t mTextureGlyphLayoutOffset;  // 0x0c
    uint32_t mCharWidthTableOffset;      // 0x10
    uint32_t mCharMapOffset;             // 0x14
};
static_assert(sizeof(FontInformation) == 0x18, "FontInformation size mismatch");

}  // namespace nn::font
