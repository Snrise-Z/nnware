#include <nn/font/font_ResFontBase.h>

namespace nn::font {

int32_t ResFontBase::GetWidth() const {
    return mFontInformation->mWidth;
}

int32_t ResFontBase::GetHeight() const {
    return mFontInformation->mHeight;
}

}  // namespace nn::font
