#include <nn/g3d/g3d_ShapeObj.h>

#include <cstring>

namespace nn::g3d {

// NON_MATCHING: the transpose of the view matrix is emitted element by element instead of as a
// vectorised permutation of full vectors, and the length of the shape parameter copy is passed
// unchanged instead of being rounded down to a whole-word multiple (it is always a multiple of
// eight). The copied values and the buffer selection are identical.
void ShapeObj::CalculateShape(int viewIndex, const nn::util::neon::MatrixRowMajor4x3fType& viewMtx,
                              int lodLevel) {
    if (mNumView == 0)
        return;

    nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* buffer = nullptr;
    if (mFlags & Flag_BlockBuffer) {
        if (mSplitBlockBuffer) {
            if (mBlockBuffer != nullptr)
                buffer = &mBlockBuffer[mNumLod * viewIndex + lodLevel];
        } else {
            buffer = mBlockBuffer != nullptr ? &mBlockBuffer[lodLevel] : nullptr;
        }
    }

    Block* block = static_cast<Block*>(buffer->Map());
    // The shader reads the rotation of the view matrix transposed. The callers pass a full 4x4
    // matrix whose last column is not part of the rotation, so it is read as such.
    const auto& mtx = reinterpret_cast<const nn::util::neon::MatrixRowMajor4x4fType&>(viewMtx);
    for (int column = 0; column < 3; ++column)
        for (int row = 0; row < 4; ++row)
            block->mMtx.m[column][row] = mtx.m[row][column];
    block->mShapeFlags = mResShape->mShapeFlags;
    std::memcpy(block->mParams, mShapeParamData, mShapeParamSize);
    buffer->FlushMappedRange(0, 0x100);
    buffer->Unmap();
}

}  // namespace nn::g3d
