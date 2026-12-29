#include "Actor/Enemy/EnemyHockBockBullet.hpp"
#include "Types.hpp"

void EnemyHockBockBullet::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Move) return;
    mStateMachine.change(mLife <= 0 ? 2 : 0);
}

void EnemyHockBockBullet::enterReaction()
{

}
