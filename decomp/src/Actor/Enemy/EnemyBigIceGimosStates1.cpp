#include "Actor/Enemy/EnemyBigIceGimos.hpp"
#include "Types.hpp"

void EnemyBigIceGimos::executeFixed()
{

}

void EnemyBigIceGimos::executeStore()
{
    if ((s32)mStateMachine.mTimer > 0x3C) mStateMachine.change(2);
}
