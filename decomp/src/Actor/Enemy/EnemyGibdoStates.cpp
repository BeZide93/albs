#include "Actor/Enemy/EnemyGibdoStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyGibdo.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/GibdoMode.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

bool EnemyGibdo::isWayBlocked()
{
    s32 b58[11];
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    vector2 = mPosition;
    vector3 = mPosition;
    vector.setMul(mBlockedForward, 1.5f);
    vector3.setAdd(vector3, vector);
    field<s32>(b58, 0x0) = 0;
    field<s32>(b58, 0x4) = 0;
    field<s32>(b58, 0x8) = 0;
    field<s32>(b58, 0xC) = 0;
    field<s16>(b58, 0x10) = -1;
    field<s32>(b58, 0x18) = 0;
    field<f32>(b58, 0x24) = 0.0f;
    field<u8>(b58, 0x28) = 0;
    field<s32>(b58, 0x20) = (s32)&vector2;
    field<s32>(b58, 0x1C) = (s32)&vector3;
    field<u8>(b58, 0x29) = 1;
    field<s32>(b58, 0x14) = 0x78;
    return sCollisionMgr->checkLine((SweepQuery*)b58, 0x33);
}

bool EnemyGibdo::onHit(ContactInfo* contact)
{
    if (!mIgnoresHits && !mWillTransform) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr) {
            if (otherAttr->mDamage != 0) {
                mIgnoresHits = true;
                mIgnoreHitTimer.mDuration = 0x14;
                mIgnoreHitTimer.mRate = 0.05f;
                mIgnoreHitTimer.mTime = 0;
                if (!contact->mOtherAttr) goto L20;
            }
            if (contact->mOtherAttr->mHitKind != (HitKind)31) return EnemyBase::onHit(contact);
        }
    L20:;
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_MassFire) {
                s32 actorId2 = actor->getActorId();
                if (actorId2 != cActorId_MojGuruGuruBar) return false;
            }
        }
        return EnemyBase::onHit(contact);
    }
    return false;
}

void EnemyGibdo::executeSearch()
{
    sead::Vector3f vector;
    f32 x;
    GibdoMode mode = mMode;
    if (mode == cGibdoMode_Chase) {
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        vector.x = playerPosition->x;
        vector.y = playerPosition->y;
        vector.z = playerPosition->z;
    } else if (mode == cGibdoMode_GoHome || mode == cGibdoMode_Wander) {
        x = mStartPosition.x;
        vector.y = mStartPosition.y;
        f32 x2 = mStartPosition.z;
        f32 x3 = x - 4.0f;
        vector.x = getRandom()->getF32() * (x + 4.0f - x3) + x3;
        f32 x4 = x2 - 4.0f;
        vector.z = getRandom()->getF32() * (x2 + 4.0f - x4) + x4;
    }
    mToTarget.setSub(vector, mPosition);
    mTargetAngle = (u32)(angleOf(mToTarget) + 0x20000000) >> 0x1E << 0x1E;
    mStateMachine.change(cState_Turn);
}

void EnemyGibdo::enterDie()
{
    die(-1);
}

void EnemyGibdo::exitHide(s32 next)
{
    mEnemyFlags |= 0xB7;
}

void EnemyGibdo::enterHide()
{
    mEnemyFlags &= ~0x87;
}

void EnemyGibdo::enterTurn()
{
    f32 x;
    f32 z;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mAngleSpeed = 0;
    changeAnim(0, -1, 0);
    f32 x5 = mToTarget.x;
    z = mToTarget.z;
    f32 x6 = (x5 * x5 + z * z) * 0.006f;
    if (x6 > 0.04f) x6 = 0.04f;
    mTurnSpeed = x6;
}

void EnemyGibdo::enterWalk()
{
    updateDirections();
    mVelocity = mForward;
    mVelocity.setMul(mVelocity, 0.04f);
    mWalkFrames = (f32)(s32)((s32)getRandom()->getU32(0x28) + 0x19);
}

void EnemyGibdo::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Hide) {
        if (mLife > 0) {
            if (!mWillTransform) {
                mStateMachine.change(cState_Search);
                return;
            }
            mStateMachine.change(cState_Transform);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyGibdo::executeTransform()
{
    s32 actorParam[178];
    s32 effect[2];
    if ((s32)mStateMachine.mTimer > 0x3C) {
        xlink::EventELink* transformEffect = mTransformEffect;
        if (transformEffect && transformEffect->mId == mTransformEffectId) {
            nw::eft::EmitterSet* emitterSet = transformEffect->mEffect.mEmitterSet;
            if (emitterSet && transformEffect->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            transformEffect->mFlags = transformEffect->mFlags & ~4 | 8;
        }
        if (!mEventPlayer.mEffects) {
            mTransformEffect = NULL;
            mTransformEffectId = 0;
        } else {
            xlink::EventELink* transformEffect2 = mTransformEffect;
            if (transformEffect2 && transformEffect2->mId == mTransformEffectId) transformEffect2->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "TrancformEd");
            copy<2>(&mTransformEffect, ((xlink::HandleELink*)effect));
        }
        ((ActorParam*)actorParam)->mAngleY = 0;
        ((ActorParam*)actorParam)->mAngleZ = 0;
        ((ActorParam*)actorParam)->mAngleX = 0;
        ((ActorParam*)actorParam)->mPlacementType = 0;
        ((ActorParam*)actorParam)->mParentId = 0;
        field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
        ((ActorParam*)actorParam)->reset();
        ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_EnemyStalfos);
        ((ActorParam*)actorParam)->mRoom = (u16)mRoom;
        ((ActorParam*)actorParam)->mPlacementId = (u16)mPlacementId;
        ((ActorParam*)actorParam)->mParentId = mId;
        ((ActorParam*)actorParam)->mPosition = mPosition;
        ((ActorParam*)actorParam)->mAngleY = mAngle;
        sActorMgr->requestSpawn(((ActorParam*)actorParam));
        mStateMachine.change(cState_WatchStalfos);
    }
}

void EnemyGibdo::executeTurnAtWall()
{
    bool v = chase(&mAngle, mTargetAngle, sEnemyGibdoTurnStep);
    if (v) mStateMachine.change(mMode == cGibdoMode_Chase ? 4 : 5);
}

void EnemyGibdo::enterReaction()
{

}

void EnemyGibdo::executeSearchBranch()
{
    if ((s32)mStateMachine.mTimer > 0x12C) mStateMachine.change(cState_Search);
    if (mBranchCheckFrames > 6) {
        mBranchCheckFrames = 0;
        if (!isWayBlocked()) {
            mTargetAngle = mBlockedDirection << 0x1E;
            mStateMachine.change(cState_Turn);
            return;
        }
    }
    mBranchCheckFrames++;
}

void EnemyGibdo::executeWatchStalfos()
{
    if ((s32)mStateMachine.mTimer == 1) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** p = sActorMgr2->findNextActor(cActorId_EnemyStalfos, sActorMgr2->mTable.mActors);
        while (sActorMgr->mTable.mEnd != p) {
            ActorBase* p2 = *p;
            ActorBase** p3 = &p[1];
            if (p2->mParentId == mId) mStalfosId = p2->mId;
            p = sActorMgr->findNextActor(cActorId_EnemyStalfos, p3);
        }
    }
    if ((s32)mStateMachine.mTimer > 1 && !sActorMgr->mTable.findById(mStalfosId)) mIsDead = true;
}

void EnemyGibdo::enterTransform()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mWillTransform = false;
    mEnemyFlags &= ~0xA4;
}

void EnemyGibdo::enterTurnAtWall()
{
    f32 x;
    s32 v3;
    if (mMode == cGibdoMode_Chase) {
        mToTarget.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
        s32 v = angleOf(mToTarget);
        if (!mIsBlockedAgain) {
            v3 = (u32)(v + 0x20000000) >> 0x1E;
        } else {
            v3 = (u32)(v - 1) >= 0x1FFFFFFF && (u32)(v + (s32)(s32)0xBFFFFFFF) >= 0x1FFFFFFF && (u32)(v + 0x7FFFFFFF) >= 0x1FFFFFFF && (u32)(v + 0x3FFFFFFF) >= 0x1FFFFFFF ? (s32)((u32)v >> 0x1E) : (s32)((u32)(v + 0x40000000) >> 0x1E);
            mIsBlockedAgain = false;
        }
        mTargetAngle = v3 << 0x1E;
    } else {
        s32 v4 = (s32)((u32)(mTargetAngle + 0x20000000) >> 0x1E << 0x1E) + 0x40000000;
        mTargetAngle = (s32)(getRandom()->getU32((s32)(s32)0x80000000) + v4) + 0x20000000 >> 0x1E << 0x1E;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mAngleSpeed = 0;
    changeAnim(0, -1, 0);
}

void EnemyGibdo::enterSearchBranch()
{
    updateDirections();
    mVelocity = mForward;
    mVelocity.setMul(mVelocity, 0.04f);
}

void EnemyGibdo::enterWatchStalfos()
{
    mEnemyFlags &= ~3;
}
