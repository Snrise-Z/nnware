/**
 * @file g3d_ResBoneVisibilityAnimData.h
 * @brief Data block of a bone visibility animation resource.
 */

#pragma once

#include <cstdint>

#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

/// Partial model of a g3d bone visibility animation resource's data block. Only the fields used by
/// the game are declared; the name is stored as a two-byte-length-prefixed string.
struct ResBoneVisibilityAnimData {
    uint8_t _0[0x10];                // 0x00
    nn::util::BinPtrToString mName;  // 0x10
    uint8_t _18[0x40];               // 0x18
    uint8_t mFlags;                  // 0x58
    uint8_t _59[0x7];                // 0x59
    uint16_t mBoneCount;             // 0x60
    uint16_t mFrameCount;            // 0x62
    uint8_t _64[0x4];                // 0x64
};
static_assert(sizeof(ResBoneVisibilityAnimData) == 0x68,
              "nn::g3d::ResBoneVisibilityAnimData size mismatch");

}  // namespace nn::g3d
