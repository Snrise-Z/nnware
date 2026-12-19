/**
 * @brief Base class of the font text writers.
 */

#pragma once

#include <cstdint>

namespace nn::font {

template <typename T>
class TagProcessorBase;

/// Base class of the font text writers.
template <typename T>
class TextWriterBase {
public:
    TextWriterBase();
    ~TextWriterBase();

    /// @return the width of @a str in pixels.
    float CalculateStringWidth(const T* str, int32_t length) const;

    /// @return the position in @a str at which a line would exceed the writer's width limit.
    const T* FindPosOfWidthLimit(const T* str, int32_t length) const;

    // The writer derives from nn::font::CharWriter, which carries the font, the character scale
    // and the glyph state; its members are not modelled here.
    uint8_t _00[0x3c];  // 0x00

    /// The maximum width of a line. Lines that would be wider are wrapped.
    float mWidthLimit;  // 0x3c

    uint8_t _40[0x18];  // 0x40

    /// Processes the tags of the text and controls how it is laid out.
    TagProcessorBase<T>* mTagProcessor;  // 0x58

    uint8_t _60[0x8];  // 0x60
};

}  // namespace nn::font
