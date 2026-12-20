/**
 * @brief UI Layout implementation.
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/ui2d/ui2d_Types.h>

namespace nn::font {
template <typename T>
class TagProcessorBase;
}  // namespace nn::font

namespace nn::ui2d {
class AnimResource;
class AnimTransform;
class BuildResultInformation;
class ControlCreator;
class DrawInfo;
class GraphicsResource;
class Pane;
class ResourceAccessor;
class TextSearcher;
struct BuildArgSet;
struct BuildResSet;

class Layout {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    /// The panes and resources a parts layout is built from.
    struct PartsBuildDataSet {
        uint8_t _00[0x10];  // 0x00
        Pane* mPartsPane;   // 0x10
        uint64_t _18;       // 0x18
        uint64_t _20;       // 0x20
        uint64_t _28;       // 0x28
    };

    /// Options that control how a layout is built from a named resource.
    struct BuildOption {
        /// Copied into the build arguments that Layout::BuildImpl() receives.
        bool mIsParts;  // 0x00
    };

    Layout();

    virtual ~Layout();

    virtual void DeleteAnimTransform(nn::ui2d::AnimTransform*);
    virtual void BindAnimation(nn::ui2d::AnimTransform*);
    virtual void UnbindAnimation(nn::ui2d::AnimTransform*);
    virtual void UnbindAnimation(nn::ui2d::Pane*);
    virtual void UnbindAllAnimation();

    virtual void BindAnimationAuto(gfx::Device*, const AnimResource&);

    virtual void Animate();
    virtual void UpdateAnimFrame(float frame);
    virtual void AnimateAndUpdateAnimFrame(float frame);

    virtual void Calculate(DrawInfo&, bool);
    virtual void Draw(DrawInfo&, gfx::CommandBuffer&);
    virtual void SetTagProcessor(font::TagProcessorBase<unsigned short>*);

    virtual bool BuildImpl(BuildResultInformation*, gfx::Device*, const void*, ResourceAccessor*,
                           const BuildArgSet&, const PartsBuildDataSet*);
    virtual bool BuildPartsImpl(BuildResultInformation*, gfx::Device*, const void*,
                                const PartsBuildDataSet*, BuildArgSet&, BuildResSet&, unsigned int);
    virtual Pane* BuildPaneObj(BuildResultInformation*, gfx::Device*, unsigned int, const void*,
                               const void*, const BuildArgSet&);
    virtual Layout* BuildPartsLayout(BuildResultInformation*, gfx::Device*, const char*,
                                     const PartsBuildDataSet&, const BuildArgSet&);
    virtual void CalculateImpl(DrawInfo&, bool);

    /// Builds the layout named @a name into @a resultInfo and returns whether it succeeded.
    bool BuildWithName(BuildResultInformation* resultInfo, gfx::Device* device,
                       ResourceAccessor* resourceAccessor, ControlCreator* controlCreator,
                       TextSearcher* textSearcher, const BuildOption& option, const char* name,
                       bool flag);

    static void SetAllocator(void* (*)(size_t, size_t, void*), void (*)(void*, void*), void*);
    static void* AllocateMemory(size_t, size_t);
    static void* AllocateMemory(size_t size) { return AllocateMemory(size, 4); }
    static void FreeMemory(void* src);

    /// User data passed to the allocation hooks registered with SetAllocator().
    static void* GetAllocateUserData() { return g_pAllocateUserData; }

    Pane* GetPane() const { return mPane; }
    void SetPane(Pane* pane) { mPane = pane; }

    const Size& GetSize() const { return mSize; }

    /// The name of the layout resource the layout was built from.
    const char* GetName() const { return mName; }

    /// Looks up the layout resource of the layout named @a name.
    /// @return the data of the layout resource, or null if the accessor has no such resource.
    const void* GetLayoutResourceData(const char* name) const;

    uint64_t _8;                          // 0x08
    uint64_t _10;                         // 0x10
    Pane* mPane;                          // 0x18
    uint64_t _20;                         // 0x20
    Size mSize;                           // 0x28
    const char* mName;                    // 0x30
    uint64_t _38;                         // 0x38
    ResourceAccessor* mResourceAccessor;  // 0x40
    uint64_t _48;                         // 0x48
    uint64_t _50;                         // 0x50

private:
    static void* (*g_pAllocateFunction)(size_t, size_t, void*);
    static void (*g_pFreeFunction)(void*, void*);
    static void* g_pAllocateUserData;
};
static_assert(offsetof(Layout, mSize) == 0x28, "nn::ui2d::Layout size offset mismatch");
static_assert(offsetof(Layout, mName) == 0x30, "nn::ui2d::Layout name offset mismatch");
}  // namespace nn::ui2d
