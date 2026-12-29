#include "Actor/Enemy/EnemyEyegoreParts.hpp"

#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyEyegore.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/JointCallback.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Collision/SweepQuery.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays2.hpp"
#include "Types.hpp"

void EnemyEyegore::postCalc(s32 result)
{
    sead::Vector3f start;
    sead::Vector3f end;
    s32 offset[3];
    s32 query[11];
    if ((u16)mArgs[3] != 0) {
        start = mPrevPosition;
        end = mPosition;
        s32 x = bits(sead::Vector3f::zero.x);
        s32 y = bits(sead::Vector3f::zero.y);
        field<s32>(offset, 0x8) = bits(sead::Vector3f::zero.z);
        field<s32>(offset, 0x0) = x;
        field<s32>(offset, 0x4) = y;
        field<s32>(query, 0x4) = 0;
        field<s32>(query, 0x8) = 0;
        field<s32>(query, 0xC) = 0;
        field<s16>(query, 0x10) = -1;
        field<s32>(query, 0x18) = 0;
        field<f32>(query, 0x24) = 0.0f;
        field<u8>(query, 0x28) = 0;
        field<s32>(query, 0x20) = (s32)&start;
        field<s32>(query, 0x1C) = (s32)&end;
        field<u8>(query, 0x29) = 1;
        field<s32>(query, 0x14) = 0x1A;
        field<s32>(query, 0x0) = (s32)offset;
        if (sCollisionMgr->checkLine((SweepQuery*)query, 3)) mPosition = mPrevPosition;
    }
    EnemyBase::postCalc(result);
}

// Squashes and stretches the model a little for a few frames.
void EnemyEyegore::updateSquash()
{
    s32 squashTimer = mSquashTimer;
    if (squashTimer > 0) {
        mSquashTimer = squashTimer - 1;
        f32 stretch = 1.0f;
        if (squashTimer - 1 < 9 && squashTimer - 1 > 0) {
            s32 v = (s32)(((s64)0x55555556 * (squashTimer - 1)) >> 32);
            s32 v2 = v - (v >> 0x1F);
            s32 wobbleAngle = (squashTimer + (v2 - (v2 << 2)) - 1) * 0x55555488;
            f32* p = &sSinCosTable[((u32)wobbleAngle >> 0x18) * 4];
            stretch = 1.0f + (*p + p[1] * ((f32)(u32)(wobbleAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.03f;
        }
        mModelScale.x = stretch;
        mModelScale.y = 1.0f / stretch;
        mModelScale.z = stretch;
    }
}

// Nothing gets through while the statue is closed or once it has been knocked back three times; an arrow (hit kind 7) does three times the damage.
f32 EnemyEyegore::getDamageRate(HitInfo* hit)
{
    s32 shapeMaterial = getShapeMaterial(mHitBody == 0 ? mBodyShape : mBody2Shape);
    return shapeMaterial == 5 || mHitCounter.mDuration <= mHitCounter.mTime ? 0.0f : (hit->mKind == cHitKind_Arrow ? 3.0f : 1.0f);
}

void EnemyEyegore::enterEyeOpen()
{
    f32 x;
    changeAnim(3, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    if ((u16)mArgs[2] == 1) {
        mEventPlayer.setVariation(1);
        return;
    }
    mEventPlayer.setVariation(0);
}

void EnemyEyegore::enterEyeClose()
{
    f32 x;
    changeAnim(2, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyEyegore::enterReaction()
{

}

void EnemyEyegore::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) || reaction == cRT_ZeroKnockBack) return;
    playAnim(4, -1, 0);
}

EnemyReactionKind EnemyEyegore::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind chosenReaction = reaction;
    s32 shapeMaterial = getShapeMaterial(mHitBody == 0 ? mBodyShape : mBody2Shape);
    if (shapeMaterial != 5) {
        if (mLife > 0 && ((u8)chosenReaction == 0x1E || (u32)((u8)chosenReaction - 0xE) <= 3)) {
            u32 time = mHitCounter.mTime;
            if (time >= mHitCounter.mDuration) return cRT_None;
            mHitCounter.mTime = (s32)time + 1;
            chosenReaction = shiftKnockBack((EnemyReactionKind)(u8)chosenReaction, -1, 0);
        }
        mStatus |= 128;
        return chosenReaction;
    }
    if ((u8)damage->mKind != 5) {
        startInvalidEffect(mHit);
        playReflectSound(damage->mKind, 0);
        setInvincible(damage->mKind, (s8)damage->mElement);
    }
    return cRT_None;
}

void EnemyEyegore::calc()
{
    f32 x;
    f32 y;
    s32 cooldown = mGuardCooldown - 1;
    if (cooldown < 0) cooldown = 0;
    mGuardCooldown = cooldown;
    if (updateDamage()) {
        if (mGuardBody->mIsEnabled) checkHitInRoom(mGuardShape, (ContactDelegate*)&mOwnGuardDelegate, 0x1600, NULL, NULL);
        s8 state = mStateMachine.mState;
        if (state != 5 && state != 6 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        applyGravity(&mVelocity.y, true, getGravity());
        stopFall(&mVelocity.y);
        move();
        CollisionShape* guardShape = mGuardShape;
        f32 x30 = mPosition.x;
        f32 shapeHalfSize3 = getShapeHalfSize(0, 1);
        y = mPosition.y;
        f32 z = mPosition.z;
        guardShape->mPosition.x = x30;
        guardShape->mPosition.y = shapeHalfSize3 + y;
        guardShape->mPosition.z = z;
        mGuardShape->update();
        updateCollision();
        updateModel(NULL, 0);
        updateSquash();
        mSwings.update();
        mJointCallback.mAngle = mSwings.mSwings[2].mAngle;
    }
}

void EnemyEyegore::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyEyegore::onCollide(ContactInfo* contact)
{
    return EnemyBase::onCollide(contact);
}

void EnemyEyegore::executeTurn()
{
    if (chase(&mAngle, 0, sEnemyEyegoreTurnStep)) mStateMachine.change(cState_EyeClose);
}

void EnemyEyegore::executeWait()
{
    s32 isNear;
    u32 time = mWaitTimer.mTime;
    if (time < mWaitTimer.mDuration) {
        mWaitTimer.mTime = (s32)time + 1;
    } else {
        s32 isInHeight = isPlayerInHeight(0.0f);
        if (getPlayerDistanceSq() < 25.0f) {
            isNear = 1;
        } else {
            isNear = 0;
        }
        if ((isNear & isInHeight) != 0) mStateMachine.change(cState_EyeOpen);
    }
}

void EnemyEyegore::executeWalk()
{
    f32 b10;
    f32 bc;
    f32 x;
    s32 angleToPlayer = getAngleToPlayer();
    chase(&mAngle, angleToPlayer, sEnemyEyegoreWalkTurnStep);
    b10 = 0.0f;
    bc = 0.0f;
    sinCos(&bc, &b10, mAngle);
    mVelocity.x = bc * 0.05f;
    mVelocity.z = b10 * 0.05f;
    u32 time = mWalkTimer.mTime;
    if (time < mWalkTimer.mDuration) {
        mWalkTimer.mTime = (s32)time + 1;
    } else if (getPlayerDistanceSq() >= 1.0f) {
        mStateMachine.change(cState_Turn);
    }
}

static void setFrame(AnimTrack* track, f32 frame)
{
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }
}

EnemyEyegore::EnemyEyegore(ActorParam* param)
    : EnemyBase(param, &sEnemyEyegoreParam),
      mGuardHitAttr(getHitAttr(1)),
      mGuardShape(createShape(0)),
      mGuardBody(new CollisionBody()),
      mWalkTimer(0xFFFF),
      mWaitTimer(0xFFFF),
      mHitCounter(0xFFFF),
      mCollideDelegate(this, &EnemyEyegore::onCollide),
      mOwnGuardDelegate(this, &EnemyEyegore::onGuardContact),
      mTouchDelegate(this, &EnemyEyegore::onTouch),
      mSquashTimer(0),
      mGuardCooldown(0),
      mHasWalked(false)
{
    mJointCallback.mOwner = this;
    mJointCallback.mChestJoint = -1;
    mJointCallback.mAxis = 0;
    mJointCallback.mAngle = 0;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;

    createAnim(9);
    for (s32 i = 0; i < 9; i++) addAnim(i, sEnemyEyegoreAnimNames[i]);
    startAnim();
    playAnim(0, -1, 0);
    mEnemyFlags &= ~0x200;

    createMaterialAnim(1);
    addMaterialAnim(0, "Eyegore");
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    if (getActorId() == cActorId_EnemyRedEyegore) {
        setMaterialAnimFrame(2.0f);
    } else if (getActorId() == cActorId_EnemyBlueEyegore) {
        setMaterialAnimFrame(1.0f);
    } else {
        setMaterialAnimFrame(0.0f);
    }
    updateMaterialAnim(1);

    mEyeMaskAnimator = new Animator(1, sEmptyString, 1);
    mEyeMaskAnimator->loadResource(0, "Eyegore_EyeMsk", mProfile->mModelResources[0]);
    mEyeMaskAnimator->bind(0, mModel);
    mEyeMaskAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mEyeMaskAnimator->play(&request);
    mEyeMaskAnimator->mTracks->mSpeed = 0.0f;
    if (mArgs[2] == 1) {
        setFrame(mEyeMaskAnimator->mTracks, 1.0f);
    } else {
        setFrame(mEyeMaskAnimator->mTracks, 0.0f);
    }
    mEyeMaskAnimator->apply(mModel, 0);

    s32 chestJoint = mModel->findJoint("chest");
    if (chestJoint != 0xFFFF) {
        mJointCallback.mChestJoint = chestJoint;
        mModel->mSkeletonState->mTransforms[chestJoint].mFlags |= 0x10;
    }
    mModel->mJointCallback = (JointCallback*)&mJointCallback;
    mSwings.init(2, &sEnemyEyegoreSwingAmplitude, &sEnemyEyegoreSwingMaxStep, 0.9f, 0.7f, &sEnemyEyegoreSwingMinStep, &sEnemyEyegoreSwingStopAmplitude);
    mJointCallback.mAxis = 2;
    updateModel(NULL, 0);
    if (mArgs[2] == 1) {
        mEventPlayer.setVariation(1);
    } else {
        mEventPlayer.setVariation(0);
    }
    mHitCounter.start(3);

    mStateMachine.initialize(this, 7);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.registerState(0, "cState_Wait", &EnemyEyegore::enterWait, &EnemyEyegore::executeWait, NULL);
    mStateMachine.registerState(1, "cState_EyeOpen", &EnemyEyegore::enterEyeOpen, &EnemyEyegore::executeEyeOpen, NULL);
    mStateMachine.registerState(2, "cState_Walk", &EnemyEyegore::enterWalk, &EnemyEyegore::executeWalk, NULL);
    mStateMachine.registerState(3, "cState_Turn", &EnemyEyegore::enterTurn, &EnemyEyegore::executeTurn, NULL);
    mStateMachine.registerState(4, "cState_EyeClose", &EnemyEyegore::enterEyeClose, &EnemyEyegore::executeEyeClose, NULL);
    mStateMachine.registerState(5, "cState_Reaction", &EnemyEyegore::enterReaction, &EnemyEyegore::executeReaction, NULL);
    mStateMachine.registerState(6, "cState_Die", &EnemyEyegore::enterDie, &EnemyEyegore::executeDie, NULL);

    f32 halfHeight = getShapeHalfSize(0, 1);
    mGuardShape->mPosition.x = mPosition.x;
    mGuardShape->mPosition.y = halfHeight + mPosition.y;
    mGuardShape->mPosition.z = mPosition.z;
    mGuardShape->update();
    mGuardBody->mShape = mGuardShape;
    s32 id = mId;
    mGuardBody->setOwner(&id);
    mGuardBody->mRoom = mRoom;
    sCollisionMgr->addBody(mGuardBody, 3);
    mGuardBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;

    mEnemyFlags |= 0x8800;
    setKnockBackTurn(-1, 0x7FFF);
    setDieTurn(-1, 0x7FFF, false);
    setDieKnockBack(5, 6, -1, 0.23f, 0.03f, 22, false, 0x7FFF);
    setLaunchAnim(8, -1);
    mStunAnim = 7;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setFallAnim(8);
    setExtraSphere(&sEnemyEyegoreExtraOffset, 0, 0.6f);
    mBody2Size.x = mBody2Size.y = mBody2Size.z = 0.6f;
    mBody2Offset = sEnemyEyegoreExtraOffset;
    mStateMachine.change(0);
}

EnemyEyegore::~EnemyEyegore()
{

}
