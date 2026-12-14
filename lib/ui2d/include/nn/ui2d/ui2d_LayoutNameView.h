/**
 * @brief Layout name view.
 */

#pragma once

#include <cstdint>

namespace nn::ui2d {

/// Exposes the name of the layout resource a layout was built from; the layout itself keeps it
/// private.
struct LayoutNameView {
    uint8_t _0[0x30];   // 0x00
    const char* mName;  // 0x30
};

}  // namespace nn::ui2d
