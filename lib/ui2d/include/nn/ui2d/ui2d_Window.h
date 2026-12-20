/**
 * @file Window.h
 * @brief Window pane.
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <nn/ui2d/ui2d_Pane.h>

namespace nn::ui2d {

class ResWindow;

/// A pane that draws a window frame.
class Window : public Pane {
public:
    Window();
    ~Window() override;

    NN_RUNTIME_TYPEINFO(Pane)

    void Calculate(DrawInfo&, CalculateContext&, bool) override;
    void DrawSelf(DrawInfo&, gfx::CommandBuffer&) override;

    uint8_t _da[8];               // 0xda
    uint16_t mFrameLeft;          // 0xe2
    uint16_t mFrameRight;         // 0xe4
    uint16_t mFrameTop;           // 0xe6
    uint16_t mFrameBottom;        // 0xe8
    uint8_t _ea[0x110 - 0xea];    // 0xea
    uint8_t mFrameType;           // 0x110
    uint8_t _111[0x138 - 0x111];  // 0x111
};

static_assert(sizeof(Window) == 0x138, "Window size mismatch");
static_assert(offsetof(Window, mFrameLeft) == 0xe2, "Window frame offset mismatch");

}  // namespace nn::ui2d
