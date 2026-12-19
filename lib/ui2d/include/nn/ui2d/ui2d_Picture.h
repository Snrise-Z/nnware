/**
 * @file Picture.h
 * @brief Picture pane.
 */

#pragma once

#include <cstdint>
#include <nn/ui2d/ui2d_Pane.h>

namespace nn::ui2d {

class ResPicture;

/// A pane that draws a picture.
class Picture : public Pane {
public:
    Picture();
    ~Picture() override;

    NN_RUNTIME_TYPEINFO(Pane)

    void Calculate(DrawInfo&, CalculateContext&, bool) override;
    void DrawSelf(DrawInfo&, gfx::CommandBuffer&) override;

    uint8_t _e0[0x108 - 0xe0];  // 0xe0
};

static_assert(sizeof(Picture) == 0x108, "Picture size mismatch");

}  // namespace nn::ui2d
