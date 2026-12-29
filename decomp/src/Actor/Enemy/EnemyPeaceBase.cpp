#include "Actor/Enemy/EnemyPeaceBase.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPeaceType.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s32 data_00698680;
extern s32 data_00698684;
extern s32 data_00698688;
extern s32 data_0069868C;

void EnemyPeaceBase::enterMove()
{
    s32 targetAngle = mTargetAngle;
    mAngle = 0;
    mMoveAngle = targetAngle + 0x20000000 & (s32)0xC0000000;
}

void EnemyPeaceBase::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Move) return;
    mStateMachine.change(mLife <= 0 ? 2 : 0);
}

void EnemyPeaceBase::enterReaction()
{

}

void EnemyPeaceBase::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    playAnim(3, -1, 0);
}

void EnemyPeaceBase::calc()
{
    f32 x;
    mModelScale.x = 1.1f;
    mModelScale.y = 1.1f;
    mModelScale.z = 1.1f;
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 1 && state != 2 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        stopFall(&mVelocity.y);
        move();
        updateCollision();
        mPitch = (s32)(s32)0xF49F4900;
        updateModel(NULL, 0);
        u16 turnWaitTimer = mTurnWaitTimer;
        if (turnWaitTimer != 0) mTurnWaitTimer = turnWaitTimer - 1;
    }
}

void EnemyPeaceBase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyPeaceBase::onCollide(ContactInfo* contact)
{
    s32 difference;
    s32 wallAngle;
    f32 y = contact->mNormal.y;
    bool isInView = mIsInView;
    if (!(y > 0.0f)) y = -y;
    f32 x = y;
    if (isInView && mTurnWaitTimer == 0 && x < 0.6f) {
        f32 normalZ = contact->mNormal.z;
        f32 normalX = contact->mNormal.x;
        if (normalZ == 0.0f && normalX == 0.0f) {
            wallAngle = 0;
        } else if (!(normalZ >= 0.0f)) {
            if (!(normalX >= 0.0f)) {
                if (!(normalZ <= normalX)) {
                    wallAngle = (s32)(s32)0xC0000000 - atanTable(normalZ / normalX);
                } else {
                    wallAngle = atanTable(normalX / normalZ) + (s32)(s32)0x80000000;
                }
            } else if (!(-normalZ >= normalX)) {
                wallAngle = atanTable(-normalZ / normalX) + 0x40000000;
            } else {
                wallAngle = (s32)(s32)0x80000000 - atanTable(normalX / -normalZ);
            }
        } else if (!(normalX >= 0.0f)) {
            if (!(normalZ >= -normalX)) {
                wallAngle = atanTable(normalZ / -normalX) + (s32)(s32)0xC0000000;
            } else {
                wallAngle = -atanTable(-normalX / normalZ);
            }
        } else if (!(normalZ >= normalX)) {
            wallAngle = 0x40000000 - atanTable(normalZ / normalX);
        } else {
            wallAngle = atanTable(normalX / normalZ);
        }
        difference = mMoveAngle - wallAngle + (s32)(s32)0x80000000;
        if (absAngle(&difference) < 0x60000000) {
            s32 newAngle = mTargetAngle + (s32)(s32)0x80000000;
            mTargetAngle = newAngle;
            mMoveAngle = newAngle + 0x20000000 & (s32)0xC0000000;
            mTurnWaitTimer = 0xA;
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyPeaceBase::executeMove()
{
    f32 x;
    applyGravity(&mVelocity.y, true, getGravity());
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    s32 roundedAngle = mTargetAngle + 0x20000000;
    if ((s32)((u32)roundedAngle >> 0x1E) == 0 || (s32)((u32)roundedAngle >> 0x1E) == 2) {
        mSpeed = 0.03f;
        if (getAnim() != 1) changeAnim(1, 0, 0);
    } else {
        mSpeed = 0.15f;
        if (getAnim() != 2) changeAnim(2, 0, 0);
    }
    bool isVisible = isSphereInView(sWorldRenderer, &mPosition, 2.0f);
    mIsInView = isVisible;
    if (!isVisible) {
        if (getAnim() != 0) changeAnim(0, 0, 0);
    } else {
        s32 moveAngle = mMoveAngle;
        f32* sinCos = &sSinCosTable[((u32)moveAngle >> 0x18) * 4];
        f32 speed = mSpeed;
        mVelocity.x = (*sinCos + sinCos[1] * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        mVelocity.z = (sinCos[2] + sinCos[3] * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        if (mTurnWaitTimer == 0) {
            s32 frame = sSceneMgr->mFrame;
            s32 third = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)frame)) >> 32) >> 1;
            if (frame + (third - (third << 2)) == 0 && isWithoutGround(&mPosition)) {
                s32 backAngle = mTargetAngle + (s32)(s32)0x80000000;
                mTargetAngle = backAngle;
                mMoveAngle = backAngle + 0x20000000 & (s32)0xC0000000;
                mTurnWaitTimer = 0xA;
            }
        }
    }
    u32 time = mTurnTimer.mTime;
    if (mTurnTimer.mDuration <= time) {
        if (mTurnWaitTimer == 0) {
            s32 newAngle = getRandom()->getU32(4) << 0x1E;
            mTargetAngle = newAngle;
            mMoveAngle = newAngle + 0x20000000 & (s32)0xC0000000;
            s32 frames = toUInt(50.0f + getRandom()->getF32() * 1.0f * 100.0f);
            mTurnTimer.mDuration = frames;
            if (frames == 0) {
                mTurnTimer.mRate = 0.0f;
            } else {
                mTurnTimer.mRate = 1.0f / (f32)(u32)frames;
            }
            mTurnTimer.mTime = 0;
        }
    } else {
        mTurnTimer.mTime = (s32)time + 1;
    }
    if (getAnim() == 2) playSE2(sead::SafeString("SE_Peace_RUN"), NULL);
}

EnemyPeaceBase::EnemyPeaceBase(ActorParam* param)
    : EnemyPeaceType(param, &sEnemyPeaceParam)
{
    mStateMachine.mOwner = NULL;
    s32 v = data_00698680;
    s32 v2 = data_00698684;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v;
    mCollideDelegate.mFunction[1] = v2;
    mTurnTimer.mDuration = 0xFFFF;
    mTurnTimer.mRate = 0.000015259022f;
    mTurnTimer.mTime = 0;
    mTurnWaitTimer = 0;
    mTargetAngle = 0;
    mMoveAngle = 0;
    mSpeed = 0.0f;
    mIsInView = false;
    mTargetAngle = getRandom()->getU32(4) << 0x1E;
    s32 frames = toUInt(50.0f + getRandom()->getF32() * 1.0f * 100.0f);
    mTurnTimer.mDuration = frames;
    if (frames == 0) {
        mTurnTimer.mRate = 0.0f;
    } else {
        mTurnTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTurnTimer.mTime = 0;
    createAnim(7);
    for (s32 i = 0; i < 7; i++) {
        addAnim(i, sEnemyPeaceAnimNames[i]);
    }
    startAnim();
    mPitch = (s32)(s32)0xF49F4900;
    updateModel(NULL, 0);
    s32 v12 = data_0069868C;
    s32 v13 = data_00698688;
    mCollideDelegate.mOwner = this;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    mCollideDelegate.mFunction[1] = v12;
    mCollideDelegate.mFunction[0] = v13;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyPeaceBase::enterMove, &EnemyPeaceBase::executeMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyPeaceBase::enterReaction, &EnemyPeaceBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyPeaceBase::enterDie, &EnemyPeaceBase::executeDie, NULL);
    mStateMachine.change(cState_Move);
    mStunAnim = 5;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setDieKnockBack(6, -1, 0, -1.0f, -1.0f, -1, false, (u32)-1 >> 0x11);
    mEnemyFlags |= 0x8800;
    setLaunchAnim(4, -1);
    setFallAnim(4);
}
