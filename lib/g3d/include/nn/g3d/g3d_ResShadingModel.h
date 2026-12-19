/**
 * @file g3d_ResShadingModel.h
 * @brief Shading model of a shader archive.
 */

#pragma once

#include <cstdint>

namespace sead {
template <typename T>
class SafeStringBase;
}

namespace nn::util {
class ResDic;
}

namespace nn::g3d {

class ResShaderOption;
class ResShaderProgram;

/// A shading model of a shader archive.
///
/// This is a partial declaration: only the members used by the game are exposed here.
class ResShadingModel {
public:
    /// One vertex attribute declared by the shading model.
    struct Attribute {
        uint8_t _0;        // 0x0
        int8_t mLocation;  // 0x1: the vertex shader slot of the attribute, -1 if it is unused
    };
    static_assert(sizeof(Attribute) == 0x2, "nn::g3d::ResShadingModel::Attribute size mismatch");

    ResShaderProgram* FindStaticOption(const sead::SafeStringBase<char>& name) const;

    uint8_t _00[0x10];  // 0x00
    /// The names of the static shader options of the shading model.
    nn::util::ResDic* mStaticOptionDic;  // 0x10
    /// The shader options of the shading model.
    ResShaderOption* mShaderOptions;  // 0x18
    /// The names of the dynamic shader options of the shading model.
    nn::util::ResDic* mDynamicOptionDic;  // 0x20
    /// The vertex attributes of the shading model.
    const Attribute* mAttributes;  // 0x28
    /// The names of the vertex attributes.
    nn::util::ResDic* mAttributeDic;  // 0x30
    uint8_t _38[0x28];                // 0x38
    ResShaderProgram* mPrograms;      // 0x60
    uint8_t _68[0x28];                // 0x68
    /// Application specific data attached to the shading model.
    void* mEx;             // 0x90
    uint8_t _98[0x14];     // 0x98
    uint16_t mProgramNum;  // 0xac
    uint8_t _ae[0x4];      // 0xae
    /// The number of vertex attributes the shading model declares.
    uint8_t mAttributeNum;     // 0xb2
    uint8_t mSamplerNum;       // 0xb3
    uint8_t mUniformBlockNum;  // 0xb4
    uint8_t _b5[0xb];          // 0xb5
};

}  // namespace nn::g3d
