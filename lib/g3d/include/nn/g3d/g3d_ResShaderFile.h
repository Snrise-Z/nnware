/**
 * @file g3d_ResShaderFile.h
 * @brief Resource file for shader archives.
 */

#pragma once

#include <nn/util/util_BinaryFormat.h>

namespace nn::g3d {

class ResShaderArchive;

/// Resource file for shader archives (.bfsha).
class ResShaderFile : public nn::util::BinaryFileHeader {
public:
    static ResShaderFile* ResCast(void*);

    ResShaderArchive* mShaderArchive;  // 0x20
};

}  // namespace nn::g3d
