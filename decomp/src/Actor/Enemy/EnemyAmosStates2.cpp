#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyAmos.hpp"
#include "Actor/Enemy/EnemyAmosParts.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SweepQuery.hpp"
#include "Field/Course.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "Types.hpp"

void EnemyAmos::enterDie()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mModelVelocityY = 0.0f;
    die(-1);
}

void EnemyAmos::executeStartUp()
{
    if (isAnimEnd()) mStateMachine.change(cState_Chase);
}

void EnemyAmos::exitFall(s32 next)
{
    if (next != 3) playLandEffect();
    mStaysAwake = false;
    mVelocity.y = 0.0f;
    mModelVelocityY = 0.0f;
    mScale = 1.0f;
}

void EnemyAmos::exitMelt(s32 next)
{
    mEnemyFlags &= ~0x4000;
}

void EnemyAmos::exitWait(s32 next)
{
    mEnemyFlags |= 4;
}

void EnemyAmos::enterFall()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    if (mStaysAwake) return;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyFireGimos) {
        setMaterialAnimFrame(1.0f);
        updateMaterialAnim(0);
    } else {
        playMaterialAnim(1, 0);
        mLavaAnimator->mTracks->mSpeed = 0.0f;
        s32 mesh = mModel->findMesh("Gimos2");
        mModel->setMeshVisible(true, mesh);
        xlink::EventELink* event = mFireEffect.mEvent;
        if (event && event->mId == mFireEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
    }
    mEnemyFlags &= ~4;
    mCollisionBody->mIsEnabled = true;
    setShapeAttribute(mBodyShape, 5, 0, 1);
    setShapeAttribute(mBody2Shape, 5, 0, 1);
    changeHitAttr(mWaitHitAttr);
    disablePush();
}

void EnemyAmos::enterMelt()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    mCollisionBody->mIsEnabled = false;
    mUpperCollisionBody->mIsEnabled = false;
    disableAttack();
    mEnemyFlags = mEnemyFlags & ~0xA0 | 0x4000;
    mHasDeathEffect = false;
    playSE(sead::SafeString("SE_IceGimos_MELT"), NULL);
}

void EnemyAmos::enterWait()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyFireGimos) {
        setMaterialAnimFrame(1.0f);
        updateMaterialAnim(0);
        mEnemyFlags &= ~0x300;
    } else {
        changeMaterialAnim(1, false);
        mLavaAnimator->mTracks->mSpeed = 0.0f;
        mEnemyFlags &= ~0x100;
        s32 mesh = mModel->findMesh("Gimos2");
        mModel->setMeshVisible(true, mesh);
        xlink::EventELink* event = mFireEffect.mEvent;
        if (event && event->mId == mFireEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
    }
    mEnemyFlags &= ~4;
    mCollisionBody->mIsEnabled = true;
    changeHitAttr(mWaitHitAttr);
    mExtraSphereMask &= ~1;
    s32 actorId2 = getActorId();
    s32 material = actorId2 == cActorId_EnemyIceGimos ? 9 : 5;
    setShapeAttribute(mBodyShape, material, 0, 1);
    setShapeAttribute(mBody2Shape, material, 0, 1);
    disablePush();
}

void EnemyAmos::executeReaction()
{
    s32 staysAwake;
    if ((u8)mReaction->mStateMachine.mState == cState_Wait) {
        if (mLife > 0) {
            if (mModelY <= mPosition.y && isOnGround()) {
                mStateMachine.change(cState_Store);
                return;
            }
            if ((u16)mArgs[1] != 2 && isPlayerOutOfRange(0.0f)) {
                staysAwake = 0;
            } else {
                staysAwake = 1;
            }
            mStaysAwake = staysAwake;
            mStateMachine.change(cState_Fall);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

bool EnemyAmos::onWeaponContact(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (!otherAttr || mRecoilTimer > 0) return false;
    HitKind hitKind = otherAttr->mHitKind;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (hitKind == cHitKind_Sword) {
        sPlayerMgr2->startSwordRecoil(&mPosition, false, 0.2f);
    } else if (hitKind == cHitKind_Hammer) {
        sPlayerMgr2->startHammerRecoil(&mPosition, 0.2f);
    } else if (hitKind == cHitKind_Net) {
        sPlayerMgr2->startNetRecoil(&mPosition, 0.2f);
    }
    mRecoilTimer = 0x1E;
    return true;
}

void EnemyAmos::exitChase(s32 next)
{
    mGravity = 0.1f;
    if (next != 4) mScale = 1.0f;
}

void EnemyAmos::enterChase()
{
    s32 lineQuery[11];
    sead::Vector3f difference;
    sead::Vector3f ahead;
    s32 below[3];
    sead::Vector3f toPlayer;
    f32 x;
    s32 y;
    s32 z;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mModelVelocityY = 0.14142135f;
    difference.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer = difference;
    s32 angleToPlayer = angleOf(toPlayer);
    Course course = sStageMgr->mLocation.mCourse;
    if ((u32)course <= 5 || (u32)(course - 0x16) <= 4) {
        makeVector(&ahead, angleToPlayer, 2.0f);
        ahead.y = 0.0f;
        ahead.setAdd(ahead, mPosition);
        field<s32>(lineQuery, 0x0) = 0;
        field<s32>(lineQuery, 0x8) = 0;
        field<s16>(lineQuery, 0x10) = -1;
        field<s32>(lineQuery, 0xC) = 0;
        field<s32>(lineQuery, 0x14) = 0xFF;
        field<s32>(lineQuery, 0x18) = 0;
        field<f32>(lineQuery, 0x24) = 0.0f;
        field<u8>(lineQuery, 0x28) = 0;
        field<u8>(lineQuery, 0x29) = 1;
        field<s32>(lineQuery, 0x4) = (s32)&mGroundDelegate;
        field<s32>(lineQuery, 0x20) = (s32)&ahead;
        y = bits(ahead.y);
        z = bits(ahead.z);
        field<s32>(below, 0x0) = bits(ahead.x);
        field<s32>(below, 0x4) = y;
        field<s32>(below, 0x8) = z;
        field<f32>(below, 0x4) = flt(y) - 10.0f;
        field<s32>(lineQuery, 0x1C) = (s32)below;
        sCollisionMgr->checkLine((SweepQuery*)lineQuery, 3);
        if (mIsSlopeAhead) goto L52;
    }
    makeVector(&mVelocity, angleToPlayer, 0.05f);
    mVelocity.y = 0.0f;
L52:;
    mGravity = 0.01f;
    f32 y2 = mPosition.y;
    mModelY = y2;
    mStartHeight = y2;
    changeHitAttr(mDefaultHitAttr);
    setExtraSphere(&sEnemyAmosSphereOffset, 0, 0.6f);
}

void EnemyAmos::enterFixed()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyFireGimos) {
        setMaterialAnimFrame(1.0f);
        updateMaterialAnim(0);
    } else {
        setCooled(true);
    }
    mEnemyFlags &= ~0x304;
    changeHitAttr(mWaitHitAttr);
    s32 actorId2 = getActorId();
    s32 material = actorId2 == cActorId_EnemyIceGimos ? 9 : 5;
    setShapeAttribute(mBodyShape, material, 0, 1);
    setShapeAttribute(mBody2Shape, material, 0, 1);
    disablePush();
}

void EnemyAmos::enterStore()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mModelVelocityY = 0.0f;
    playAnim(1, -1, 0);
    playLandEffect();
}
