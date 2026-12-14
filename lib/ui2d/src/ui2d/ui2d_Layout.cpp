#include <nn/ui2d/ui2d_Layout.h>

#include <nn/ui2d/ui2d_DrawInfo.h>
#include <nn/ui2d/ui2d_Pane.h>

namespace nn::ui2d {

void* (*Layout::g_pAllocateFunction)(size_t, size_t, void*);
void (*Layout::g_pFreeFunction)(void*, void*);
void* Layout::g_pAllocateUserData;

void Layout::SetAllocator(void* (*allocateFunction)(size_t, size_t, void*),
                          void (*freeFunction)(void*, void*), void* userData) {
    g_pAllocateFunction = allocateFunction;
    g_pFreeFunction = freeFunction;
    g_pAllocateUserData = userData;
}

void* Layout::AllocateMemory(size_t size, size_t alignment) {
    return g_pAllocateFunction(size, alignment, g_pAllocateUserData);
}

void Layout::FreeMemory(void* src) {
    g_pFreeFunction(src, g_pAllocateUserData);
}

void Layout::SetTagProcessor(font::TagProcessorBase<unsigned short>* processor) {
    mPane->SetTagProcessor(processor);
}

void Layout::Calculate(DrawInfo& drawInfo, bool flag) {
    CalculateImpl(drawInfo, flag);
}

void Layout::CalculateImpl(DrawInfo& drawInfo, bool flag) {
    if (mPane == nullptr)
        return;

    Pane::CalculateContext context;
    context.Set(drawInfo, this);

    drawInfo.mLayout = this;
    mPane->Calculate(drawInfo, context, flag);
    drawInfo.mLayout = nullptr;
}

void Layout::Draw(DrawInfo& drawInfo, gfx::CommandBuffer& commandBuffer) {
    if (mPane == nullptr)
        return;

    drawInfo.mProgramDirty = true;
    drawInfo.mDrawType = 6;
    drawInfo.mDrawFlags = 0;
    drawInfo.mLayout = this;

    mPane->Draw(drawInfo, commandBuffer);

    drawInfo.mLayout = nullptr;
}

}  // namespace nn::ui2d
