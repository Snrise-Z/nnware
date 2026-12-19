/**
 * @file g3d_ResSkeletalAnimData.h
 * @brief Data block of a skeletal animation resource.
 */

#pragma once

#include <cstdint>

#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

/// Partial model of a g3d skeletal animation resource's data block. Only the fields used by the
/// game are declared; the name is stored as a two-byte-length-prefixed string.
struct ResSkeletalAnimData {
    uint8_t _0[0x10];                // 0x00
    nn::util::BinPtrToString mName;  // 0x10
    uint8_t _18[0x30];               // 0x18
    uint8_t mFlags;                  // 0x48
    uint8_t _49[0x7];                // 0x49
    int32_t mFrameCount;             // 0x50
    uint8_t _54[0x4];                // 0x54
    uint16_t mBoneCount;             // 0x58
    uint8_t _5a[0x6];                // 0x5a
};
static_assert(sizeof(ResSkeletalAnimData) == 0x60, "nn::g3d::ResSkeletalAnimData size mismatch");

}  // namespace nn::g3d
