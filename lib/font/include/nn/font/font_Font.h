/**
 * @brief Base class of the concrete fonts.
 */

#pragma once

#include <cstdint>
#include <nn/font/font_FontBase.h>

namespace nn::font {

/// Base class of the concrete fonts (resource fonts and scalable fonts).
class Font : public FontBase {
public:
    NN_RUNTIME_TYPEINFO(FontBase)

    Font();
    ~Font() override;

private:
    uint16_t _08;  // 0x08
};

}  // namespace nn::font
