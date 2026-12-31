#include "Actor/Object/ObjSquirrel_BattleStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjSquirrel.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void ObjSquirrel::enterWalk()
{
    playAnim(3);
    mStep = 0;
}

void ObjSquirrel::executeRailMove()
{
    s32 nextStep;
    f32 x;
    s32 step = mStep;
    if (step == 0) {
        if (!isFlagOn(0)) return;
        setVelocity(mAngle, 0.06f);
        playAnim(3);
        mModel->setVisible(true);
        mShadow->setVisible(true);
        nextStep = 1;
    } else {
        if (step != 1) {
            if (step != 2) return;
            AnimTrack* tracks2 = mAnimator->mTracks;
            f32 endFrame2 = tracks2->mEndFrame;
            if (!AnimTrack::isFramePassed(endFrame2, tracks2->mFrame, tracks2->mPrevFrame, endFrame2)) return;
            u32 random = sPadMgr->mRandom.getU32(0x64);
            if (random < 0xA) {
                playAnim(2);
                return;
            }
            if (random >= 0x23) {
                playAnim(0);
                return;
            }
            playAnim(1);
            return;
        }
        f32 dx = mRailStart.x - mPosition.x;
        f32 dz = mRailStart.z - mPosition.z;
        if (!(mRailLength <= __builtin_sqrtf(dx * dx + dz * dz))) return;
        AnimTrack* tracks = mAnimator->mTracks;
        f32 endFrame = tracks->mEndFrame;
        if (!AnimTrack::isFramePassed(endFrame, tracks->mFrame, tracks->mPrevFrame, endFrame)) return;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        if (sPadMgr->mRandom.getU32(0x64) >= 0x32) {
            playAnim(1);
        } else {
            playAnim(0);
        }
        nextStep = 2;
    }
    mStep = nextStep;
}

void ObjSquirrel::executeOutScreen()
{
    f32 x;
    if (!isPlayerInRange(4.0f, 0.0f)) {
        u32 time = mOutScreenTimer.mTime;
        if (time < mOutScreenTimer.mDuration) {
            mOutScreenTimer.mTime = (s32)time + 1;
        } else {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 dx = mPosition.x - playerPosition->x;
            f32 dz = mPosition.z - playerPosition->z;
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 startDx = mStartPosition.x - playerPosition2->x;
            f32 startDz = mStartPosition.z - playerPosition2->z;
            if (__builtin_sqrtf(dx * dx + dz * dz) >= 4.0f && __builtin_sqrtf(startDx * startDx + startDz * startDz) >= 5.0f) mStateMachine.change(cState_Return);
        }
    } else {
        mStateMachine.change(cState_Escape);
    }
}

void ObjSquirrel::executeBattleWait()
{
    sead::Vector3f toHere;
    f32 x;
    s32 isNear = 0;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorBase** it = sActorMgr2->mTable.mActors;
    if (it != end) {
        do {
            ActorBase* actor = *it;
            actor = sead::DynamicCast<Actor>(actor);
            if (actor && actor != this) {
                s32 actorId = ((Actor*)actor)->getActorId();
                if (actorId != cActorId_PlayerObject) {
                    s32 actorId2 = ((Actor*)actor)->getActorId();
                    if (actorId2 != cActorId_EnemyShadowLink) goto L45;
                }
                toHere.setSub(mPosition, *(sead::Vector3f*)((u8*)actor + 0x3D0));
                f32 dx = toHere.x;
                f32 z = toHere.z;
                if (__builtin_sqrtf(dx * dx + z * z) <= 4.0f) isNear = 1;
            }
        L45:;
            it = &it[1];
        } while (it != end);
        if (isNear != 0) {
            mStateMachine.change(cState_BattleEscape);
            return;
        }
    }
    if (mStateMachine.mTimer >= mWaitTime) mStateMachine.change(cState_BattleWalk);
}

void ObjSquirrel::executeBattleWalk()
{
    sead::Vector3f toHere;
    f32 x;
    mAnimator->mTracks->mSpeed = 1.3f;
    setVelocity(mAngle, 0.08f);
    chaseRate(&mAngle, mTargetAngle, 1, 0x71C71C7, 0.5f);
    s32 isNear = 0;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorBase** it = sActorMgr2->mTable.mActors;
    if (it != end) {
        do {
            ActorBase* actor = *it;
            actor = sead::DynamicCast<Actor>(actor);
            if (actor && actor != this) {
                s32 actorId = ((Actor*)actor)->getActorId();
                if (actorId != cActorId_PlayerObject) {
                    s32 actorId2 = ((Actor*)actor)->getActorId();
                    if (actorId2 != cActorId_EnemyShadowLink) goto L54;
                }
                toHere.setSub(mPosition, *(sead::Vector3f*)((u8*)actor + 0x3D0));
                f32 dx = toHere.x;
                f32 z = toHere.z;
                if (__builtin_sqrtf(dx * dx + z * z) <= 6.0f) isNear = 1;
            }
        L54:;
            it = &it[1];
        } while (it != end);
        if (isNear != 0) goto L59;
    }
    if (mStateMachine.mTimer < mWaitTime) return;
L59:;
    mStateMachine.change(cState_BattleWait);
}

void ObjSquirrel::enterEscape()
{
    playAnim(3);
    s32 angle = mStartAngleY + (s32)(s32)0x80000000;
    mAngle = angle;
    setVelocity(angle, 0.16f);
}

void ObjSquirrel::enterReturn()
{
    f32 x;
    playAnim(3);
    s32 startAngleY = mStartAngleY;
    mAngle = startAngleY;
    setVelocity(startAngleY, 0.05f);
    mReturnStart.x = mPosition.x;
    mReturnStart.y = mPosition.y;
    f32 z = mPosition.z;
    mReturnStart.z = z;
    f32 dx = mReturnStart.x - mStartPosition.x;
    f32 dz = z - mStartPosition.z;
    mReturnDistance = __builtin_sqrtf(dx * dx + dz * dz) - 1.0f;
}

void ObjSquirrel::executeBattleEscape()
{
    sead::Vector3f direction;
    sead::Vector3f away;
    sead::Vector3f toHere;
    s32 targetAngle;
    f32 x;
    f32 y;
    f32 z;
    s32 isNear = 0;
    away.x = 0.0f;
    away.y = 0.0f;
    away.z = 0.0f;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorBase** it = sActorMgr2->mTable.mActors;
    while (it != end) {
        ActorBase* actor = *it;
        actor = sead::DynamicCast<Actor>(actor);
        if (actor && actor != this) {
            s32 actorId = ((Actor*)actor)->getActorId();
            if (actorId != cActorId_PlayerObject) {
                s32 actorId2 = ((Actor*)actor)->getActorId();
                if (actorId2 != cActorId_EnemyShadowLink) goto L51;
            }
            toHere.setSub(mPosition, *(sead::Vector3f*)((u8*)actor + 0x3D0));
            f32 x5 = toHere.x;
            y = toHere.y;
            z = toHere.z;
            direction.x = x5;
            direction.y = y;
            direction.z = z;
            if (__builtin_sqrtf(x5 * x5 + z * z) <= 6.0f) {
                direction.normalize();
                away.setAdd(away, direction);
                isNear = 1;
            }
        }
    L51:;
        it = &it[1];
    }
    setVelocity(mAngle, 0.08f);
    if (isNear == 0) {
        if (sPadMgr->mRandom.getU32(0x64) < 5) mStateMachine.change(cState_BattleWait);
    } else {
        f32 x22 = mPosition.x;
        f32 z2 = mPosition.z;
        if (__builtin_sqrtf(x22 * x22 + z2 * z2) <= 15.0f) {
            targetAngle = angleOf(away);
        } else {
            targetAngle = angleOf(away) + 0x40000000;
        }
        mTargetAngle = targetAngle;
        chaseRate(&mAngle, targetAngle, 1, 0x71C71C7, 0.5f);
    }
}

void ObjSquirrel::enterRailMove()
{
    playAnim(0);
    mStep = 0;
    mModel->setVisible(false);
    mShadow->setVisible(false);
}

void ObjSquirrel::enterOutScreen()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 kind = mKind;
    if (kind != 0) kind = 1;
    playAnim(kind);
    s32 frames = (s32)sPadMgr->mRandom.getU32(0x3C) + 0x78;
    mOutScreenTimer.mDuration = frames;
    if (frames == 0) {
        mOutScreenTimer.mRate = 0.0f;
    } else {
        mOutScreenTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mOutScreenTimer.mTime = 0;
}

void ObjSquirrel::enterSearch()
{
    playAnim(2);
}
