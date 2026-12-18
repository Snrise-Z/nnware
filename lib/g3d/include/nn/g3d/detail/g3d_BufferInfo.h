/**
 * @file g3d_BufferInfo.h
 * @brief Describes one of the internal buffers laid out by a g3d object's InitializeArgument.
 */

#pragma once

#include <cstdint>

namespace nn::g3d::detail {

/// Describes one of the internal buffers of a g3d object. An InitializeArgument fills in mSize and
/// mOffset with CalculateMemorySize(); the other members keep their defaults.
struct BufferInfo {
    BufferInfo() : mSize(0), mAlignment(8), mReserved(0), mOffset(static_cast<uint64_t>(-1)) {}

    uint64_t mSize;       // 0x00
    uint64_t mAlignment;  // 0x08
    uint64_t mReserved;   // 0x10
    uint64_t mOffset;     // 0x18
};
static_assert(sizeof(BufferInfo) == 0x20, "BufferInfo size mismatch");

/// Appends the buffer to the memory layout at the next eight-byte aligned offset. An
/// InitializeArgument's buffers are always eight-byte aligned.
inline void AddBuffer(uint64_t& memorySize, uint64_t& bufferAlignment, BufferInfo& buffer) {
    constexpr uint64_t alignment = 8;
    bufferAlignment = alignment;
    uint64_t offset = (memorySize + alignment - 1) & ~(alignment - 1);
    memorySize = offset + buffer.mSize;
    buffer.mOffset = offset;
}

}  // namespace nn::g3d::detail
