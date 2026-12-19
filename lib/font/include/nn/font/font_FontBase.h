/**
 * @brief Base class of the fonts.
 */

#pragma once

#include <nn/font/font_Util.h>

namespace nn::font {

/// Base class of the fonts of the font module.
class FontBase {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    FontBase() = default;
    virtual ~FontBase() = default;
};

}  // namespace nn::font
