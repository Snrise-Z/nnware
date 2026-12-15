/**
 * @file Group.h
 * @brief Named group of panes.
 */

#pragma once

#include <nn/util.h>
#include <nn/util/util_IntrusiveList.h>

namespace nn::ui2d {

class Pane;
class ResGroup;

/// A named set of panes. Animations bind their group contents to the panes of the group with the
/// matching name.
class Group {
public:
    /// A pane in a group's pane list.
    class PaneNode {
    public:
        util::IntrusiveListNode mNode;  // 0x00
        Pane* mPane;                    // 0x10
    };

    typedef util::IntrusiveList<PaneNode,
                                util::IntrusiveListMemberNodeTraits<PaneNode, &PaneNode::mNode>>
        PaneList;

    Group(const char* name);
    Group(const ResGroup* resGroup, Pane* rootPane);
    virtual ~Group();

    void AppendPane(Pane* pane);
    const char* GetName() const { return mName; }

    util::IntrusiveListNode mListNode;  // 0x08
    PaneList mPaneList;                 // 0x18
    const char* mName;                  // 0x28
    /// Groups that are not user allocated are destroyed together with their group container.
    bool mIsUserAllocated;  // 0x30
};

static_assert(sizeof(Group) == 0x38, "Group size mismatch");

}  // namespace nn::ui2d
