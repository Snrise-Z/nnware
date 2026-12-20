/**
 * @file ResourceAccessor.h
 * @brief Base class of the resource accessors a layout is built with.
 */

#pragma once

#include <cstdint>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_Texture.h>

namespace nn::font {
class FontBase;
class ResFont;
}  // namespace nn::font

namespace nn::ui2d {

class ResourceTextureInfo;
class ShaderInfo;

/// Looks up the resources a layout needs. The lookups are pure virtual in the original, but are
/// declared without a pure specifier here because the subclasses of the game tree do not override
/// them yet.
class ResourceAccessor {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    ResourceAccessor();
    virtual ~ResourceAccessor();

    /// Hands the callback every texture view the accessor loaded when the slot is registered.
    virtual void RegisterTextureViewToDescriptorPool(
        bool (*callback)(gfx::DescriptorSlot*, const gfx::TTextureView<gfx::ApiVariationNvn8>&,
                         void*),
        void* userData);
    /// Hands the callback every texture view the accessor loaded when the slot is unregistered.
    virtual void UnregisterTextureViewFromDescriptorPool(
        void (*callback)(gfx::DescriptorSlot*, const gfx::TTextureView<gfx::ApiVariationNvn8>&,
                         void*),
        void* userData);

    /// Releases the resources the accessor acquired.
    virtual void Finalize(gfx::Device* device);

    /// Looks up the resource with the four character tag @a type and the name @a name.
    /// @param size the size of the resource data is stored here when it is not null.
    /// @return the data of the resource, or null if the accessor has no such resource.
    virtual void* FindResourceByName(uint64_t* size, unsigned int type, const char* name);
    virtual void* FindResourceByName(uint64_t* size, unsigned int type, const char* name) const;
    virtual void* FindResourceByName(unsigned int type, const char* name);
    virtual void* FindResourceByName(unsigned int type, const char* name) const;

    /// @return the font named @a name, or null if the accessor has no such font.
    virtual nn::font::FontBase* AcquireFont(gfx::Device* device, const char* name);
    /// @return the texture information named @a name, or null if the accessor has no such texture.
    virtual ResourceTextureInfo* AcquireTexture(gfx::Device* device, const char* name);
    /// @return the shader named @a name, or null if the accessor has no such shader.
    virtual ShaderInfo* AcquireShader(gfx::Device* device, const char* name);

    /// Loads the texture named @a name into @a info.
    virtual bool LoadTexture(ResourceTextureInfo* info, gfx::Device* device, const char* name);
    /// Loads the font named @a name.
    /// @return the loaded font, or null if the accessor has no such font.
    virtual nn::font::ResFont* LoadFont(gfx::Device* device, const char* name);
    /// Loads the shader named @a name into @a info.
    virtual bool LoadShader(ShaderInfo* info, gfx::Device* device, const char* name);
};

}  // namespace nn::ui2d
