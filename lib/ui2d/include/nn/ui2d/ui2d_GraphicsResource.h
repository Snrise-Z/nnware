/**
 * @file GraphicsResource.h
 * @brief Graphics resource shared by the panes of a layout.
 */

#pragma once

#include <cstdint>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_Types.h>

namespace nn::ui2d {

/// The graphics resource used by a layout while it calculates and draws its panes.
class GraphicsResource {
public:
    GraphicsResource();
    ~GraphicsResource();

    void Setup(gfx::Device* device, int32_t arg, gfx::MemoryPool* pool = nullptr, int64_t arg3 = 0,
               uint64_t arg4 = 0);
    void Finalize(gfx::Device* device);

    void RegisterCommonSamplerSlot(bool (*func)(gfx::DescriptorSlot*, const gfx::Sampler&, void*),
                                   void* arg);
    void UnregisterCommonSamplerSlot(void (*func)(gfx::DescriptorSlot*, const gfx::Sampler&, void*),
                                     void* arg);

private:
    uint8_t _0[0xab8];
};

static_assert(sizeof(GraphicsResource) == 0xab8, "GraphicsResource size mismatch");

}  // namespace nn::ui2d
