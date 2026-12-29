#include "Actor/Object/MojSunlight.hpp"

void MojSunlight::executeToLong()
{
    mStateMachine.change(cState_Long);
}
