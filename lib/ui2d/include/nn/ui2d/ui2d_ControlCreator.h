/**
 * @file ControlCreator.h
 * @brief Control creator.
 */

#pragma once

#include <nn/gfx/gfx_Device.h>
#include <nn/ui2d/ui2d_ControlBase.h>
#include <nn/ui2d/ui2d_ControlSrc.h>

namespace nn::ui2d {

class Layout;

/// Creates the controls of a layout from their control source data.
class ControlCreator {
public:
    virtual ~ControlCreator() {}

    virtual ControlBase* CreateControl(gfx::Device* device, Layout* layout, const ControlSrc& src);
    virtual ControlBase* CreateControlImpl_(const ControlSrc& src, Layout* layout) = 0;
};

}  // namespace nn::ui2d
