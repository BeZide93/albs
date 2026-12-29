#include "Actor/Enemy/EnemyStalParts.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyStal.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays16.hpp"
#include "Types.hpp"

extern s32 data_0069A8D4;
extern s32 data_0069A8D8;

f32 EnemyStal::getDamageRate(HitInfo* hit)
{
    return (u8)mStateMachine.mState == cState_Fake ? 0.0f : 1.0f;
}

void EnemyStal::enterAttack()
{
    mSpeed = 0.0f;
    playAnim(0, -1, 0);
}

void EnemyStal::enterReaction()
{

}

void EnemyStal::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    playAnim(1, -1, 0);
}

EnemyReactionKind EnemyStal::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind state = (EnemyReactionKind)(u8)mStateMachine.mState;
    if (state != cRT_None) state = reaction;
    return state;
}

void EnemyStal::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 3 && state != 4 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    stopFall(&mVelocity.y);
    s32 state2 = (u8)mStateMachine.mState;
    if (state2 != 0) state2 = 1;
    mIsBeeTarget = state2;
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyStal::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyStal::executeFake()
{
    applyGravity(&mVelocity.y, true, getGravity());
}

void EnemyStal::executeMove()
{
    applyGravity(&mVelocity.y, true, getGravity());
    s32 status = mStatus;
    mStatus = (s32)mStateMachine.mTimer < 0x14 ? status | 0x8000000 : status & ~0x8000000;
    bool v = isAnimEnd();
    if (v) {
        mEnemyFlags |= 4;
        enablePush();
        mHitCallback = &mHitDelegate;
        enableAttack();
        mStatus &= ~0x8000000;
        mStateMachine.change(cState_Attack);
    }
}

EnemyStal::EnemyStal(ActorParam* param)
    : EnemyBase(param, &sEnemyStalParam)
{
    mStateMachine.mOwner = NULL;
    s32 v = data_0069A8D4;
    mWakeDelegate.mFunction[1] = data_0069A8D8;
    mWakeDelegate.mOwner = this;
    mWakeDelegate.mFunction[0] = v;
    createAnim(7);
    for (s32 i = 0; i < 7; i++) {
        addAnim(i, sEnemyStalAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Fake, "cState_Fake", &EnemyStal::enterFake, &EnemyStal::executeFake, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyStal::enterMove, &EnemyStal::executeMove, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyStal::enterAttack, &EnemyStal::executeAttack, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyStal::enterReaction, &EnemyStal::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyStal::enterDie, &EnemyStal::executeDie, NULL);
    mStateMachine.change(cState_Fake);
    mEnemyFlags |= 0x8000;
    setKnockBackTurn(-1, 0x7FFF);
    setDieTurn(-1, 0x7FFF, false);
    setDieKnockBack(6, -1, -1, 0.2f, 0.02f, 0x1E, false, 0x7FFF);
    mBreakMaterial = 2;
    mStunAnim = 4;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setLaunchAnim(3, -1);
    disablePush();
}

EnemyStal::~EnemyStal()
{

}
