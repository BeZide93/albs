#include "Actor/Object/ObjOctorokRock.hpp"
#include "Types.hpp"

void ObjOctorokRock::executeBreak()
{
    if ((s32)mStateMachine.mTimer > 0x1E) mStateMachine.change(cState_Idle);
}
