/**
 * @file ControlSrc.h
 * @brief Control source data.
 */

#pragma once

namespace nn::ui2d {

class ResExtUserData;

/// The control source data that a control is built from.
class ControlSrc {
public:
    /// Name of the control that this source describes.
    const char* mName;  // 0x00

    const ResExtUserData* FindExtUserDataByName(const char* name) const;
    const char* FindFunctionalAnimName(const char* name) const;
};

}  // namespace nn::ui2d
