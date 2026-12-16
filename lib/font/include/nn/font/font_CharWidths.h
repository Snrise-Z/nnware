#pragma once

#include <cstdint>

namespace nn::font {

/// The horizontal metrics of a character.
struct CharWidths {
    int8_t left;   // 0x0
    int8_t right;  // 0x1
    int8_t width;  // 0x2
};

}  // namespace nn::font
