/**
 * @brief Base class of the font text writers.
 */

#pragma once

#include <cstdint>

namespace nn::font {

/// Base class of the font text writers.
template <typename T>
class TextWriterBase {
public:
    TextWriterBase();
    ~TextWriterBase();

    /// @return the position in str at which a line would exceed the writer's width limit.
    const T* FindPosOfWidthLimit(const T* str, int32_t length) const;
};

}  // namespace nn::font
