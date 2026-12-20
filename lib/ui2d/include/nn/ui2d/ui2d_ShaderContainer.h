/**
 * @file ShaderContainer.h
 * @brief Shaders registered by a resource accessor.
 */

#pragma once

#include <nn/gfx/gfx_Device.h>
#include <nn/util/util_IntrusiveList.h>

namespace nn::ui2d {

class ShaderInfo;

/// Keeps the shaders a resource accessor loaded, each one registered under its name.
class ShaderContainer {
public:
    ~ShaderContainer();

    /// Finalizes every shader of the container and frees the entry that holds it.
    void Finalize(gfx::Device* device);

    /// Registers the shader named @a name.
    /// @return the shader, or null if no memory is left for the entry that holds it.
    ShaderInfo* RegisterShader(const char* name, bool flag);

    /// @return the shader registered under @a name, or null if there is none.
    ShaderInfo* FindShaderByName(const char* name) const;

private:
    /// The registered shaders. An entry is an internal node that holds the name the shader was
    /// registered under and the ShaderInfo itself, so the container keeps the list of entries as
    /// its implementation does.
    util::detail::IntrusiveListImplementation mShaderList;  // 0x00
};
static_assert(sizeof(ShaderContainer) == 0x10, "ShaderContainer size mismatch");

}  // namespace nn::ui2d
