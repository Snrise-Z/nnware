#include <nn/atk.h>

namespace nn::atk {

bool SoundArchive::IsAvailable() const {
    return mFileReader != nullptr;
}

}  // namespace nn::atk
