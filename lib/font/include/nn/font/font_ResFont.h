/**
 * @brief Font loaded from a resource archive.
 */

#pragma once

#include <cstdint>
#include <nn/font/font_ResFontBase.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_MemoryPool.h>

namespace nn::font {

/// A font loaded from a resource archive.
class ResFont : public ResFontBase {
public:
    ResFont();
    ~ResFont() override;

    void SetResource(nn::gfx::Device* device, void* resource,
                     nn::gfx::TMemoryPool<nn::gfx::ApiVariationNvn8>* pool, int64_t size,
                     uint64_t offset);

private:
    /// The remainder of the resource font's internal state.
    uint8_t _10[0xa8 - sizeof(ResFontBase)];  // 0x10
};

}  // namespace nn::font
