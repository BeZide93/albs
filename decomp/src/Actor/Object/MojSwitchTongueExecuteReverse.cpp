#include "Actor/Object/MojSwitchTongue.hpp"

void MojSwitchTongue::executeReverse()
{
    setPullSpeed(0.008f);
    moveBack();
    if (isReturned()) mStateMachine.change(cState_Wait);
}
