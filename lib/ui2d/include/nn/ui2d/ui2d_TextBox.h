/**
 * @file TextBox.h
 * @brief Text box pane.
 */

#pragma once

#include <cstdint>
#include <nn/font/font_Util.h>
#include <nn/ui2d/ui2d_Pane.h>

namespace nn::ui2d {

/// A pane that renders a formatted text string.
class TextBox : public Pane {
public:
    NN_RUNTIME_TYPEINFO(Pane)

    TextBox();
    ~TextBox() override;

    /// Callback used by the text writer to find where a line has to be broken.
    class WordWrapCallback {
    public:
        virtual const uint16_t* GetLineBreakLimit(const uint16_t* str, const uint16_t* strEnd) = 0;
    };
};

}  // namespace nn::ui2d
