#include "Gfx/WorldCapture.hpp"

void WorldCapture::sleep()
{
    mStateMachine.change(cState_Sleep);
}
