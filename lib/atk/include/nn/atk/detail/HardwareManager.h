/**
 * @brief Hardware manager of the audio renderer.
 *
 * The declaration is owned by the game's audio library; this header only makes it available
 * under the nnware include path.
 */

#pragma once

// Included through a path relative to this file so that the include does not resolve to this header
// itself when the nnware include directory comes first.
#include "../../../../../../../aal/include/nn/atk/detail/HardwareManager.h"
