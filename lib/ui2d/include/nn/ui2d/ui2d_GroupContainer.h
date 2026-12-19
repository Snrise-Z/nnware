/**
 * @file GroupContainer.h
 * @brief Named groups of a layout.
 */

#pragma once

namespace nn::ui2d {

class Group;

/// Holds the groups a layout builds and looks them up by name; animations bind their groups
/// through it.
class GroupContainer {
public:
    Group* FindGroupByName(const char* name);
};

}  // namespace nn::ui2d
