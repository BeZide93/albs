#include "Actor/Enemy/EnemyOmugai.hpp"
#include "Types.hpp"

void EnemyOmugai::enterWait()
{
    playAnim(1, -1, 0);
    turnToShell(false);
    setMoveKind(0);
    if (tryFall(0, NULL, false, 0)) mStateMachine.change(cState_Reaction);
}

void EnemyOmugai::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_FlyWait) {
        if (mLife > 0) {
            if (!mHasShell) {
                mStateMachine.change(cState_Wait);
                return;
            }
            mStateMachine.change(cState_FlyHide);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}
