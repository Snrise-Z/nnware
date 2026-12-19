/**
 * @file TextSearcher.h
 * @brief Message lookup for text boxes.
 */

#pragma once

#include <cstdint>

namespace nn::ui2d {

class Layout;
class TextBox;

/// Looks a message up by name and fills the information a text box needs to display it.
class TextSearcher {
public:
    struct TextInfo {
        const char16_t* mString;  // 0x00
        int32_t mLength;          // 0x08
        int32_t mPage;            // 0x0c
        int32_t mMessageIndex;    // 0x10
    };

    struct TextInfoUtf8 {
        const char* mString;    // 0x00
        int32_t mLength;        // 0x08
        int32_t mPage;          // 0x0c
        int32_t mMessageIndex;  // 0x10
    };

    virtual ~TextSearcher() = default;

    virtual void SearchText(TextInfo* info, const char* name, Layout* layout, TextBox* textBox,
                            Layout* layout2);
    virtual void SearchTextUtf8(TextInfoUtf8* info, const char* name, Layout* layout,
                                TextBox* textBox, Layout* layout2);
};

}  // namespace nn::ui2d
