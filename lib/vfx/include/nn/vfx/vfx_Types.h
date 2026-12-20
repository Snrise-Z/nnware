/**
 * @file vfx_Types.h
 * @brief Types shared by the VFX classes.
 */

#pragma once

namespace nn {
namespace gfx {
class DescriptorSlot;
class GpuAddress;
}  // namespace gfx

namespace util {
namespace neon {
struct Vector3fType;
struct Vector4fType;
}  // namespace neon
}  // namespace util

namespace vfx {

class CallbackSet;
class Emitter;
class EmitterSet;
class Handle;
class Heap;
class Resource;
class System;
class ViewParam;

struct DrawEmitterProfilerArg;
struct DrawParameterArg;
struct EmitReservationInfo;
struct EmitterCalculateLodArg;
struct EmitterDrawCullArg;
struct EmitterResource;
struct EmitterSetResource;
struct ParticleSystemCoreState;
struct RenderStateSetArg;

namespace detail {

struct SortData;

/// How the particles of a sorted list are ordered.
enum ParticleSortType : int;

}  // namespace detail

/// Which buffer of a double-buffered emitter set is calculated.
enum BufferSwapMode : int;

/// Result of calculating one emitter.
enum EmitterCalculationResult : int;

/// Index of a custom shader constant buffer. The original enum is unsigned, so the library
/// widens the index to an address offset as an unsigned value.
enum CustomShaderConstantBufferIndex : unsigned int;

/// Which custom shader texture a sampler slot of a custom shader samples.
enum CustomShaderTextureType : int;

/// Shader stage an emitter is drawn with.
enum ShaderType : int;

/// Id of a draw path render state set callback.
enum DrawPathCallbackId : int;

/// Bit flag of a draw path a render state set callback applies to.
enum DrawPathFlag : int;

}  // namespace vfx
}  // namespace nn
