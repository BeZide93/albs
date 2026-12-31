#include "Actor/Object/MojIcePillar.hpp"
#include "Actor/Object/ObjWinder.hpp"

void MojIcePillar::executeBreak()
{
    mStateMachine.change(cState_Erase);
}

void MojIcePillar::executeErase()
{
    ((ActorParam*)&mParamProfile)->markRemoved();
    mIsDead = true;
}
