#include <nn/ui2d/ui2d_Pane.h>

#include <nn/ui2d/ui2d_DrawInfo.h>

namespace nn::ui2d {

void Pane::CalculateContext::Set(const DrawInfo& drawInfo, const Layout* layout) {
    // The graphics resource keeps its constant data at a fixed offset.
    mGraphicsData = reinterpret_cast<const uint8_t*>(drawInfo.mGraphicsResource) + 0x78;
    mBaseMtx = &drawInfo.mBaseMtx;
    mScale = drawInfo.mScale;
    mAlphaScale = 1.0f;
    mAdjustLocation = (drawInfo.mFlags & 1) != 0;
    mIgnoreInvisible = (drawInfo.mFlags & 2) != 0;
    mIgnoreInfluencedAlpha = (drawInfo.mFlags & 4) != 0;
    mForceCalculate = false;
    mLayout = layout;
}

void Pane::m19(DrawInfo& drawInfo, CalculateContext& context, bool flag) {
    Calculate(drawInfo, context, flag);
}

}  // namespace nn::ui2d
