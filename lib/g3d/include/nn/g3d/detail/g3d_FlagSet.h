/**
 * @file g3d_FlagSet.h
 * @brief Bit set tracking which shader keys of a g3d object are dirty.
 */

#pragma once

#include <cstdint>

namespace nn::g3d::detail {

/// A set of bit flags with room for several consecutive indices. Initialize() points the set at a
/// caller-provided buffer; the Caclulate() pass then merges the bit ranges the callers set.
class FlagSet {
public:
    void Initialize(int numBits, int count, void* data, uint64_t dataSize);
    void Caclulate();

private:
    void* mData;         // 0x00
    void* mData2;        // 0x08
    uint32_t mCount;     // 0x10
    uint32_t mNumWords;  // 0x14
    uint32_t mNumBits;   // 0x18
    uint16_t _1c;        // 0x1c
};
static_assert(sizeof(FlagSet) == 0x20, "FlagSet size mismatch");

}  // namespace nn::g3d::detail
