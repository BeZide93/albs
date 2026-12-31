#include "Actor/Boss/EnemyMediumStates3.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemyMediumAnim.hpp"
#include "Actor/Boss/LineXZ.hpp"
#include "Actor/Boss/MediumStunPhase.hpp"
#include "Actor/Boss/ObjMediumFire.hpp"
#include "Actor/Enemy/EnemyMediumStick.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraParam.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyMedium::exitFlinch(s32 next)
{
    changeHitAttr(mNormalHitAttr);
    enableAttack();
    xlink::EventELink* event = mStunEffect.mEvent;
    if (event && event->mId == mStunEffect.mId) {
        s32 flags = event->mFlags;
        if ((flags & 4) == 0 && (flags & 64) == 0) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) return;
        }
        nw::eft::EmitterSet* emitterSet2 = event->mEffect.mEmitterSet;
        if (emitterSet2 && event->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
}

void EnemyMedium::exitToWall(s32 next)
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    enableContact();
}

void EnemyMedium::exitWallIn(s32 next)
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    enableContact();
    mFloatPhase = 0;
}

void EnemyMedium::enterFlinch()
{
    s32 effect[2];
    changeAnim(9, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (stick) stick->changeAnim(9, -1);
    changeHitAttr(mStunHitAttr);
    disableAttack();
    if (mIsStunned) {
        if (!mEventPlayer.mEffects) {
            mStunEffect.mEvent = NULL;
            mStunEffect.mId = 0;
            return;
        }
        xlink::EventELink* event = mStunEffect.mEvent;
        if (event && event->mId == mStunEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "ReactStun");
        mStunEffect = (*(xlink::HandleELink*)effect);
    }
}

void EnemyMedium::enterToWall()
{
    f32 x;
    s32 v3;
    EnemyMediumStick* stick;
    s32 v11;
    if ((u8)mStateMachine.mState == 0x1A) {
        mIsNeighborWall = false;
        mWallRing.castRayFromCenter((s32)(s32)0x80000000, &mTargetWall);
        v3 = 0xE;
        changeAnim(v3, -1, 0);
        stick = mStick;
        if (!stick) goto L39;
    } else {
        if (mLife > 0) {
            mTargetWall = mWallRing.findAwayFromPlayer(&mPosition, &mIsNeighborWall, 1.4f);
        } else {
            mIsNeighborWall = false;
            mWallRing.castRayFromCenter((s32)(s32)0x80000000, &mTargetWall);
        }
        if (mLife > 0) {
            playAnimAt(cEnemyMediumAnim_ToWallStart, -1, 0.0f);
            mStateTimer.mDuration = 0x19;
            mStateTimer.mRate = 0.04f;
            mStateTimer.mTime = 0;
            mRiseTimer.mDuration = 7;
            v11 = 0;
            mRiseTimer.mRate = 0.14285715f;
            goto L41;
        }
        v3 = 1;
        changeAnim(v3, -1, 0);
        stick = mStick;
        if (!stick) goto L39;
    }
    stick->changeAnim(v3, -1);
L39:;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 0.0f;
    mStateTimer.mTime = 0;
    mRiseTimer.mDuration = 0;
    v11 = 0;
    mRiseTimer.mRate = 0.0f;
L41:;
    mRiseTimer.mTime = v11;
    mIsInWall = false;
    disableContact();
    mWallEntryPosition.x = 0.0f;
    mWallEntryPosition.y = 0.0f;
    mWallEntryPosition.z = 0.0f;
    mAngryCameraAngleOffset = 0;
}

void EnemyMedium::enterWallIn()
{
    playAnimAt(cEnemyMediumAnim_EscapeEnd, -1, 0.0f);
    mStunPhase = cMediumStunPhase_None;
    mCanLeaveEntryWall = (u8)(u16)mArgs[1] == 0 && mLife > 0 ? 1 : 0;
    disableContact();
    mIsInWall = false;
    mWallMoveNum = 0;
    mEntryWall = mWallRing.findNearest(&mPosition, NULL);
    s16 args = mArgs[1];
    if ((u8)args != 0) {
        s32 v5 = (u8)args < 4 && (u8)args >= 2 ? (u8)args - 2 : -1;
        if ((v5 >> 0x1F) + 1 == 0 && mLife > 0) {
            for (s32 i = 0; (u32)i < 2; i++) {
                EnemyMedium* clone = getClone(i);
                if (clone && (u8)clone->mStateMachine.mState == 0x16) {
                    clone->mPosition = mPosition;
                    clone->mAngle = mAngle;
                    clone->mIntoWallAngle = mIntoWallAngle;
                    clone->mEnemyFlags |= 5;
                    StateMachine<EnemyMedium>::Exit* exit = clone->mStateMachine.mExit;
                    if (field<s32>(exit, 0xB0) == 0) {
                        s32 v6 = field<s32>(exit, 0xB4);
                        if ((v6 & 1) == 0 || v6 == 0) goto L63;
                    }
                    (clone->mStateMachine.mOwner->*exit[22])(6);
                L63:;
                    EventPlayer* events = clone->mStateMachine.mEvents;
                    s32 state = (u8)clone->mStateMachine.mState;
                    clone->mStateMachine.mState = 6;
                    clone->mStateMachine.mTimer = 0;
                    clone->mStateMachine.mPrevState = state;
                    if (events) {
                        const char* p = ((u32)field<s32>(clone, 0x8C4) > 6 ? (sead::SafeString*)(field<s32>(clone, 0x8C8) + 0xD8) : (sead::SafeString*)field<s32>(clone, 0x8C8))->cstr();
                        clone->mStateMachine.mEvents->start(p);
                    }
                    s8 state2 = clone->mStateMachine.mState;
                    StateMachine<EnemyMedium>::Enter* enter = clone->mStateMachine.mEnter;
                    if (field<s32>(enter, state2 * 8) == 0) {
                        s32 v11 = field<s32>(enter, state2 * 8 + 0x4);
                        if ((v11 & 1) == 0 || v11 == 0) goto L90;
                    }
                    (clone->mStateMachine.mOwner->*enter[state2])();
                }
            L90:;
            }
        }
    }
    makeVector(&mVelocity, mIntoWallAngle, 0.3f);
    mVelocity.y = 0.0f;
    mStateTimer.mDuration = 0xA;
    mStateTimer.mRate = 0.1f;
    mStateTimer.mTime = 0;
}

void EnemyMedium::enterFireMagic()
{
    changeAnim(1, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (stick) stick->changeAnim(1, -1);
    spawnFire();
}

void EnemyMedium::spawnFire()
{
    s32 b3048;
    s32 b2048;
    s32 b1050;
    s32 b1048;
    s32 b1044;
    s32 b1040;
    LineXZ work;
    s32 toWall;
    f32 z2;
    f32 y2;
    s32 v;
    f32 x;
    f32 x2;
    f32 x3;
    s32 isPlayerOnRight;
    s32 inwardAngle;
    sead::Vector3f* playerPosition;
    f32 z;
    f32 y;
    sead::Vector3f* vector3f;
    F3 q1;
    s32 reverseToWall = 0;
    if ((u8)(u16)mArgs[1] != 0) {
        bool isFireForward = true;
        EnemyMedium* main = getMain();
        s32 moveTargetWall = mMoveTargetWall;
        if (main) isFireForward = main->mIsFireForward;
        s32 stop = 0;
        s32 isBackward = isFireForward ^ 1;
        while (sMediumWallStops[stop] != moveTargetWall) {
            stop++;
            if (stop < 6) continue;
        L63:;
            toWall = reverseToWall;
        L64:;
            s32 work4 = isMainAngry();
            b1040 = mId;
            requestMediumWallFire(&b1040, moveTargetWall, toWall, isFireForward, work4);
            if (!isMainAngry()) goto L8B;
            s32 reverseStop = 0;
            while (sMediumWallStops[reverseStop] != moveTargetWall) {
                reverseStop++;
                if (reverseStop < 6) continue;
            L80:;
                s32 work5 = isMainAngry();
                b3048 = mId;
                requestMediumWallFire(&b3048, moveTargetWall, reverseToWall, isFireForward ^ 1, work5);
                goto L8B;
            }
            if (reverseStop < 0) goto L80;
            s32 v19 = reverseStop + (isFireForward << 1) + 2;
            s32 v20 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)v19)) >> 32) >> 2;
            reverseToWall = sMediumWallStops[v19 + v20 * -6];
            goto L80;
        }
        if (stop < 0) goto L63;
        s32 v12 = stop + (isBackward << 1) + 2;
        s32 v13 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)v12)) >> 32) >> 2;
        toWall = sMediumWallStops[v12 + v13 * -6];
        goto L64;
    }
    playerPosition = Actor::getPlayerPosition();
    y = mPosition.y;
    z = mPosition.z;
    vector3f = playerPosition;
    work.mStart.x = mPosition.x;
    work.mStart.y = y;
    work.mStart.z = z;
    y2 = mWallRing.mCenter.y;
    z2 = mWallRing.mCenter.z;
    work.mEnd.x = mWallRing.mCenter.x;
    work.mEnd.y = y2;
    work.mEnd.z = z2;
    q1 = LineXZ::calcNormal(&mPosition, &mWallRing.mCenter);
    x = q1.v[0];
    x2 = q1.v[1];
    x3 = q1.v[2];
    work.mNormal.x = x;
    work.mNormal.y = x2;
    work.mNormal.z = x3;
    work.mDistance = -(x3 * work.mStart.z + x * work.mStart.x);
    isPlayerOnRight = work.isOnRight(vector3f);
    inwardAngle = mWallRing.getAngle(mWallRing.findNearest(&mPosition, NULL)) + (s32)(s32)0x80000000;
    b1048 = inwardAngle;
    b1044 = mId;
    requestMediumFire(&mWallRing.mCenter, &b1044, &b1048, isPlayerOnRight ^ 1, true, reverseToWall);
    if (isMainAngry()) {
        b2048 = inwardAngle + (s32)(s32)0x80000000;
        b1050 = mId;
        requestMediumFire(&mWallRing.mCenter, &b1050, &b2048, isPlayerOnRight ^ 1, true, reverseToWall);
    }
L8B:;
    mFireTimer.mDuration = 0x14;
    mFireTimer.mRate = 0.05f;
    mFireTimer.mTime = 0;
}

void EnemyMedium::updateAngryCamera(CameraParam* param, sead::Vector3f* at)
{
    if (!param || !at) return;
    if (mAngryCameraStartAngle == 0) mAngryCameraStartAngle = param->mAngleX;
    *at = mAngryCameraAt;
    param->mAngleX = mAngryCameraAngleOffset + mAngryCameraStartAngle;
}

void EnemyMedium::exitWallOut(s32 next)
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    enableContact();
    s32 args = (u16)mArgs[1];
    mIsInWall = false;
    if ((u8)args != 0) mAttacksNext = true;
}

void EnemyMedium::enterWallOut()
{
    s32 work[21];
    f32 x;
    mIsInWall = true;
    mStunPhase = cMediumStunPhase_None;
    playAnimAt(cEnemyMediumAnim_EmergeStart, -1, 0.0f);
    setAnimSpeed(getAnimFrameMax() * 0.071428575f);
    disableContact();
    f32 wallHeight = 2.0f;
    copy<3>((void*)((s32)work + 0x34), &mWallTarget);
    field<f32>(work, 0x38) = ((u8)(u16)mArgs[1] == 0 ? wallHeight : 1.5f) + mStartPosition.y;
    s32 wall = mWallRing.findNearest((sead::Vector3f*)((s32)work + 0x34), NULL);
    sead::Vector3f* wallNormal = mWallRing.getNormal(wall);
    copy<3>((void*)((s32)work + 0x18), (void*)((s32)work + 0x34));
    s32 angle_ = mWallRing.getAngle(wall);
    ((sead::Vector3f*)((s32)work + 0x44))->setMul(*wallNormal, 1.4f);
    copy<3>(work, (void*)((s32)work + 0x44));
    ((sead::Vector3f*)((s32)work + 0x18))->setSub(*(sead::Vector3f*)((s32)work + 0x18), *(sead::Vector3f*)work);
    copy<3>((void*)((s32)work + 0x24), (void*)((s32)work + 0x34));
    ((sead::Vector3f*)((s32)work + 64))->setMul(*wallNormal, 1.4f);
    copy<3>(work, (void*)((s32)work + 64));
    ((sead::Vector3f*)((s32)work + 0x24))->setAdd(*(sead::Vector3f*)((s32)work + 0x24), *(sead::Vector3f*)work);
    f32 x25 = field<f32>(work, 0x18);
    f32 x26 = field<f32>(work, 0x2C);
    f32 x27 = field<f32>(work, 0x20);
    f32 x28 = field<f32>(work, 0x24);
    mPosition.x = x25;
    if ((u8)(u16)mArgs[1] != 0) wallHeight = 1.5f;
    mPosition.y = wallHeight + mStartPosition.y;
    mPosition.z = field<f32>(work, 0x20);
    makeVector(&mVelocity, angle_, __builtin_sqrtf((x25 - x28) * (x25 - x28) + (x27 - x26) * (x27 - x26)) * 0.071428575f);
    mVelocity.y = 0.0f;
    mAngle = angle_;
    mStateTimer.mDuration = 0xE;
    mStateTimer.mRate = 0.071428575f;
    mStateTimer.mTime = 0;
    mExitWall = wall;
    mWallMoveNum = 0;
    mScale = 1.1f;
    mVanishedClone = -1;
}

void EnemyMedium::enterChantToWall()
{
    mIsInWall = false;
    disableContact();
}

void EnemyMedium::disableContact()
{
    disableAttack();
    mEnemyFlags = (mEnemyFlags & ~0x30 | 0x4000) & ~128;
}

void EnemyMedium::exitAngryEnd(s32 next)
{
    enableContact();
    mAngryEvent.clearActorsActive(cActorId_EnemyMedium);
}

void EnemyMedium::exitReaction(s32 next)
{

}

void EnemyMedium::exitWallMove(s32 next)
{
    mIsInWall = false;
    enableContact();
    mWallSpeed = 0.0f;
    s32 v3 = (u8)(u16)mArgs[1];
    s32 v4 = (u32)v3 < 4 && (u32)v3 >= 2 ? v3 - 2 : -1;
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = (v4 >> 0x1F) + 1 == 0 ? enemyFlags | 7 : enemyFlags | 5;
    xlink::EventELink* event = mAfterImageEffect.mEvent;
    if (event && event->mId == mAfterImageEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
}

void EnemyMedium::exitWallWait(s32 next)
{
    enableContact();
    s32 v3 = (u8)(u16)mArgs[1];
    s32 v4 = (u32)v3 < 4 && (u32)v3 >= 2 ? v3 - 2 : -1;
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = (v4 >> 0x1F) + 1 == 0 ? enemyFlags | 7 : enemyFlags | 5;
    mCanLeaveEntryWall = false;
}

void EnemyMedium::enterAngryEnd()
{
    mAngryEvent.end();
    playAnimAt(cEnemyMediumAnim_AngryEnd, -1, 0.0f);
    disableContact();
}

void EnemyMedium::enterReaction()
{

}

void EnemyMedium::enterWallMove()
{
    s32 b70[23];
    f32 x;
    s32 z;
    changeAnim(6, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (stick) stick->changeAnim(6, -1);
    mIsInWall = true;
    disableContact();
    mEnemyFlags &= ~7;
    mEntryWall = -1;
    mWallMoveNum++;
    mIsPassChecked = false;
    sead::Vector3f* normal = mWallRing.getNormal(mWallRing.findNearest(&mPosition, NULL));
    s32 x14 = bits(normal->x);
    s32 y = bits(normal->y);
    field<s32>(b70, 0x48) = bits(normal->z);
    field<s32>(b70, 0x40) = x14;
    field<s32>(b70, 0x44) = y;
    if (!mEventPlayer.mEffects) {
        mAfterImageEffect.mEvent = NULL;
        mAfterImageEffect.mId = 0;
    } else {
        xlink::EventELink* event = mAfterImageEffect.mEvent;
        if (event && event->mId == mAfterImageEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b70, mEventPlayer.mEffects, "AfterImage");
        copy<2>(&mAfterImageEffect, b70);
        if (mAfterImageEffect.mEvent) {
            field<s32>(b70, 0x50) = angleOf(*(sead::Vector3f*)((s32)b70 + 64));
            field<s32>(b70, 0x54) = 0;
            field<s32>(b70, 0x4C) = 0;
            f32 effectHeight = ((u8)(u16)mArgs[1] == 0 ? 2.0f : 1.5f) + mStartPosition.y;
            z = bits(mWallPosition.z);
            field<s32>(b70, 0x4) = bits(mWallPosition.x);
            field<f32>(b70, 0x8) = effectHeight;
            field<s32>(b70, 0xC) = z;
            makeMatrixXYZ((sead::Matrix34f*)((s32)b70 + 16), (s32*)((s32)b70 + 0x4C), (sead::Vector3f*)((s32)b70 + 4));
            xlink::EventELink* event2 = mAfterImageEffect.mEvent;
            if (event2 && event2->mId == mAfterImageEffect.mId) event2->setMatrix((sead::Matrix34f*)((s32)b70 + 16));
        }
    }
}

void EnemyMedium::enterWallWaitForWallOut()
{
    enterWallWait();
}
