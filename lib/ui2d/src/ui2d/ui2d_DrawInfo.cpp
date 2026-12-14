#include <nn/ui2d/ui2d_DrawInfo.h>

namespace nn::ui2d {

void DrawInfo::SetProjectionMtx(const nn::util::neon::MatrixColumnMajor4x4fType& mtx) {
    mProjectionMtx = mtx;
}

}  // namespace nn::ui2d
