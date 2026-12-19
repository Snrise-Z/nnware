/**
 * @file AnimResource.h
 * @brief UI animation resource.
 */

#pragma once

#include <cstdint>

#include <nn/ui2d/ui2d_AnimGroupEntry.h>

namespace nn::ui2d {

/// A resource that holds the animations a layout can be bound to.
class AnimResource {
public:
    void Set(const void* data);
    const char* GetTagName() const;
    uint16_t GetGroupCount() const;
    const AnimGroupEntry* GetGroupArray() const;
};

}  // namespace nn::ui2d
