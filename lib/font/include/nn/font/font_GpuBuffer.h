/**
 * @brief GPU buffer the font module uploads data to.
 */

#pragma once

#include <cstdint>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_MemoryPool.h>

namespace sead {
class Heap;
}

namespace nn::font {

/// A GPU buffer that holds data uploaded to the device.
class GpuBuffer {
public:
    /// Arguments describing how the buffer's memory should be set up.
    struct InitializeArg {
        uint32_t mType;                                                           // 0x00
        uint64_t mSize;                                                           // 0x08
        uint32_t mCount;                                                          // 0x10
        nn::gfx::detail::MemoryPoolImpl<nn::gfx::ApiVariationNvn8>* mMemoryPool;  // 0x18
        uint64_t mOffset;                                                         // 0x20
        void* (*mAllocateFunction)(uint64_t, uint64_t, void*);                    // 0x28
        sead::Heap* mHeap;                                                        // 0x30
        uint8_t mFlag38;                                                          // 0x38
        uint8_t mFlag39;                                                          // 0x39
        uint8_t _3a[6];                                                           // 0x3a
    };
    static_assert(sizeof(InitializeArg) == 0x40,
                  "nn::font::GpuBuffer::InitializeArg size mismatch");

    GpuBuffer()
        : mFlags(0), mBuffers(nullptr), mSize(0), mAlignment(1), mCount(0), mMapIndex(-1),
          mIndex(0), mMappedPtr(nullptr) {}

    bool Initialize(nn::gfx::TDevice<nn::gfx::ApiVariationNvn8>* device, const InitializeArg& arg);
    void Map(int32_t index);
    void Unmap();

    void SetIndex(int32_t index) { mIndex = index; }

private:
    uint32_t mFlags;      // 0x00
    uint32_t _04;         // 0x04
    void* mBuffers;       // 0x08
    uint64_t mSize;       // 0x10
    uint64_t mAlignment;  // 0x18
    uint32_t mCount;      // 0x20
    int32_t mMapIndex;    // 0x24
    int32_t mIndex;       // 0x28
    void* mMappedPtr;     // 0x30
    void* mFencePtr;      // 0x38
};
static_assert(sizeof(GpuBuffer) == 0x40, "nn::font::GpuBuffer size mismatch");

}  // namespace nn::font
