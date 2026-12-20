#include <nn/g3d/g3d_ShapeObj.h>

#include <cstring>

namespace nn::g3d {

// NON_MATCHING: the transpose of the view matrix is emitted element by element instead of as a
// vectorised permutation of full vectors, the block buffer's null check is emitted before the split
// check, and the length of the shape parameter copy is passed unchanged instead of being rounded
// down to a whole-word multiple (it is always a multiple of eight).
void ShapeObj::CalculateShape(int viewIndex, const nn::util::neon::MatrixRowMajor4x3fType& viewMtx,
                              int lodLevel) {
    if (mNumView == 0)
        return;

    nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* buffer =
        GetBlockBuffer(viewIndex, lodLevel);

    Block* block = static_cast<Block*>(buffer->Map());
    // The NEON matrix stores every row as a four-float vector, so the view matrix is read as a
    // row-major 4x4 whose first three columns hold the rotation the shader reads transposed.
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
