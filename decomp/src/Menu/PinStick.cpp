#include "Menu/Pin.hpp"

void Pin::executeStick()
{
    if (!mStateAnim.isPlaying()) mStateMachine.change(cState_Invalid);
}
