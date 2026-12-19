/**
 * @brief VFX system implementation.
 */

#pragma once

#include <cstddef>
#include <cstdint>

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

    /// Stores the host address and the size in bytes of the common custom shader constant buffer
    /// with the given index. The custom shaders bind the buffer through
    /// BindCustomShaderUniformBlock().
    void SetCommonCustomShaderConstantBuffer(CustomShaderConstantBufferIndex index,
                                             void* host_address, unsigned long size) {
        mCommonCustomShaderConstantBufferHosts[index] = host_address;
        mCommonCustomShaderConstantBufferSizes[index] = size;
    }

    /// Returns the number of resource slots the system was initialized with.  Slots 0 to 0x1f are
    /// reserved by the system itself, the remaining slots hold the resources the game entered.
    int GetResourceCount() const { return mResourceCount; }

    /// Returns the resource in the slot with the given resource id; the slot is loaded without a
    /// range check, so the id has to be a valid slot of the resource table.
    Resource* GetResource(int resourceId) const { return mResources[resourceId]; }

    /// Returns the number of cores the system keeps per-core render state for.
    int GetCoreCount() const { return mCoreCount; }

    // The system also keeps the state of the emitter sets, emitters and particles it owns.  Only
    // the parts that are read outside of the library are modelled member by member; the rest is
    // kept as untyped storage so that the offsets stay exact.

    /// The number of cores the system has per-core render state for, taken from the config.
    int mCoreCount;            // 0x08
    uint8_t _0c[0x10 - 0x0c];  // 0x0c
    /// The per-core render state of the system, one entry per core.
    ParticleSystemCoreState* mCoreStates;  // 0x10
    /// The size in bytes of the per-core render state buffer.
    uint64_t mCoreStatesBufferSize;  // 0x18
    /// The draw parameters the emitters of a core are drawn with, one per core.
    DrawParameterArg* mCoreDrawParameters;  // 0x20
    /// The size in bytes of the draw parameter buffer.
    uint64_t mCoreDrawParametersBufferSize;  // 0x28
    uint8_t _30[0x35 - 0x30];                // 0x30
    /// Whether the emitters are calculated in batches with the compute shaders.
    bool mEnableBatchProcessStreamOut;  // 0x35
    uint8_t _36[0x64 - 0x36];           // 0x36
    /// The number of resource slots of the system, including the 0x20 slots that are reserved by
    /// the system itself.
    int mResourceCount;        // 0x64
    uint8_t _68[0x90 - 0x68];  // 0x68
    /// The resources of the system, indexed by their resource id.
    Resource** mResources;       // 0x90
    uint8_t _98[0x1170 - 0x98];  // 0x98
    /// The draw path flags the render state set callbacks were registered for, indexed by
    /// DrawPathCallbackId.
    DrawPathFlag mDrawPathFlags[8];  // 0x1170
    uint8_t _1190[0x11a0 - 0x1190];  // 0x1190
    /// The callbacks that set the render state of the emitters drawn on a draw path, indexed by
    /// DrawPathCallbackId.
    void (*mDrawPathRenderStateSetCallbacks[8])(RenderStateSetArg&);  // 0x11a0
    /// The callback the system calls for every emitter it draws.
    void (*mDrawEmitterProfilerCallback)(DrawEmitterProfilerArg&);  // 0x11e0
    uint8_t _11e8[0x1260 - 0x11e8];                                 // 0x11e8

    // Per-frame emitter and particle statistics, accumulated while the emitter sets are
    // calculated.  The derived sead::ptcl::PtclSystem reads them from its base and mirrors them
    // for its own debug output.
    uint32_t mEmitterSetCount;         // 0x1260
    uint32_t mEmitterCount;            // 0x1264
    uint32_t mCalculatedEmitterCount;  // 0x1268
    uint32_t mParticleCount;           // 0x126c
    uint32_t mParticleCount0;          // 0x1270
    uint32_t mParticleCount1;          // 0x1274
    uint32_t mParticleCount2;          // 0x1278
    uint32_t mEmitterCountLod0;        // 0x127c
    uint32_t mEmitterCountLod1;        // 0x1280
    uint32_t mEmitterCountLod2;        // 0x1284
    uint32_t mParticleCount3;          // 0x1288
    uint32_t mParticleCount4;          // 0x128c

    uint8_t _1290[0x1378 - 0x1290];  // 0x1290
    /// The host addresses of the common custom shader constant buffers, indexed by
    /// CustomShaderConstantBufferIndex.
    void* mCommonCustomShaderConstantBufferHosts[5];  // 0x1378
    /// The sizes in bytes of the common custom shader constant buffers, indexed by
    /// CustomShaderConstantBufferIndex.
    unsigned long mCommonCustomShaderConstantBufferSizes[5];  // 0x13a0

    uint8_t _13c8[0x1708 - 0x13c8];  // 0x13c8
};

static_assert(offsetof(System, mCoreCount) == 0x08, "System core count offset mismatch");
static_assert(offsetof(System, mCoreStates) == 0x10, "System core state offset mismatch");
static_assert(offsetof(System, mCoreStatesBufferSize) == 0x18,
              "System core state buffer size offset mismatch");
static_assert(offsetof(System, mCoreDrawParameters) == 0x20,
              "System core draw parameter offset mismatch");
static_assert(offsetof(System, mCoreDrawParametersBufferSize) == 0x28,
              "System core draw parameter buffer size offset mismatch");
static_assert(offsetof(System, mEnableBatchProcessStreamOut) == 0x35,
              "System batch process offset mismatch");
static_assert(offsetof(System, mResourceCount) == 0x64, "System resource count offset mismatch");
static_assert(offsetof(System, mResources) == 0x90, "System resource offset mismatch");
static_assert(offsetof(System, mDrawPathFlags) == 0x1170, "System draw path flag offset mismatch");
static_assert(offsetof(System, mDrawPathRenderStateSetCallbacks) == 0x11a0,
              "System draw path callback offset mismatch");
static_assert(offsetof(System, mDrawEmitterProfilerCallback) == 0x11e0,
              "System draw emitter profiler callback offset mismatch");
static_assert(offsetof(System, mEmitterSetCount) == 0x1260, "System emitter set count offset");
static_assert(offsetof(System, mParticleCount4) == 0x128c, "System particle count offset");
static_assert(offsetof(System, mCommonCustomShaderConstantBufferHosts) == 0x1378,
              "System common custom shader constant buffer host offset mismatch");
static_assert(offsetof(System, mCommonCustomShaderConstantBufferSizes) == 0x13a0,
              "System common custom shader constant buffer size offset mismatch");
static_assert(sizeof(System) == 0x1708, "System size mismatch");
}  // namespace nn::vfx
