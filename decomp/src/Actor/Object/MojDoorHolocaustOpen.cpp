#include "Actor/Object/MojDoorHolocaust.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MojDoorHolocaust::executeClose()
{
    if ((s32)mStateMachine.mTimer != 0) {
        setAnimSpeed(1.0f);
        setSubAnimSpeed(1.0f);
        mStateMachine.change(cState_TurnBack);
    }
}

void MojDoorHolocaust::enterOpen()
{
    f32 floatArg = mFloatArg;
    mIsOpened = true;
    if (toInt(floatArg) != 1) mIsEventWanted = true;
    playAnim(0);
    playSubAnim(0);
    s32 openFrames = toUInt(getAnimEndFrame());
    mOpenTimer.mDuration = openFrames;
    if (openFrames == 0) {
        mOpenTimer.mRate = 0.0f;
    } else {
        mOpenTimer.mRate = 1.0f / (f32)(u32)openFrames;
    }
    mOpenTimer.mTime = 0;
    updateCollisionBody();
}
