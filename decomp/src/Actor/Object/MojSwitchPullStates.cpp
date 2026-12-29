#include "Actor/Object/MojSwitchPull.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MojSwitchPull::executeReverse()
{
    setPullSpeed(0.008f);
    moveBack();
    if (isReturned()) mStateMachine.change(cState_Wait);
}

void MojSwitchPull::enterMove()
{
    playSE(sead::SafeString("SE_SwitchPull_PULL_START"), NULL);
    mIsEndSoundPlayed = false;
}
