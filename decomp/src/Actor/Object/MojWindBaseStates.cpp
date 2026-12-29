#include "Actor/Object/MojWindBase.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MojWindBase::executeToOff()
{
    bool isLarge = mIsLarge;
    u32 time = mDelayTimer.mTime;
    if (mDelayTimer.mDuration <= time) {
        if (!isLarge) {
            playSE(sead::SafeString("SE_FanS_MOVE_END"), NULL);
        } else {
            playSE(sead::SafeString("SE_FanL_MOVE_END"), NULL);
        }
        mStateMachine.change(cState_Off);
        return;
    }
    mDelayTimer.mTime = (s32)time + 1;
    if (!isLarge) {
        playSE2(sead::SafeString("SE_FanS_MOVE"), NULL);
        return;
    }
    playSE2(sead::SafeString("SE_FanL_MOVE"), NULL);
}

void MojWindBase::enterOn()
{
    mCollider.mIsEnabled = true;
}
