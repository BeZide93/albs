#include "Minigame/MiniGameRSPeace.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Vector.hpp"
#include "Minigame/MiniGameRSObj.hpp"
#include "Minigame/MiniGameRSPot.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

void MiniGameRSPeace::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    playAnim(2, -1, 0);
}

EnemyReactionKind MiniGameRSPeace::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    Actor* actor = sActorMgr->mTable.findById(damage->mAttackerId);
    MiniGameRSObj* ball = sead::DynamicCast<MiniGameRSObj>(actor);
    if (ball) ball->mIsDead = true;
    mStatus |= 128;
    return reaction;
}

void MiniGameRSPeace::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 3 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void MiniGameRSPeace::executeDie()
{
    if ((s32)mStateMachine.mTimer >= 0x1E) {
        MiniGameRSPot::resetAll();
        mEnemyFlags |= 0x2000;
    }
}

void MiniGameRSPeace::executeMove()
{
    f32 x;
    applyGravity(&mVelocity.y, true, getGravity());
    f32 x3 = mPosition.x - mStartPosition.x;
    if ((u16)mArgs[1] == 0) {
        if (!(x3 <= 0.0f) || (s32)((u32)(mDirection + 0x20000000) >> 0x1E) != 3) {
            if (x3 < 3.0f) return;
            if ((s32)((u32)(mDirection + 0x20000000) >> 0x1E) != 1) return;
        }
    } else if (((u32)bits(x3) < (u32)(s32)(s32)0xC0400000 || (s32)((u32)(mDirection + 0x20000000) >> 0x1E) != 3) && (!(0.0f <= x3) || (s32)((u32)(mDirection + 0x20000000) >> 0x1E) != 1)) {
        return;
    }
    mStateMachine.change(cState_Wait);
}

void MiniGameRSPeace::executeWait()
{
    f32 x;
    applyGravity(&mVelocity.y, true, getGravity());
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    u32 time = mWaitTimer.mTime;
    if (time < mWaitTimer.mDuration) {
        mWaitTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Move);
    }
}

MiniGameRSPeace::MiniGameRSPeace(ActorParam* param)
    : EnemyBase(param, &sMiniGameRSPeaceParam)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    mDirection = 0;
    mMoveAngle = 0;
    mWaitTimer.mTime = 0;
    mWaitTimer.mDuration = 0;
    mWaitTimer.mRate = 1.0f;
    mSpeed = 0.0f;
    mModelScale.x = 1.5f;
    mModelScale.y = 1.5f;
    mModelScale.z = 1.5f;
    mAttackSize.x = 2.0f;
    mAttackSize.y = 2.0f;
    mAttackSize.z = 2.0f;
    mBodySize.x = 2.0f;
    mBodySize.y = 2.0f;
    mBodySize.z = 2.0f;
    s32 v = ((s32)(getRandom()->getU32(2) << 1) + 1) * 0x40000000;
    mDirection = v;
    mMoveAngle = v + 0x20000000 & (s32)0xC0000000;
    mAngle = 0;
    createAnim(3);
    for (s32 i = 0; i < 3; i++) {
        addAnim(i, sMiniGameRSPeaceAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MiniGameRSPeace::enterWait, &MiniGameRSPeace::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &MiniGameRSPeace::enterMove, &MiniGameRSPeace::executeMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &MiniGameRSPeace::enterReaction, &MiniGameRSPeace::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &MiniGameRSPeace::enterDie, &MiniGameRSPeace::executeDie, NULL);
    mStateMachine.change(cState_Move);
}

MiniGameRSPeace::~MiniGameRSPeace()
{

}
