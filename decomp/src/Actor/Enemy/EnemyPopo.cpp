#include "Actor/Enemy/EnemyPopoParts.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPopo.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006988B0;
extern s32 data_006988B4;

void EnemyPopo::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
    if (result == 0) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent) updateMaterialAnim(1);
    }
}

void EnemyPopo::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) {
        playAnim(5, -1, 0);
        return;
    }
    if (getAnim() != 2) return;
    playAnim(4, 0, 0);
}

EnemyReactionKind EnemyPopo::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    mStatus |= 128;
    return reaction;
}

void EnemyPopo::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 5 && state != 6 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    s8 state2 = mStateMachine.mState;
    if (state2 != 0 && state2 != 1 && state2 != 2) {
        applyGravity(&mVelocity.y, true, getGravity());
        stopFall(&mVelocity.y);
    }
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyPopo::executeDie()
{
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = (u16)mArgs[2] == 1 ? enemyFlags | 0x2000 : enemyFlags | 0x1000;
}

bool EnemyPopo::onCollide(ContactInfo* contact)
{
    s32 wallAngle;
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.4f) {
        f32 z = contact->mNormal.z;
        f32 x = contact->mNormal.x;
        if (z == 0.0f && x == 0.0f) {
            wallAngle = 0;
        } else if (!(z >= 0.0f)) {
            if (!(x >= 0.0f)) {
                if (!(z <= x)) {
                    wallAngle = (s32)(s32)0xC0000000 - atanTable(z / x);
                } else {
                    wallAngle = atanTable(x / z) + (s32)(s32)0x80000000;
                }
            } else if (!(-z >= x)) {
                wallAngle = atanTable(-z / x) + 0x40000000;
            } else {
                wallAngle = (s32)(s32)0x80000000 - atanTable(x / -z);
            }
        } else if (!(x >= 0.0f)) {
            if (!(z >= -x)) {
                wallAngle = atanTable(z / -x) + (s32)(s32)0xC0000000;
            } else {
                wallAngle = -atanTable(-x / z);
            }
        } else if (!(z >= x)) {
            wallAngle = 0x40000000 - atanTable(z / x);
        } else {
            wallAngle = atanTable(x / z);
        }
        mWallAngle = wallAngle;
        mHitsWall = true;
    }
    return EnemyBase::onCollide(contact);
}

void EnemyPopo::executeHide()
{
    s32 isNear;
    if ((u16)mArgs[1] == 1) {
        s32 isInHeight = isPlayerInHeight(0.0f);
        if (getPlayerDistanceSq() < 20.25f) {
            isNear = 1;
        } else {
            isNear = 0;
        }
        if ((isNear & isInHeight) == 0) return;
    } else if (!isFlagOn(0)) {
        return;
    }
    mStateMachine.change(cState_Ready);
}

void EnemyPopo::executeWait()
{
    u32 time = mWaitTimer.mTime;
    if (time < mWaitTimer.mDuration) {
        mWaitTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Walk);
}

void EnemyPopo::executeWalk()
{
    f32 cosine;
    f32 sine;
    f32 x;
    if (!mHitsWall) {
        u32 time = mWalkTimer.mTime;
        if (time < mWalkTimer.mDuration) {
            mWalkTimer.mTime = (s32)time + 1;
            s32 angleToPlayer = getAngleToPlayer();
            mMoveAngle = angleToPlayer;
            cosine = 0.0f;
            sine = 0.0f;
            sinCos(&sine, &cosine, angleToPlayer);
            mVelocity.x = sine * 0.0125f;
            mVelocity.z = cosine * 0.0125f;
            return;
        }
    }
    mStateMachine.change(cState_Wait);
}

EnemyPopo::EnemyPopo(ActorParam* param)
    : EnemyBase(param, &sEnemyPopoParam)
{
    mStateMachine.mOwner = NULL;
    mMoveAngle = 0;
    mWallAngle = 0;
    mWalkTimer.mDuration = 0xFFFF;
    mWalkTimer.mRate = 0.000015259022f;
    mWalkTimer.mTime = 0;
    mWaitTimer.mDuration = 0xFFFF;
    mWaitTimer.mRate = 0.000015259022f;
    mWaitTimer.mTime = 0;
    s32 v = data_006988B0;
    s32 v2 = data_006988B4;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v;
    mCollideDelegate.mFunction[1] = v2;
    mHitsWall = false;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createAnim(8);
    for (s32 i = 0; i < 8; i++) {
        addAnim(i, sEnemyPopoAnimNames[i]);
    }
    startAnim();
    playAnim(0, -1, 0);
    mEnemyFlags &= ~0x200;
    createMaterialAnim(1);
    addMaterialAnim(0, "Popo");
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyRedPopo) {
        setMaterialAnimFrame(0.0f);
    } else {
        setMaterialAnimFrame(1.0f);
    }
    updateMaterialAnim(1);
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyPopo::enterHide, &EnemyPopo::executeHide, NULL);
    mStateMachine.registerState(cState_Ready, "cState_Ready", &EnemyPopo::enterReady, &EnemyPopo::executeReady, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyPopo::enterAppear, &EnemyPopo::executeAppear, &EnemyPopo::exitAppear);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyPopo::enterWait, &EnemyPopo::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyPopo::enterWalk, &EnemyPopo::executeWalk, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyPopo::enterReaction, &EnemyPopo::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyPopo::enterDie, &EnemyPopo::executeDie, NULL);
    mEnemyFlags |= 0x8800;
    setKnockBackTurn(-1, 0x7FFF);
    setDieTurn(-1, 0x7FFF, false);
    setDieKnockBack(6, 7, -1, 0.32f, 0.03f, 0xF, false, 0x7FFF);
    setExtraSphere(&sEnemyPopoSphereOffset, 0, 0.5f);
    setLaunchAnim(3, -1);
    mStunAnim = 4;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setFallAnim(3);
    if ((u16)param->mArgs[1] == 0) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Hide);
    }
}

EnemyPopo::~EnemyPopo()
{

}
