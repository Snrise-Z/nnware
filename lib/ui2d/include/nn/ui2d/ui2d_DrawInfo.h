/**
 * @file DrawInfo.h
 * @brief Per-screen draw information.
 */

#pragma once

#include <cstdint>
#include <nn/font/font_Util.h>
#include <nn/util/util_MathTypes.h>

namespace nn::font {
class GpuBuffer;
}  // namespace nn::font

namespace nn::ui2d {

class GraphicsResource;
class Layout;

/// Base draw information that a layout is calculated and drawn with.
class DrawInfo {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    DrawInfo();
    virtual ~DrawInfo();

    /// Sets the projection matrix the layout is drawn with.
    void SetProjectionMtx(const nn::util::neon::MatrixColumnMajor4x4fType& mtx);

    uint8_t _8[0x10 - 0x08];  // 0x08

    nn::util::neon::MatrixColumnMajor4x4fType mProjectionMtx;  // 0x10
    /// Matrix the panes are calculated with; the pane hierarchy's root transform.
    nn::util::MatrixT4x3fType mBaseMtx;  // 0x50
    /// Matrix the panes' vertices are transformed with while they are drawn.
    nn::util::MatrixT4x3fType mModelViewMtx;  // 0x80

    /// Scale applied to a pane when the layout scales it to the screen.
    nn::util::Float2 mScale;  // 0xb0
    /// The graphics resource the drawn panes use.
    GraphicsResource* mGraphicsResource;  // 0xb8

    /// The layout that is currently being calculated or drawn; set for the duration of
    /// nn::ui2d::Layout::CalculateImpl() and nn::ui2d::Layout::Draw().
    Layout* mLayout;  // 0xc0

    /// GPU buffers holding the vertex and pixel shader constants of the drawn screens; set up by
    /// the screen's constant buffer.
    nn::font::GpuBuffer* mVertexShaderGpuBuffer;  // 0xc8
    nn::font::GpuBuffer* mPixelShaderGpuBuffer;   // 0xd0

    uint8_t _d8[0xeb - 0xd8];  // 0xd8

    /// How the panes are drawn; set by the layout before it draws its pane hierarchy.
    uint8_t mDrawType;      // 0xeb
    uint16_t mDrawFlags;    // 0xec
    bool mModelViewLoaded;  // 0xee
    /// Set when the vertex buffer has to be bound before the next pane is drawn.
    bool mProgramDirty;  // 0xef
    uint8_t _f0;         // 0xf0
    /// Calculated from the screen's flags; passed on to the panes in the calculate context.
    uint8_t mFlags;  // 0xf1

    uint8_t _f2[0xf8 - 0xf2];  // 0xf2
};

}  // namespace nn::ui2d
