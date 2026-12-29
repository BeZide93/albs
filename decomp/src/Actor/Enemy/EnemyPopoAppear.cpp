#include "Actor/Enemy/EnemyPopo.hpp"
#include "Types.hpp"

void EnemyPopo::executeReady()
{
    u32 time = mWaitTimer.mTime;
    if (time < mWaitTimer.mDuration) {
        mWaitTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Appear);
}

void EnemyPopo::executeAppear()
{
    if (!isAnimEnd()) {
        if (isAnimFrame(15.0f)) mEnemyFlags |= 0x86;
    } else {
        mStateMachine.change(cState_Walk);
    }
}
