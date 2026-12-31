#include "Actor/Object/MojFanBase.hpp"
#include "Types.hpp"

void MojFanBase::executeToOff()
{
    u32 time = mDelayTimer.mTime;
    if (time < mDelayTimer.mDuration) {
        mDelayTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Off);
}

void MojFanBase::enterOn()
{

}
