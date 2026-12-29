#include "Actor/Object/MojCurtain.hpp"
#include "Types.hpp"

void MojCurtain::executeErase()
{
    if ((s32)mStateMachine.mTimer > 0x14) mIsDead = true;
}
