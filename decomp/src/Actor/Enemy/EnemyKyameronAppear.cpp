#include "Actor/Enemy/EnemyKyameron.hpp"

void EnemyKyameron::executeAppear()
{
    if (isAnimEnd()) {
        mMoveTime = 0;
        mStateMachine.change(cState_Move);
    }
}
