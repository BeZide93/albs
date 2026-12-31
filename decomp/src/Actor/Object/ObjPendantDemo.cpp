#include "Actor/ActorModel.hpp"
#include "Actor/Object/ObjPendant.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/InterpolateHermite.hpp"
#include "Types.hpp"

void ObjPendant::executeDemoDisappear()
{
    u32 time = mDelayTimer.mTime;
    if (time < mDelayTimer.mDuration) {
        mDelayTimer.mTime = (s32)time + 1;
        return;
    }
    u32 duration = mTransitionTimer.mDuration;
    u32 time2 = mTransitionTimer.mTime;
    if (time2 >= duration) {
        mIsVisible = false;
        mModel->setVisible(false);
        return;
    }
    mTransitionTimer.mTime = (s32)time2 + 1;
    interpolateHermite(&mPosition, &mMoveStart, &mMoveEnd, (f32)(u32)((s32)time2 + 1), 0.0f, -1.0f, (f32)(u32)duration, -0.25f);
}

void ObjPendant::enterDemoAppear()
{
    Shadow* shadow = mShadow;
    if (shadow) shadow->setVisible(false);
    mModel->setVisible(false);
    mIsVisible = false;
    mPrevPosition = mMoveStart;
    mPosition = mMoveStart;
}
