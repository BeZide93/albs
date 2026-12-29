#include "Hud/HangonGauge.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void HangonGauge::executeDownLoop()
{
    if (mRate >= mPrevRate) {
        mColorLoopAnim.stop();
        mConsumeLoopAnim.stop();
        mColorAnim.showFirstFrame();
        mConsumeAnim.showFirstFrame();
        mStateMachine.change(cState_Plus);
    }
}

void HangonGauge::executeDownOnce()
{
    f32 prevRate = mPrevRate;
    if (prevRate != mRate) {
        if (prevRate < 0.0f) {
            prevRate = 0.0f;
        } else if (prevRate > 1.0f) {
            prevRate = 1.0f;
        }
        mFollowAnim.setFrame(toInt((1.0f - prevRate) * mProgressFrames));
        mFollowTimer = 0;
    }
    if (!mColorAnim.isPlaying() && !mConsumeAnim.isPlaying()) {
        if (!(mRate >= 0.0f)) {
            mStateMachine.change(cState_Minus);
            return;
        }
        mStateMachine.change(cState_Plus);
    }
}
