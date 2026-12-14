/**
 * @brief VFX system implementation.
 */

#pragma once

#include <nn/gfx/gfx_Types.h>
#include <nn/vfx/vfx_Config.h>
#include <nn/vfx/vfx_Types.h>

// this class is massive
namespace nn::vfx {

/// The VFX system owns the emitter sets that the game creates and calculates.  It is the entry
/// point of the VFX library.
class System {
public:
    System(nn::vfx::Config const&);

    virtual ~System();
    virtual void Initialize(nn::vfx::Heap*, nn::vfx::Heap*, nn::vfx::Config const&);

    /// Finalizes and frees the resource at the given resource id.
    void ClearResource(Heap*, int);

    /// Registers a resource with the system.
    bool EntryResource(Heap*, void*, int, bool, Resource*);

    /// Allocates an emitter from the emitter pool.
    Emitter* AllocEmitter();

    void InitializeEmitter(Emitter*);
    void FinalizeEmitter(Emitter*);

    /// Creates an emitter set from the emitter set resource with the given emitter id.  The handle
    /// is filled in with the new emitter set.
    bool CreateEmitterSetId(Handle*, int, int, int, int, Heap*, bool);
    bool CreateEmitterSetId(Handle*, int, int, int, Heap*, bool);

    /// Creates a manual emitter set that is not driven by an emitter set resource.
    bool CreateManualEmitterSetId(Handle*, int, int, int, int, int, EmitReservationInfo*, Heap*,
                                  CallbackSet*, int);

    void KillEmitterSet(EmitterSet*, bool);
    void KillEmitterSetGroup(int);
    void KillAllEmitterSet();
    void RemoveEmitterSetList(EmitterSet*);

    /// Prepares the system for the next frame.
    void BeginFrame();

    /// Calculates every emitter set that the game registered and fills the sort buffers.
    void Calculate(int, float, BufferSwapMode);

    void SetViewParam(int, gfx::CommandBuffer*, ViewParam*);
    void AddSortBuffer(int, int, unsigned int);
    void DrawSortBuffer(int, gfx::CommandBuffer*, bool, void*);
    void DrawEmitter(gfx::CommandBuffer*, Emitter*, bool, void*, DrawParameterArg*);

    /// Swaps the current and the previous frame's sort buffers.
    void SwapBuffer();

    /// Maps size bytes of the temporary buffer with the given index and returns the host address.
    void* AllocFromTempBuffer(int, gfx::GpuAddress*, unsigned long);

    /// Flushes the temporary buffers that were mapped with AllocFromTempBuffer.
    void FlushTempBuffer();

    /// Returns the emitter set id of the emitter set that contains the emitter with the given id,
    /// or -1.
    int SearchEmitterSetId(const char*, int) const;

    void SetDrawPathRenderStateSetCallback(DrawPathCallbackId, DrawPathFlag,
                                           void (*)(RenderStateSetArg&));
    /// Returns the callback that was registered for the first draw path that matches flag, or null.
    void (*GetDrawPathRenderStateSetCallback(DrawPathFlag))(RenderStateSetArg&);

    void AddComputeShaderEmitterList(Emitter*);
    void BatchCalculationComputeShaderEmitter(gfx::CommandBuffer*, void*, unsigned int);

    /// Fills list with the particles of emitter that are sorted by sortType and returns whether the
    /// list is not empty.
    bool GetSortedParticleList(detail::SortData**, int*, Emitter*, detail::ParticleSortType,
                               int) const;

    void InvokeBeforeRenderCallbacks(gfx::CommandBuffer*, Emitter*, ShaderType, void*,
                                     DrawParameterArg*);
    void RegisterTextureViewToDescriptorPool(bool (*)(gfx::DescriptorSlot*, const gfx::TextureView&,
                                                      void*),
                                             void*);
    void RegisterSamplerToDescriptorPool(bool (*)(gfx::DescriptorSlot*, const gfx::Sampler&, void*),
                                         void*);

    char _0[0x1700];
};
}  // namespace nn::vfx
