#include "Actor/Enemy/EnemyPawn.hpp"
#include "Actor/Enemy/EnemyPawnMode.hpp"
#include "Types.hpp"

void EnemyPawn::enterDie()
{
    die(-1);
}

void EnemyPawn::enterWalk()
{
    playAnim(0, -1, 0);
}

void EnemyPawn::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Walk) {
        if (mLife > 0) {
            mMode = cEnemyPawnMode_Chase;
            mStateMachine.change(cState_Walk);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}
