/**
 * @file Window.h
 * @brief Window pane.
 */

#pragma once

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

    uint8_t _e0[0x138 - 0xe0];  // 0xe0
};

static_assert(sizeof(Window) == 0x138, "Window size mismatch");

}  // namespace nn::ui2d
