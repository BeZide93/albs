#include "Actor/Enemy/ShadowLinkStateDash.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassTree.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyShadowLink::turnTo(s32 angle)
{
    approach(&mAngle, angle, 0.15f);
    approach(&mMoveAngle, angle, 0.15f);
}

bool EnemyShadowLink::isWallAhead(f32 distance)
{
    s32 query[11];
    sead::Vector3f end;
    s32 start[3];
    sead::Vector3f offset;
    f32 x;
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    field<s32>(start, 0x0) = bits(mPosition.x);
    field<s32>(start, 0x4) = y;
    field<s32>(start, 0x8) = z;
    field<f32>(start, 0x4) = flt(y) + 1.0f;
    f32 y2 = mPosition.y;
    f32 z2 = mPosition.z;
    end.x = mPosition.x;
    end.y = y2;
    end.z = z2;
    end.y = y2 + 1.0f;
    makeVector(&offset, mAngle, distance);
    offset.y = 0.0f;
    end.setAdd(end, offset);
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x20) = (s32)start;
    field<s32>(query, 0x1C) = (s32)&end;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 0x78;
    bool isHit = sCollisionMgr->checkLine((SweepQuery*)query, 3);
    if (isHit) isHit = true;
    return isHit;
}

void ShadowLinkStateDash::enterCancel()
{
    mOwner->mLinkModel.playAnim(0x6A, 0xA, 1);
}

void ShadowLinkModel::playAnim(s32 anim, s32 blendFrame, s32 isChecked)
{
    s32 v = 0xD;
    if (anim != v) v = 0xE;
    if (anim != v) {
        if (anim == 0x13) {
            s32 animIndex3 = getAnimIndex(0x14);
            if (mUpperAnimator->mTracks->mAnim == animIndex3) return;
        }
        if (isChecked != 0) {
            AnimTrack* tracks = mUpperAnimator->mTracks;
            if (!tracks->mIsLoop) {
                if (!(tracks->mSpeed >= 0.0f)) {
                    if (tracks->mFrame <= 0.0f) goto L47;
                } else if (tracks->mFrame == tracks->mEndFrame) {
                    goto L47;
                }
            }
            if (isAnim(anim)) return;
        }
    L47:;
        s32 v5 = getAnimIndex(anim);
        s32 animIndex6 = getAnimIndex(0x87);
        if (mUpperAnimator->mTracks->mAnim != animIndex6 || v5 < 0 || v5 > 0xE) {
            AnimRequest animRequest3(v5, blendFrame, false);
            mUpperAnimator->play(&animRequest3);
        }
        AnimRequest animRequest2(v5, blendFrame, false);
        mLowerAnimator->play(&animRequest2);
        return;
    }
    s32 animIndex = getAnimIndex(anim);
    if (mLowerAnimator->mTracks->mAnim != animIndex) {
        AnimRequest animRequest(anim, blendFrame, false);
        mLowerAnimator->play(&animRequest);
    }
}

void ShadowLinkStateDash::init()
{
    ShadowLinkState::init();
}

bool ShadowLinkStateDash::changeState(s8 state, s32 isForced)
{
    bool v = canChangeState(state, isForced);
    if (v) {
        s8 state2 = mStateMachine.mState;
        if (state2 != -1) {
            StateMachine<ShadowLinkStateDash>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state2 * 8) == 0) {
                s32 v3 = field<s32>(exit, state2 * 8 + 0x4);
                if ((v3 & 1) == 0 || v3 == 0) goto L24;
            }
            (mStateMachine.mOwner->*exit[state2])(state);
        }
    L24:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 state3 = (u8)mStateMachine.mState;
        mStateMachine.mState = state;
        mStateMachine.mTimer = 0;
        mStateMachine.mPrevState = state3;
        if (events) {
            s8 state4 = mStateMachine.mState;
            const char* p = ((u32)field<s32>(this, 0x74) <= (u32)state4 ? (sead::SafeString*)field<s32>(this, 0x78) : (sead::SafeString*)(field<s32>(this, 0x78) + state4 * 0x24))->cstr();
            mStateMachine.mEvents->start(p);
        }
        s8 state5 = mStateMachine.mState;
        StateMachine<ShadowLinkStateDash>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, state5 * 8) == 0) {
            s32 v8 = field<s32>(enter, state5 * 8 + 0x4);
            if ((v8 & 1) == 0 || v8 == 0) goto L55;
        }
        (mStateMachine.mOwner->*enter[state5])();
    L55:;
        v = true;
    }
    return v;
}

void ShadowLinkStateDash::executeCancel()
{
    EnemyShadowLink* owner = mOwner;
    f32 x = owner->mVelocity.x;
    f32 z = owner->mVelocity.z;
    if (__builtin_sqrtf(x * x + 0.0f * 0.0f + z * z) >= 0.02f) {
        owner->mFrictionRate = 0.07f;
        sSoundMgr->playShadowLinkSE2("SE_SL_DASH_BRAKE", NULL);
        return;
    }
    ShadowLinkStateMgr* stateMgr = owner->mStateMgr;
    if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) stateMgr->mCurrentState->returnToWait(1, 1);
}

void ShadowLinkStateDash::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

// Grows while it is in the air, as if it came toward the camera.
void ShadowLinkStateDash::executeWallHit()
{
    sead::Vector3f noMove;
    mOwner->mNoHitTimer = 2;
    EnemyShadowLink* owner = mOwner;
    f32 scale = 0.39999998f * (owner->mPosition.y - mWallHitHeight - 0.0f) / 5.0f + 1.0f;
    if (scale < 1.0f) scale = 1.0f;
    owner->mModelScale.x = scale;
    owner->mModelScale.y = scale;
    owner->mModelScale.z = scale;
    noMove.x = 0.0f;
    noMove.y = 0.0f;
    noMove.z = 0.0f;
    mOwner->accelerate(&noMove);
    mOwner->mLinkModel.mTiltScale = 0.75f;
    if ((s32)mStateMachine.mTimer > 5) {
        EnemyShadowLink* owner2 = mOwner;
        if (owner2->mIsOnGround) {
            owner2->mLinkModel.mTiltScale = 1.0f;
            sead::Vector3f* vector3f = &mOwner->mModelScale;
            vector3f->x = 1.0f;
            vector3f->y = 1.0f;
            vector3f->z = 1.0f;
            ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
            if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) stateMgr->mCurrentState->returnToWait(1, 1);
        }
    }
}

void ShadowLinkStateDash::playMoveAnim()
{

}

void ShadowLinkStateDash::playWaitAnim()
{

}

void ShadowLinkStateDash::executeApproach()
{
    sead::Vector3f velocity;
    sead::Vector3f forward;
    sead::Vector3f vector;
    EnemyShadowLink* owner = mOwner;
    if (owner->mIsOnGround && owner->mClashTimer == 0) {
        makeVector(&forward, owner->mAngle, 0.125f);
        forward.y = 0.0f;
        vector.setMul(forward, 2.25f);
        velocity = vector;
        f32 x0 = mOwner->accelerate(&velocity);
    }
    StateMachineBase* stateMachine = getStateMachine();
    if ((stateMachine->mTimer < 0x1E || !mOwner->isPlayerBehindAim()) && mActionFrames > 0) {
        EnemyShadowLink* owner2 = mOwner;
        if (!owner2->mTouchesCode6 && owner2->mIsPushingWall) {
            changeState(0xA, 1);
            return;
        }
        if (!owner2->isWallAhead(3.0f)) {
            EnemyShadowLink* owner3 = mOwner;
            if (!owner3->mIsOnGround) {
                if (!owner3->tryFall(0, NULL, false, 0)) goto L65;
                changeState(3, 1);
            }
            sSoundMgr->playShadowLinkSE2("SE_PL_DASH", NULL);
            sSoundMgr->playShadowLinkSE2("SE_SL_DASH_FOOTSTEPS", NULL);
            return;
        }
    }
L65:;
    changeState(0xB, 1);
}

void ShadowLinkStateDash::exitWait()
{

}

// It dashes in one of eight directions, the one nearest to the player.
void ShadowLinkStateDash::enterWait()
{
    sead::Vector3f toPlayer;
    f32 x;
    s32 playerAngle;
    mOwner->mLinkModel.playAnim(0x67, 0xA, 1);
    EnemyShadowLink* owner = mOwner;
    owner->mLinkModel.mUpperAnimator->mTracks->mSpeed = 1.0f;
    owner->mLinkModel.mLowerAnimator->mTracks->mSpeed = 1.0f;
    toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mOwner->mPosition);
    f32 z = toPlayer.z;
    f32 x9 = toPlayer.x;
    if (z == 0.0f && x9 == 0.0f) {
        playerAngle = 0;
    } else if (!(z >= 0.0f)) {
        if (!(x9 >= 0.0f)) {
            if (!(z <= x9)) {
                playerAngle = (s32)(s32)0xC0000000 - atanTable(z / x9);
            } else {
                playerAngle = atanTable(x9 / z) + (s32)(s32)0x80000000;
            }
        } else if (!(-z >= x9)) {
            playerAngle = atanTable(-z / x9) + 0x40000000;
        } else {
            playerAngle = (s32)(s32)0x80000000 - atanTable(x9 / -z);
        }
    } else if (!(x9 >= 0.0f)) {
        if (!(z >= -x9)) {
            playerAngle = atanTable(z / -x9) + (s32)(s32)0xC0000000;
        } else {
            playerAngle = -atanTable(-x9 / z);
        }
    } else if (!(z >= x9)) {
        playerAngle = 0x40000000 - atanTable(z / x9);
    } else {
        playerAngle = atanTable(x9 / z);
    }
    mOwner->mTargetAngle = (u32)(degToAngle(22.5f) + playerAngle) >> 0x1D << 0x1D;
    mOwner->mStopsMove = true;
}

s32 ShadowLinkStateDash::preExecute()
{
    mOwner->mLinkModel.mCanLookAt = false;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    s32 v = (s16)((u16)mActionFrames - 1);
    mActionFrames = v;
    if (v <= 0) mActionFrames = 0;
    return 1;
}

void ShadowLinkStateDash::exitWallHit(s32 next)
{
    sead::Vector3f* vector3f = &mOwner->mModelScale;
    vector3f->x = 1.0f;
    vector3f->y = 1.0f;
    vector3f->z = 1.0f;
}

void ShadowLinkStateDash::enterWallHit()
{
    sead::Vector3f velocity;
    sead::Vector3f bounce;
    Actor* actor = sActorMgr->mTable.findById(mOwner->mWallActorId);
    MassTree* massTree = sead::DynamicCast<MassTree>(actor);
    if (massTree) massTree->requestDrop();
    mOwner->enableCodes5And6();
    EnemyShadowLink* owner = mOwner;
    mWallHitHeight = owner->mPosition.y;
    f32 x = owner->mVelocity.x;
    f32 z = owner->mVelocity.z;
    velocity.y = owner->mVelocity.y;
    velocity.x = x;
    velocity.z = z;
    makeVector(&bounce, mOwner->mAngle + (s32)(s32)0x80000000, 0.35f);
    bounce.y = 0.0f;
    velocity.setAdd(velocity, bounce);
    limitLength(&velocity, 0.11f);
    f32 x14 = velocity.y + 0.45f;
    f32 z2 = velocity.z;
    sead::Vector3f* vector3f = &mOwner->mVelocity;
    vector3f->x = velocity.x;
    vector3f->y = x14;
    vector3f->z = z2;
    mOwner->mLinkModel.playAnim(0x69, 0xA, 1);
    sSoundMgr->playShadowLinkSE("SE_PL_HIT_WALL", NULL);
}

void ShadowLinkStateDash::exitApproach()
{
    mOwner->enableCodes5And6();
    ShadowLinkWeapon* mainWeapon = mOwner->mWeapons.mMainWeapon;
    if (!mainWeapon) return;
    mainWeapon->onPutAway();
}

void ShadowLinkStateDash::enterApproach()
{
    mOwner->mWeapons.use(4);
    mOwner->mLinkModel.playAnim(0x68, 0xA, 1);
    EnemyShadowLink* owner = mOwner;
    owner->mLinkModel.mUpperAnimator->mTracks->mSpeed = 1.0f;
    owner->mLinkModel.mLowerAnimator->mTracks->mSpeed = 1.0f;
    mActionFrames = (s32)getRandom()->getU32(0xB) + 0x1E;
    mOwner->disableCodes5And6();
}

void ShadowLinkStateDash::start()
{
    mOwner->mStance = cShadowLinkStance_Normal;
    changeState(0, 1);
}

void ShadowLinkStateDash::end()
{
    mOwner->enableCodes5And6();
}

StateMachineBase* ShadowLinkStateDash::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

void ShadowLinkStateDash::executeWait()
{
    mOwner->mStopsMove = true;
    EnemyShadowLink* owner = mOwner;
    owner->turnTo(owner->mTargetAngle);
    if (!mOwner->isPlayerBehindAim()) {
        sSoundMgr->playShadowLinkSE2("SE_PL_DASH", NULL);
        sSoundMgr->playShadowLinkSE2("SE_SL_DASH_WAIT", NULL);
        StateMachineBase* stateMachine = getStateMachine();
        if (stateMachine->mTimer >= 0x1E) changeState(1, 1);
    } else {
        mOwner->mStateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1);
    }
}

ShadowLinkStateDash::ShadowLinkStateDash(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateDash")
{
    mWallHitHeight = 0.0f;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 12);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkStateDash::enterWait, &ShadowLinkStateDash::executeWait, (void (ShadowLinkStateDash::*)(s32))&ShadowLinkStateDash::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateDash::enterApproach, &ShadowLinkStateDash::executeApproach, (void (ShadowLinkStateDash::*)(s32))&ShadowLinkStateDash::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateDash::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateDash::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateDash::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(5, "cState_Attack", &ShadowLinkState::enterAttack, &ShadowLinkState::executeAttack, (void (ShadowLinkStateDash::*)(s32))&ShadowLinkState::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateDash::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateDash::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateDash::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateDash::*)(s32))&ShadowLinkState::exitEventResult);
    mStateMachine.registerState(cState_WallHit, "cState_WallHit", &ShadowLinkStateDash::enterWallHit, &ShadowLinkStateDash::executeWallHit, &ShadowLinkStateDash::exitWallHit);
    mStateMachine.registerState(cState_Cancel, "cState_Cancel", &ShadowLinkStateDash::enterCancel, &ShadowLinkStateDash::executeCancel, &ShadowLinkStateDash::exitCancel);
}

void MassTree::requestDrop()
{
    if (mIsAppleTree) mIsDropRequested = true;
}

void ShadowLinkStateDash::exitCancel(s32 next)
{
    mOwner->enableCodes5And6();
}

void EnemyBase::enableCodes5And6()
{
    mCodeMask |= 0x60;
}

bool ShadowLinkStateDash::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
