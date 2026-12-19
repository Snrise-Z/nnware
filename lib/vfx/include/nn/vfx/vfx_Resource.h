#pragma once

#include <cstddef>
#include <cstdint>

#include <nn/g3d/g3d_ResFile.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_ResShader.h>
#include <nn/gfx/gfx_ResTexture.h>

namespace nn::vfx {

class Heap;
struct EmitterResource;
struct EmitterSetResource;
class System;

namespace detail {
struct BinaryData;
struct BufferSizeCalculator;
struct ResNameTableRecord;
}  // namespace detail

class Resource {
public:
    Resource(gfx::Device*, Heap*, void*, gfx::MemoryPool*, size_t, size_t, int, System*, bool,
             Resource*);
    virtual ~Resource();

    void Trace(detail::BinaryData*);
    void Finalize(Heap*);
    void TraceGfxResTextureFile(detail::BinaryData*);
    void TracePrimitiveArray(detail::BinaryData*);
    void TraceG3dPrimitiveArray(detail::BinaryData*);
    void TraceShaderBinaryArray(detail::BinaryData*);
    void TraceEmitterSetArray(detail::BinaryData*, detail::BufferSizeCalculator*);
    void InitializeEmitterGraphicsResource(EmitterResource*);
    void FinalizeEmitterResource(EmitterResource*);
    void Unrelocate(void*);
    void RegisterTextureViewToDescriptorPool(bool (*)(gfx::DescriptorSlot*, const gfx::TextureView&,
                                                      void*),
                                             void*);
    void GetTextureDescriptorSlot(gfx::DescriptorSlot*, size_t) const;
    void SearchRecordFromResNameTable(detail::ResNameTableRecord*, size_t);
    void BindExternalResTextureFile(gfx::ResTextureFile*);
    void UnregisterTextureViewFromDescriptorPool(void (*)(gfx::DescriptorSlot*,
                                                          const gfx::TextureView&, void*),
                                                 void*);
    void BindExternalG3dResFile(g3d::ResFile*);
    void BindExternalResShaderFile(gfx::ResShaderFile*, gfx::ResShaderFile*);
    void InitializeEmitterSetResource(EmitterSetResource*, detail::BufferSizeCalculator*);
    void InitializeEmitterResource(EmitterResource*, detail::BinaryData*, int,
                                   detail::BufferSizeCalculator*);
    void GetPrimitive(size_t) const;
    void GetG3dPrimitive(size_t) const;
    void SearchEmitterSetId(const char*) const;
    void SearchEmitterSetIdWithFilePath(const char*) const;
    void BindResource(int, EmitterSetResource*);
    void UnbindResource(int);
    bool IsExistChildEmitter(int) const;
    bool IsNeedFade(int) const;
    void OutputResourceInfo() const;

    /// Returns whether the resource is set up.  The flag is set when the resource is constructed
    /// and stays set while the resource exists.
    bool IsValid() const { return mIsValid; }

    /// Whether the graphics resources (the shaders and the emitter resources) of the resource are
    /// bound from outside instead of being created by the resource: the resource does not create
    /// its shaders and does not set up its emitter resources while the flag is set.
    bool mUseExternalGraphics;  // 0x08
    /// Whether the resource is set up.
    bool mIsValid;              // 0x09
    uint8_t _0a[0x540 - 0x0a];  // 0x0a
};

static_assert(offsetof(Resource, mUseExternalGraphics) == 0x08,
              "Resource external graphics offset mismatch");
static_assert(offsetof(Resource, mIsValid) == 0x09, "Resource validity offset mismatch");
static_assert(sizeof(Resource) == 0x540, "Resource size mismatch");

}  // namespace nn::vfx
