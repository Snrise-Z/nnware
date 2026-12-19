/**
 * @file AnimGroupEntry.h
 * @brief Animation group entry.
 */

#pragma once

namespace nn::ui2d {

/// A group entry in an animation resource. The name is stored inline at the start of the entry.
struct AnimGroupEntry {
    char mName[0x24];
};

}  // namespace nn::ui2d
