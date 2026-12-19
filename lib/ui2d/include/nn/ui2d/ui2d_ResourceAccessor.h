/**
 * @file ResourceAccessor.h
 * @brief Resource accessor used while a layout is built.
 */

#pragma once

#include <nn/font/font_Util.h>

namespace nn::ui2d {

/// Looks up the resources a layout needs.
class ResourceAccessor {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    ResourceAccessor();
    virtual ~ResourceAccessor();
};

}  // namespace nn::ui2d
