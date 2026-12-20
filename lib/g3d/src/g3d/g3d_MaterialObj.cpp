#include <nn/g3d/g3d_MaterialObj.h>

#include <cstring>

#include <nn/g3d/g3d_ResMaterial.h>
#include <nn/g3d/g3d_ResShaderParam.h>
#include <nn/gfx/detail/gfx_Buffer-api.nvn.8.h>

namespace nn::g3d {

nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* MaterialObj::GetBuffer(int lodLevel) {
    if ((mFlags & 1) == 0)
        return nullptr;

    nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* buffer = mBufferArray;
    return buffer != nullptr ? buffer + lodLevel : nullptr;
}

// NON_MATCHING: the buffers' default reserved/offset members and their sizes are stored per
// buffer instead of being grouped, and the registers differ; the resulting layout is identical.
void MaterialObj::InitializeArgument::CalculateMemorySize() {
    const ResMaterial* res = mResMaterial;

    for (detail::BufferInfo& buffer : mBuffers)
        buffer = detail::BufferInfo();
    mMemorySize = 0;
    mBufferAlignment = 8;

    const int32_t numSets = mMaterialCount > 1 ? mMaterialCount + 1 : 1;
    const int32_t flagSize = (((res->mShaderParamCount + 31) >> 3) & 0x3ffc) * numSets;
    mBuffers[0].mSize = static_cast<uint64_t>(flagSize);
    mBuffers[1].mSize = (res->mShaderParamDataSize + 7) & ~static_cast<uint64_t>(7);
    mBuffers[2].mSize = static_cast<uint64_t>(res->mTextureCount) * 8;
    mBuffers[3].mSize = static_cast<int64_t>(mMaterialCount) * 0x48;
    mBuffers[4].mSize = static_cast<uint64_t>(res->mTextureCount) * 8;

    if (mBuffers[0].mSize != 0)
        detail::AddBuffer(mMemorySize, mBufferAlignment, mBuffers[0]);
    if (mBuffers[1].mSize != 0)
        detail::AddBuffer(mMemorySize, mBufferAlignment, mBuffers[1]);
    if (mBuffers[2].mSize != 0)
        detail::AddBuffer(mMemorySize, mBufferAlignment, mBuffers[2]);
    if (mBuffers[3].mSize != 0)
        detail::AddBuffer(mMemorySize, mBufferAlignment, mBuffers[3]);
    if (mBuffers[4].mSize != 0)
        detail::AddBuffer(mMemorySize, mBufferAlignment, mBuffers[4]);
}

// NON_MATCHING: register allocation and the placement of the null and size checks differ; the
// same pointers are installed and the same data is copied.
bool MaterialObj::Initialize(const InitializeArgument& arg, void* buffer, size_t bufferSize) {
    if (arg.mBufferAlignment == 0 || arg.mMemorySize > bufferSize)
        return false;

    const ResMaterial* res = arg.mResMaterial;
    mResMaterial = res;
    mFlags = 0;
    mMaterialCount = static_cast<uint8_t>(arg.mMaterialCount);

    uint8_t* shaderParamData = nullptr;
    if (buffer != nullptr && arg.mBuffers[1].mSize != 0)
        shaderParamData = static_cast<uint8_t*>(buffer) + arg.mBuffers[1].mOffset;
    mShaderParamData = shaderParamData;
    std::memcpy(shaderParamData, res->mShaderParamData, res->mShaderParamDataSize);

    void* textureViewArray = nullptr;
    void* descriptorArray = nullptr;
    if (buffer != nullptr) {
        if (arg.mBuffers[2].mSize != 0)
            textureViewArray = static_cast<uint8_t*>(buffer) + arg.mBuffers[2].mOffset;
        if (arg.mBuffers[4].mSize != 0)
            descriptorArray = static_cast<uint8_t*>(buffer) + arg.mBuffers[4].mOffset;
    }
    mTextureViewArray =
        reinterpret_cast<const nn::gfx::detail::TextureViewImpl<nn::gfx::ApiVariationNvn8>**>(
            textureViewArray);
    mDescriptorArray = static_cast<uint64_t*>(descriptorArray);

    void* blockBuffer = nullptr;
    if (buffer != nullptr && arg.mBuffers[3].mSize != 0)
        blockBuffer = static_cast<uint8_t*>(buffer) + arg.mBuffers[3].mOffset;
    mBlockBufferMemoryPool = nullptr;
    mBlockBufferOffset = 0;
    mBufferArray =
        static_cast<nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>*>(blockBuffer);

    mBufferSize = 0;
    mUserData = nullptr;
    mBuffer = buffer;

    void* flagData = nullptr;
    if (buffer != nullptr && arg.mBuffers[0].mSize != 0)
        flagData = static_cast<uint8_t*>(buffer) + arg.mBuffers[0].mOffset;
    mFlagSet.Initialize(res->mShaderParamCount, mMaterialCount, flagData, arg.mBuffers[0].mSize);

    for (int i = 0, count = res->mTextureCount; i < count; ++i) {
        mTextureViewArray[i] = res->mTextureViewArray[i];
        mDescriptorArray[i] = res->mDescriptorArray[i];
    }

    InitializeDependPointer();

    return true;
}

// NON_MATCHING: only the instruction selection for the 4*numWords byte count differs: the
// original derives that count through a conditional select before the shift. The same range is
// cleared.
void MaterialObj::CalculateMaterial(int lodLevel) {
    if (mBufferSize == 0)
        return;

    mFlagSet.Caclulate();

    const uint32_t lodMask = 1u << lodLevel;
    if (!mFlagSet.Test(lodMask) && mResMaterial->mShaderParamFlags == 0)
        return;

    void* mapped = GetBuffer(lodLevel)->Map();

    mFlagSet.Reset(lodMask);
    ConvertDirtyParams<false>(mapped, mFlagSet.GetDirtyParams(lodLevel));

    const int32_t numWords = mFlagSet.GetNumWords();
    if (numWords >= 1)
        std::memset(mFlagSet.GetDirtyParams(lodLevel), 0, numWords * sizeof(uint32_t));

    GetBuffer(lodLevel)->FlushMappedRange(0, mBufferSize);
    GetBuffer(lodLevel)->Unmap();
}

// NON_MATCHING: the parameter fields and the shader parameter data are loaded in a different
// order; the same pointers are patched.
void MaterialObj::InitializeDependPointer() {
    for (int i = 0, count = mResMaterial->mShaderParamCount; i < count; ++i) {
        const ResShaderParam& param = mResMaterial->mShaderParams[i];
        if (i == param.mSourceIndex)
            continue;

        uint64_t* slot =
            reinterpret_cast<uint64_t*>(mShaderParamData + param.mDataOffset + param.mOffset - 4);
        *slot = reinterpret_cast<uint64_t>(mShaderParamData +
                                           mResMaterial->mShaderParams[param.mSourceIndex].mOffset);
    }
}

}  // namespace nn::g3d
