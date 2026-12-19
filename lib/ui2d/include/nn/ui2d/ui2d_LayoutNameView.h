/**
 * @brief Layout name view.
 */

#pragma once

#include <cstdint>

namespace nn::ui2d {

/// Exposes the name of the layout resource a layout was built from. nn::ui2d::Layout declares the
/// member and exposes it through GetName() now, but the game tree still reads it through this view,
/// so the view is kept until its users are switched over.
struct LayoutNameView {
    uint8_t _0[0x30];   // 0x00
    const char* mName;  // 0x30
};

}  // namespace nn::ui2d
