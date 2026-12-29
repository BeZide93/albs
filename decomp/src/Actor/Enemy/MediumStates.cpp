#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemyMediumState.hpp"
#include "Types.hpp"

void EnemyMedium::executeAngry()
{
    Animator* angryAnimator = mAngryAnimator;
    if (angryAnimator) {
        angryAnimator->update();
        mAngryAnimator->apply(mModel, 0);
    }
    bool v5 = isAnimEnd();
    if (v5) {
        EnemyMedium* main = getMain();
        if (main && (u8)main->mStateMachine.mState != 0x16) main->mStateMachine.change(0x1D);
        s16 args = mArgs[1];
        if ((u8)args != 0) {
            s32 v9 = (u8)args < 4 && (u8)args >= 2 ? (u8)args - 2 : -1;
            if ((v9 >> 0x1F) + 1 != 0) goto L41;
        }
        mPulseKind = mLife <= 0 ? 0 : 1;
        for (s32 i = 0; (u32)i < 2; i++) {
            EnemyMedium* clone = getClone(i);
            if (clone) clone->mPulseKind = clone->mLife <= 0 ? 0 : 1;
        }
    }
L41:;
    mAngryEvent.update();
}

void EnemyMedium::executeDummy()
{

}

void EnemyMedium::executeGuard()
{
    if (!isAnimEnd()) return;
    EnemyMedium* main = getMain();
    if (main && (u8)main->mStateMachine.mState != 0x16) main->mStateMachine.change(4);
    changeCloneStates(cEnemyMediumState_ChantToWall);
}
