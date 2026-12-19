/**
 * @brief Base class of the fonts.
 */

#pragma once

#include <cstdint>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_Device.h>

namespace nn::font {

/// Base class of the fonts of the font module.
class FontBase {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    FontBase() = default;
    virtual ~FontBase() = default;

    /// Releases the font's graphics resources.
    virtual void Finalize(nn::gfx::Device* device) = 0;

    /// @return the width of the font in pixels.
    virtual int32_t GetWidth() const = 0;
    /// @return the height of the font in pixels.
    virtual int32_t GetHeight() const = 0;
};

}  // namespace nn::font
