#include "Actor/Enemy/EnemyGiiboParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyGiibo.hpp"
#include "Actor/Enemy/EnemyJellyGiibo.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays1.hpp"
#include "Types.hpp"

extern u8 data_00696840[];
extern s32 data_00696848;
extern s32 data_0069684C;

// The nucleus always looks to the camera.
void EnemyGiibo::postCalc(s32 result)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f* vector3f = sCameraMgr->getPosition();
    vector2.setSub(*vector3f, *sCameraMgr->getAt());
    vector = vector2;
    approach(&mAngle, angleOf(vector), 0.4f);
    EnemyBase::postCalc(result);
}

void EnemyGiibo::enterMove()
{
    sead::Vector3f toJelly;
    sead::Vector3f vector;
    s32 angle;
    sead::Vector3f* jellyPosition = getJellyPosition();
    if (!jellyPosition) {
        angle = sPadMgr->mRandom.getU32();
    } else {
        vector.setSub(*jellyPosition, mPosition);
        toJelly = vector;
        angle = angleOf(toJelly);
    }
    mMoveAngle = angle;
    setVelocity(angle, 0.06f);
    mMoveFrames = (s32)sPadMgr->mRandom.getU32(0x3C) + 0x78;
}

void EnemyGiibo::enterWait()
{
    f32 x;
    changeAnim(isInJelly(false), -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mWaitFrames = (s32)sPadMgr->mRandom.getU32(0x1E) + 0x5A;
}

void EnemyGiibo::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    mStateMachine.change(mLife <= 0 ? 3 : 0);
}

f32 EnemyGiibo::getDamageRate(HitInfo* hit)
{
    f32 x5;
    HitKind kind = hit->mKind;
    if (!isFrozen()) {
        if (isInJelly(false)) {
            x5 = 0.0f;
            return x5;
        }
    } else if (kind == cHitKind_Hammer) {
        x5 = 100.0f;
        return x5;
    }
    x5 = 1.0f;
    return x5;
}

// The jelly was destroyed with the nucleus frozen in it.
void EnemyGiibo::dieWithJelly()
{
    mHasDeathEffect = false;
    setAnimFrame(0.0f);
    s8 state = mStateMachine.mState;
    if (state != 3) {
        if (state != -1) {
            StateMachine<EnemyGiibo>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state * 8) == 0) {
                s32 v3 = field<s32>(exit, state * 8 + 0x4);
                if ((v3 & 1) == 0 || v3 == 0) goto L1E;
            }
            (mStateMachine.mOwner->*exit[state])(3);
        }
    L1E:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 state2 = (u8)mStateMachine.mState;
        mStateMachine.mState = 3;
        mStateMachine.mTimer = 0;
        mStateMachine.mPrevState = state2;
        if (events) {
            const char* p = ((u32)field<s32>(this, 0x8C4) > 3 ? (sead::SafeString*)(field<s32>(this, 0x8C8) + 0x6C) : (sead::SafeString*)field<s32>(this, 0x8C8))->cstr();
            mStateMachine.mEvents->start(p);
        }
        s8 state3 = mStateMachine.mState;
        StateMachine<EnemyGiibo>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, state3 * 8) == 0) {
            s32 v8 = field<s32>(enter, state3 * 8 + 0x4);
            if ((v8 & 1) == 0 || v8 == 0) return;
        }
        (mStateMachine.mOwner->*enter[state3])();
    }
}

void EnemyGiibo::enterReaction()
{

}

bool EnemyGiibo::filterPush(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_EnemyJellyGiibo) return false;
    }
    return EnemyBase::filterPush(contact);
}

EnemyReactionKind EnemyGiibo::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (!isInJelly(false)) {
        setKnockBackAnim(5, 0, 0x7FFF);
        return reaction;
    }
    setKnockBackAnim(4, 0, 0x7FFF);
    return cRT_None;
}

void EnemyGiibo::calc()
{
    f32 x56;
    if (mJellyId == 0) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** actors = sActorMgr2->findNextActor(cActorId_EnemyJellyGiibo, sActorMgr2->mTable.mActors);
        while (sActorMgr->mTable.mEnd != actors) {
            ActorBase* jelly = *actors;
            jelly = sead::DynamicCast<EnemyJellyGiibo>(jelly);
            if (jelly && mId == field<s32>(jelly, 0x8E0)) mJellyId = jelly->mId;
            actors = sActorMgr->findNextActor(cActorId_EnemyJellyGiibo, &actors[1]);
        }
    }
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 3 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    s32 isInside = isInJelly(false);
    if (!mIsUnited) {
        if (isInside != 0 && !mWasInJelly) {
            mIsUnited = true;
            playAnim(3, -1, 0);
        }
    } else if (isJellyMoving() && mWasInJelly) {
        mIsUnited = false;
        playAnim(2, -1, 0);
    }
    if (!isAnimEnd()) {
        s32 anim = getAnim();
        if (isInside != 0) {
            if (anim != 0) goto LBA;
            mIsUnited = true;
            goto LA6;
        }
        if (anim != 1) goto LBA;
        mIsUnited = false;
    } else {
        s32 anim3 = getAnim();
        if (anim3 != 2) {
            if (anim3 == 3) goto LA6;
            goto LBA;
        }
    }
    changeAnim(0, -1, 0);
    goto LBA;
LA6:;
    changeAnim(1, -1, 0);
LBA:;
    if (isInJelly(false)) {
        x56 = 1.0f;
    } else {
        x56 = 1.3f;
    }
    mScale = x56;
    mWasInJelly = isInJelly(false);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyGiibo::executeDie()
{
    mEnemyFlags |= 0x1000;
    Actor* actor = sActorMgr->mTable.findById(mJellyId);
    if (actor) {
        EnemyJellyGiibo* enemyJellyGiibo = sead::DynamicCast<EnemyJellyGiibo>(actor);
        if (enemyJellyGiibo) enemyJellyGiibo->dieWithNucleus();
    }
}

// Bounces off the walls.
bool EnemyGiibo::onCollide(ContactInfo* contact)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if ((lsl(1, contact->mAttribute & 0x1F) & 0x78) != 0) {
        f32 x = mVelocity.x * contact->mNormal.x + mVelocity.y * contact->mNormal.y + mVelocity.z * contact->mNormal.z;
        vector.setMul(contact->mNormal, 2.0f);
        vector2 = vector;
        vector5.setMul(vector2, x);
        vector3 = vector5;
        vector4.setSub(mVelocity, vector3);
        mMoveAngle = angleOf(vector4);
        mVelocity = vector4;
    }
    return EnemyBase::onCollide(contact);
}

void EnemyGiibo::executeMove()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f* jellyPosition2_;
    f32 targetHeight;
    f32 height;
    sead::Vector3f* jellyPosition = getJellyPosition();
    f32 heightStep = 0.05f;
    if (!jellyPosition) {
        targetHeight = mStartPosition.y;
    } else {
        vector.setSub(*jellyPosition, mPosition);
        vector2 = vector;
        s32 v2 = angleOf(vector2);
        mMoveAngle = v2;
        setVelocity(v2, 0.06f);
        f32 x13 = mPosition.x - jellyPosition->x;
        f32 x14 = mPosition.z - jellyPosition->z;
        f32 x15 = __builtin_sqrtf(x13 * x13 + x14 * x14) * 16.666668f;
        if (x15 != 0.0f) {
            f32 heightDiff = mPosition.y - jellyPosition->y;
            if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
            heightStep = heightDiff / x15;
        }
        targetHeight = jellyPosition->y;
    }
    f32 y2 = mPosition.y;
    f32 x17 = targetHeight;
    if (!(y2 < x17)) {
        if (!(y2 > x17)) goto L46;
        height = y2 - heightStep;
        if (!(height <= targetHeight) && !(height > y2)) goto L45;
    } else {
        height = y2 + heightStep;
        if (!(targetHeight <= height) && !(y2 > height)) goto L45;
    }
    mPosition.y = targetHeight;
    goto L46;
L45:;
    mPosition.y = height;
L46:;
    Actor* actor = sActorMgr->mTable.findById(mJellyId);
    if (actor) {
        EnemyJellyGiibo* enemyJellyGiibo = sead::DynamicCast<EnemyJellyGiibo>(actor);
        if (enemyJellyGiibo && enemyJellyGiibo->isFrozen()) goto L82;
    }
    jellyPosition2_ = getJellyPosition();
    if (jellyPosition2_) {
        f32 x19 = mPosition.x - jellyPosition2_->x;
        f32 x20 = mPosition.z - jellyPosition2_->z;
        if (x19 * x19 + x20 * x20 <= 0.010000001f) goto L82;
    }
    if (jellyPosition || (s32)mStateMachine.mTimer <= mMoveFrames) return;
L82:;
    mStateMachine.change(cState_Wait);
}

void EnemyGiibo::executeWait()
{
    sead::Vector3f nucleusPosition;
    s32 flags;
    Actor* actor2;
    sead::Vector3f* nucleusPosition2_ = getJellyPosition();
    Actor* actor = sActorMgr->mTable.findById(mJellyId);
    s32 isJellyFrozen = 0;
    if (actor) {
        EnemyJellyGiibo* enemyJellyGiibo = sead::DynamicCast<EnemyJellyGiibo>(actor);
        if (enemyJellyGiibo && enemyJellyGiibo->isFrozen()) {
            isJellyFrozen = 1;
            goto L4C;
        }
    }
    actor2 = sActorMgr->mTable.findById(mJellyId);
    if (actor2) {
        EnemyJellyGiibo* enemyJellyGiibo2 = sead::DynamicCast<EnemyJellyGiibo>(actor2);
        if (enemyJellyGiibo2 && enemyJellyGiibo2->mWasHurt) goto L61;
    }
L4C:;
    if (!nucleusPosition2_) {
        if ((s32)mStateMachine.mTimer > mWaitFrames) goto L61;
    } else if (isJellyFrozen == 0 && !isJellyMoving() && !isInJelly(false)) {
        goto L61;
    }
    if (!isJellyMoving() && isInJelly(false)) {
        Actor* actor3 = sActorMgr->mTable.findById(mJellyId);
        if (actor3) {
            EnemyJellyGiibo* enemyJellyGiibo3 = sead::DynamicCast<EnemyJellyGiibo>(actor3);
            if (enemyJellyGiibo3) {
                enemyJellyGiibo3->getNucleusPosition(&nucleusPosition);
                mModelOffset.y = 0.0f;
                mPosition = nucleusPosition;
                flags = mEnemyFlags & ~128;
                goto L99;
            }
        }
    }
    if (mModelOffset.y != 0.0f) return;
    mModelOffset.y = 1.5f;
    mPosition.y -= 1.5f;
    flags = mEnemyFlags | 128;
L99:;
    mEnemyFlags = flags;
    return;
L61:;
    mStateMachine.change(cState_Move);
}

EnemyGiibo::EnemyGiibo(ActorParam* param)
    : EnemyBase(param, &sEnemyGiiboParam)
{
    s32 b34;
    mStateMachine.mOwner = NULL;
    mJellyId = 0;
    mMoveAngle = 0;
    mWaitFrames = 0;
    mMoveFrames = 0;
    mIsUnited = true;
    mWasInJelly = true;
    copy<2>((void*)mOwnPushFilterDelegate.mFunction, (void*)data_00696840);
    mOwnPushFilterDelegate.mOwner = this;
    s32 v2 = data_00696848;
    s32 v = data_0069684C;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v2;
    mOwnCollisionDelegate.mFunction[1] = v;
    mPushFilter = (EnemyBaseDelegate*)&mOwnPushFilterDelegate;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    createAnim(9);
    for (s32 i = 0; i < 9; i++) {
        addAnim(i, sEnemyGiiboAnimNames[i]);
    }
    startAnim();
    mModelOffset.y = 1.5f;
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyGiibo::enterWait, &EnemyGiibo::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyGiibo::enterMove, &EnemyGiibo::executeMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyGiibo::enterReaction, &EnemyGiibo::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyGiibo::enterDie, &EnemyGiibo::executeDie, NULL);
    mStateMachine.change(cState_Wait);
    mEnemyFlags |= 0x8000;
    setLaunchAnim(6, -1);
    mStunAnim = 7;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setKnockBackAnim(5, 0, (u32)-1 >> 0x11);
    setDieKnockBack(8, -1, 0, -1.0f, -1.0f, -1, false, (u32)-1 >> 0x11);
    setMoveKind(1);
    b34 = mId;
    EnemyJellyGiibo::spawn(&mPosition, &b34);
}

EnemyGiibo::~EnemyGiibo()
{

}

void EnemyJellyGiibo::spawn(sead::Vector3f* position, s32* nucleusId)
{
    s32 actorParam[177];
    f32 x;
    ((ActorParam*)actorParam)->mAngleY = 0;
    ((ActorParam*)actorParam)->mAngleZ = 0;
    ((ActorParam*)actorParam)->mAngleX = 0;
    ((ActorParam*)actorParam)->mPlacementType = 0;
    ((ActorParam*)actorParam)->mParentId = 0;
    field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
    ((ActorParam*)actorParam)->reset();
    ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_EnemyJellyGiibo);
    ((ActorParam*)actorParam)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)actorParam)->mPosition.x = position->x;
    ((ActorParam*)actorParam)->mPosition.y = position->y;
    ((ActorParam*)actorParam)->mPosition.z = position->z;
    ((ActorParam*)actorParam)->mParentId = *nucleusId;
    sActorMgr->requestSpawn(((ActorParam*)actorParam));
}

// Whether the nucleus is where its jelly is.
bool EnemyGiibo::isInJelly(bool checksHeight)
{
    sead::Vector3f* jellyPosition = getJellyPosition();
    if (jellyPosition) {
        f32 x = mPosition.x - jellyPosition->x;
        f32 x2 = mPosition.z - jellyPosition->z;
        s32 isInside = x * x + x2 * x2 <= 0.16000001f ? 1 : 0;
        if (checksHeight) {
            if (isInside != 0) {
                f32 x3 = mPosition.y - jellyPosition->y;
                if (!(x3 > 0.0f)) x3 = -x3;
                if (x3 < 0.4f) {
                    isInside = 1;
                    goto L24;
                }
            }
            isInside = 0;
        }
    L24:;
        jellyPosition = (sead::Vector3f*)isInside;
    }
    return (s32)jellyPosition;
}

bool EnemyGiibo::isJellyMoving()
{
    s32 state;
    Actor* actor = sActorMgr->mTable.findById(mJellyId);
    if (actor) {
        EnemyJellyGiibo* enemyJellyGiibo = sead::DynamicCast<EnemyJellyGiibo>(actor);
        if (enemyJellyGiibo) {
            state = (u8)enemyJellyGiibo->mStateMachine.mState;
            if (state == 1) return state;
        }
    }
    state = 0;
    return state;
}

sead::Vector3f* EnemyGiibo::getJellyPosition()
{
    sead::Vector3f* vector3f;
    Actor* actor = sActorMgr->mTable.findById(mJellyId);
    if (actor) {
        EnemyJellyGiibo* enemyJellyGiibo = sead::DynamicCast<EnemyJellyGiibo>(actor);
        if (enemyJellyGiibo) {
            vector3f = &enemyJellyGiibo->mPosition;
            return vector3f;
        }
    }
    vector3f = NULL;
    return vector3f;
}
