#include "Actor/Enemy/EnemyLikeLikeStates.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyLikeLike.hpp"
#include "Actor/Enemy/EnemyLikeLikeStateBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

void EnemyLikeLike::executeBelch()
{
    if (getAnim() == 0xA) {
        if (isAnimEnd()) ((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine)->change(0);
    } else {
        u16 timer = mTimer;
        if (timer == 0) {
            playAnim(0xA, -1, 0);
            return;
        }
        mTimer = timer - 1;
    }
}

void EnemyLikeLike::executeSwallow()
{
    if (getAnim() == 8 && isAnimEnd()) playAnim(9, -1, 0);
    u16 timer = mTimer;
    if (timer != 0) {
        mTimer = timer - 1;
    } else {
        ((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine)->change(6);
    }
}

void EnemyLikeLike::enterBelch()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, -1, 0);
    mTimer = 0x50;
    mStateAfterRun = 0;
}

void EnemyLikeLike::exitSwallow(s32 next)
{
    mIsHoldingPlayer = false;
    enablePush();
    if (next == 6) return;
    releasePlayer(true);
}

void EnemyLikeLike::enterSwallow()
{
    playAnim(8, 0, 0);
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2->startLikeLikeChew();
    mIsHoldingPlayer = true;
    disablePush();
    mTimer = 0x96;
    mStateAfterRun = 0xB;
}

EnemyLikeLike::EnemyLikeLike(ActorParam* param)
    : EnemyLikeLikeStateBase(param, false, &sEnemyLikeLikeParam)
{
    setDieAnim(0xB, -1);
    createAnim(0xC);
    for (s32 i = 0; i < 0xC; i++) {
        addAnim(i, sEnemyLikeLikeAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xC;
    mStateMachine.initialize(this, 12);
    mStateMachine.registerState(cState_Walk, "cStateBase_Walk", &EnemyLikeLikeStateBase::enterWalk, &EnemyLikeLikeStateBase::executeWalk, NULL);
    mStateMachine.registerState(cState_GoHome, "cStateBase_GoHome", &EnemyLikeLikeStateBase::enterGoHome, &EnemyLikeLikeStateBase::executeGoHome, NULL);
    mStateMachine.registerState(cState_ChasePlayer, "cStateBase_ChasePlayer", &EnemyLikeLikeStateBase::enterChasePlayer, &EnemyLikeLikeStateBase::executeChasePlayer, NULL);
    mStateMachine.registerState(cState_AttackPlayer, "cStateBase_AttackPlayer", &EnemyLikeLikeStateBase::enterAttackPlayer, &EnemyLikeLikeStateBase::executeAttackPlayer, NULL);
    mStateMachine.registerState(cState_EatStart, "cStateBase_EatStart", &EnemyLikeLikeStateBase::enterEatStart, &EnemyLikeLikeStateBase::executeEatStart, (void (EnemyLikeLike::*)(s32))&EnemyLikeLikeStateBase::exitEatStart);
    mStateMachine.registerState(cState_Eat, "cStateBase_Eat", &EnemyLikeLikeStateBase::enterEat, &EnemyLikeLikeStateBase::executeEat, (void (EnemyLikeLike::*)(s32))&EnemyLikeLikeStateBase::exitEat);
    mStateMachine.registerState(cState_Spit, "cStateBase_Spit", &EnemyLikeLikeStateBase::enterSpit, &EnemyLikeLikeStateBase::executeSpit, NULL);
    mStateMachine.registerState(cState_Run, "cStateBase_Run", &EnemyLikeLikeStateBase::enterRun, &EnemyLikeLikeStateBase::executeRun, (void (EnemyLikeLike::*)(s32))&EnemyLikeLikeStateBase::exitRun);
    mStateMachine.registerState(cState_Reaction, "cStateBase_Reaction", &EnemyLikeLikeStateBase::enterReaction, &EnemyLikeLikeStateBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cStateBase_Die", &EnemyLikeLikeStateBase::enterDie, &EnemyLikeLikeStateBase::executeDie, NULL);
    mStateMachine.registerState(cState_Swallow, "cState_Swallow", &EnemyLikeLike::enterSwallow, &EnemyLikeLike::executeSwallow, &EnemyLikeLike::exitSwallow);
    mStateMachine.registerState(cState_Belch, "cState_Belch", &EnemyLikeLike::enterBelch, &EnemyLikeLike::executeBelch, NULL);
    ((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine)->change(0);
    mStateAfterEat = 0xA;
    mEatDamage = 8;
}
