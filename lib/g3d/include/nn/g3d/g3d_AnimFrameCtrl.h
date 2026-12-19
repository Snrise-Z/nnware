/**
 * @file g3d_AnimFrameCtrl.h
 * @brief Animation frame controller.
 */

#pragma once

namespace nn::g3d {

class AnimFrameCtrl;

}

namespace nn::g3d {

/// The frame controller of an animation object. It advances the animation's frame with the play
/// callback the application installs.
class AnimFrameCtrl {
public:
    /// Callback that computes the next frame of a looping animation.
    using PlayCallback = float (*)(float frame, float start, float end, void* arg);

    static float PlayLoop(float frame, float start, float end, void* arg);
    static float PlayOneTime(float frame, float start, float end, void* arg);

    /// Advances the frame by the stored frame delta using the configured play callback.
    float calc() {
        mFrame = mCallback(mFrame + mDelta, mStart, mEnd, mArg);
        return mFrame;
    }

    /// Advances the frame by @a delta using the configured play callback.
    float calc(float delta) {
        mFrame = mCallback(mFrame + delta, mStart, mEnd, mArg);
        return mFrame;
    }

    /// Evaluates the play callback at the given frame and stores the result.
    float setFrame(float frame) {
        mFrame = mCallback(frame, mStart, mEnd, mArg);
        return mFrame;
    }

    float mFrame;            // 0x00
    float mStart;            // 0x04
    float mEnd;              // 0x08
    float mDelta;            // 0x0c
    PlayCallback mCallback;  // 0x10
    void* mArg;              // 0x18
};
static_assert(sizeof(AnimFrameCtrl) == 0x20, "AnimFrameCtrl size mismatch");

}  // namespace nn::g3d
