#include <nn/g3d/g3d_ResMaterial.h>

namespace nn::g3d {

const ResRenderInfo* ResMaterial::FindRenderInfo(const char* name) const {
    const nn::util::ResDic* dic = pRenderInfoDic.Get();
    if (dic == nullptr)
        return nullptr;

    int index = dic->FindIndex(name);
    if (index == nn::util::ResDic::Npos)
        return nullptr;

    return &pRenderInfoArray.Get()[index];
}

}  // namespace nn::g3d
