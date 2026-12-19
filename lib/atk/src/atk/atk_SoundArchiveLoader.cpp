#include <nn/atk/detail/SoundArchiveLoader.h>

#include <nn/atk.h>

namespace nn::atk::detail {

bool SoundArchiveLoader::IsAvailable() const {
    return mSoundArchive != nullptr && mSoundArchive->IsAvailable();
}

}  // namespace nn::atk::detail
