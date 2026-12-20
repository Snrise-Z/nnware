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

    /// Whether the dirty parameters of the LOD level selected by the given mask still need to be
    /// converted.
    bool Test(uint32_t lodMask) const { return (mDirtyLods & lodMask) != 0; }
    /// Marks the dirty parameters of the LOD level selected by the given mask as converted.
    void Reset(uint32_t lodMask) { mDirtyLods &= ~lodMask; }

    /// The dirty parameter bits of the given LOD level, one bit per shader parameter.
    uint32_t* GetDirtyParams(int lodLevel) const {
        return static_cast<uint32_t*>(mData2) + lodLevel * mNumWords;
    }
    /// The number of 32-bit words one set of dirty parameter bits occupies.
    int32_t GetNumWords() const { return mNumWords; }

private:
    void* mData;         // 0x00
    void* mData2;        // 0x08
    int32_t mCount;      // 0x10
    int32_t mNumWords;   // 0x14
    int32_t mNumBits;    // 0x18
    uint8_t mIsDirty;    // 0x1c
    uint8_t mDirtyLods;  // 0x1d
};
static_assert(sizeof(FlagSet) == 0x20, "FlagSet size mismatch");

}  // namespace nn::g3d::detail
