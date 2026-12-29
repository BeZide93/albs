#include "Actor/TagSwitchPause.hpp"

void TagSwitchPause::executeOnEnd()
{
    if (mIsEventRunning) return;
    mStateMachine.change(cState_OnWait);
}

void TagSwitchPause::executeOffEnd()
{
    if (mIsEventRunning) return;
    mStateMachine.change(cState_OffWait);
}

void TagSwitchPause::executeOnWait()
{
    if (!isFlagOn(0)) mStateMachine.change(cState_OffStart);
}
