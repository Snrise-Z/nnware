#include <nn/ui2d/ui2d_Group.h>

#include <new>

#include <nn/ui2d/ui2d_Layout.h>

namespace nn::ui2d {

Group::Group(const char* name) : mName(name), mIsUserAllocated(false) {}

void Group::AppendPane(Pane* pane) {
    void* memory = Layout::AllocateMemory(sizeof(PaneNode));
    if (memory == nullptr)
        return;

    PaneNode* node = new (memory) PaneNode;
    node->mPane = pane;
    mPaneList.push_back(*node);
}

}  // namespace nn::ui2d
