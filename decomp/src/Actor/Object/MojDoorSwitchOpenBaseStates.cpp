#include "Actor/Object/MojDoorSwitchOpenBase.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MojDoorSwitchOpenBase::enterOpen()
{
    mIsOpened = true;
    mIsEventWanted = true;
    updateCollisionBody();
    playAnim(0);
    if (mSubAnimator) playSubAnim(0);
    s32 frames = toUInt(getAnimEndFrame());
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    playSE(sead::SafeString("SE_Door_OPEN"), NULL);
}

void MojDoorSwitchOpenBase::executeCloseStay()
{
    if ((u16)mArgs[1] == 1) {
        if (mIsOpenRequested) {
            mStateMachine.change(cState_Open);
            mIsOpenRequested = false;
        }
    } else if (isFlagOn(1)) {
        mStateMachine.change(cState_Open);
    }
}
