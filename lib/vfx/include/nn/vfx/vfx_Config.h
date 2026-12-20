/**
 * @brief VFX configuration.
 */

#pragma once

#include <cstdint>

#include <nn/gfx/gfx_Types.h>
#include <nn/vfx/vfx_Heap.h>

namespace nn::vfx {

/// Configuration of a VFX system.  The game's particle configuration fills it in and passes it to
/// System::Initialize(); the capacities and work sizes decide how much memory the system reserves
/// for its emitter sets, emitters and internal buffers.
class Config {
public:
    virtual ~Config();

    /// The graphics device the system creates its resources on.
    nn::gfx::Device* mDevice = nullptr;  // 0x08
    /// The heap the system allocates the buffers it keeps for its whole lifetime from.
    Heap* mStaticHeap = nullptr;  // 0x10
    /// The heap the system allocates the buffers it swaps every frame from.
    Heap* mDynamicHeap = nullptr;  // 0x18
    /// The number of emitters the system reserves memory for.
    int32_t mEmitterCount = 0x40;  // 0x20
    /// The number of emitter sets the system reserves memory for.
    int32_t mEmitterSetCount = 0x20;  // 0x24
    /// The number of stripe sub systems the system initializes.
    int32_t mStripeSystemCount = 0x20;  // 0x28
    /// The number of super stripe sub systems the system initializes.
    int32_t mSuperStripeSystemCount = 0x20;  // 0x2c
    /// The number of resource slots of the system; the first 0x20 are reserved by the system.
    int32_t mResourceCount = 8;  // 0x30
    uint8_t _34[0x4];            // 0x34
    /// The work size in bytes of the temporary buffer the emitters are drawn through.
    uint64_t mTempBufferWorkSize = 0x10000;  // 0x38
    /// The maximum number of particles of one emitter that the per-core sort buffers hold; the
    /// particle sort of an emitter with more particles fails.
    int32_t mMaxSortParticleCount = 0x400;  // 0x40
    /// Whether the system suppresses its output log.
    bool mSuppressOutputLog = false;  // 0x44
    uint8_t _45[0x3];                 // 0x45
    /// The number of cores the system keeps per-core render state for.
    int32_t mCoreCount = 1;  // 0x48
    uint8_t _4c = 0;         // 0x4c
    uint8_t _4d = 1;         // 0x4d
    uint8_t _4e = 0;         // 0x4e
    /// Whether the emitters are calculated in batches with the compute shaders.
    bool mEnableBatchProcessStreamOut = false;  // 0x4f
    /// The work size in bytes of the memory pool the system's buffer allocator allocates its
    /// buffers from.
    uint64_t mSystemWorkSize = 0x100000;  // 0x50
};
static_assert(sizeof(Config) == 0x58, "nn::vfx::Config size mismatch");

}  // namespace nn::vfx
