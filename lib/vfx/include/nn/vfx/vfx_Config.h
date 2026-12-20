/**
 * @brief VFX configuration.
 */

#pragma once

#include <cstdint>

#include <nn/gfx/gfx_Types.h>

namespace nn::vfx {

/// Configuration of a VFX system.  The game's particle configuration fills it in and passes it to
/// System::Initialize(); the capacities and work sizes decide how much memory the system reserves
/// for its emitter sets, emitters and internal buffers.
class Config {
public:
    virtual ~Config();

    /// The graphics device the system creates its resources on.
    nn::gfx::Device* mDevice;  // 0x08
    uint8_t _10[0x10];         // 0x10
    /// The number of emitters the system reserves memory for.
    int32_t mEmitterCount;  // 0x20
    /// The number of emitter sets the system reserves memory for.
    int32_t mEmitterSetCount;  // 0x24
    /// The number of stripe sub systems the system initializes.
    int32_t mStripeSystemCount;  // 0x28
    /// The number of super stripe sub systems the system initializes.
    int32_t mSuperStripeSystemCount;  // 0x2c
    /// The number of resource slots of the system; the first 0x20 are reserved by the system.
    int32_t mResourceCount;  // 0x30
    uint8_t _34[0x4];        // 0x34
    /// The work size in bytes of the temporary buffer the emitters are drawn through.
    uint64_t mTempBufferWorkSize;  // 0x38
    uint8_t _40[0x8];              // 0x40
    /// The number of cores the system keeps per-core render state for.
    int32_t mCoreCount;  // 0x48
    uint8_t _4c[0x4];    // 0x4c
    /// The work size in bytes of the system's static buffers.
    uint64_t mSystemWorkSize;  // 0x50
    uint8_t _58[0x28];         // 0x58
    /// The number of emitter groups the system keeps emitter sets for.
    int32_t mEmitterGroupCount;  // 0x80
    uint8_t _84[0xc];            // 0x84
};
static_assert(sizeof(Config) == 0x90, "nn::vfx::Config size mismatch");

}  // namespace nn::vfx
