#include "Actor/Object/MojTrapFloat.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SweepQuery.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

void MojTrapFloat::postCalc(s32 result)
{
    mShadow->setVisible(mModel->mDrawAlpha > 0.0f ? 1 : 0);
    Actor::postCalc(result);
}

void MojTrapFloat::executeRecover()
{
    f32 progress;
    u32 duration = mRecoverTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mRecoverTimer.mTime;
        if ((s32)time != 0) {
            progress = duration <= time ? 1.0f : (f32)(u32)time * mRecoverTimer.mRate;
            goto L13;
        }
    }
    progress = 0.0f;
L13:;
    if (progress >= 0.15f) {
        if (progress <= 0.7f) {
            mShakeRate = 1.0f;
        } else {
            s32 stepsDown = toInt((1.0f - progress) * (f32)(u32)duration);
            if (stepsDown <= 1) stepsDown = 1;
            f32 shakeRate = mShakeRate;
            mShakeRate = shakeRate + (0.0f - shakeRate) * (1.0f / (f32)stepsDown);
        }
    } else {
        s32 stepsUp = toInt((0.15f - progress) * (f32)(u32)duration);
        if (stepsUp <= 1) stepsUp = 1;
        f32 shakeRate2 = mShakeRate;
        mShakeRate = shakeRate2 + (1.0f - shakeRate2) * (1.0f / (f32)stepsUp);
    }
    s32 shakePhase = mShakePhase;
    f32* p = &sSinCosTable[((u32)shakePhase >> 0x18) * 4];
    f32 offset = (*p + p[1] * ((f32)(u32)(shakePhase & 0xFFFFFF) * 5.9604645e-8f)) * 0.048f * mShakeRate;
    mShakeOffset.z = offset;
    mShakeOffset.x = offset;
    mShakePhase = shakePhase + sMojTrapFloatShakeStep;
    u32 time2 = mRecoverTimer.mTime;
    if (time2 < mRecoverTimer.mDuration) {
        mRecoverTimer.mTime = (s32)time2 + 1;
    } else {
        mStateMachine.change(cState_Move);
    }
    playSE2(sead::SafeString("SE_OBJ_PRE_RECOVER"), NULL);
}

bool MojTrapFloat::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Ice) {
            mStateMachine.change(cState_Stop);
        } else {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (hitKind == cHitKind_Sword) {
                sPlayerMgr2->startSwordRecoil(&mPosition, false, 0.3f);
            } else {
                if (hitKind != cHitKind_Hammer) return false;
                sPlayerMgr2->startHammerRecoil(&mPosition, 0.3f);
            }
            mHitCooldown = 0x1E;
        }
    }
    return false;
}

void MojTrapFloat::enterMove()
{

}

// It only moves on while no ice holds it.
void MojTrapFloat::updatePosition()
{
    sead::Vector3f modelPosition;
    f32 x;
    RailMover* railMover = mRailMover;
    if (railMover->mFirstPoint) {
        if ((u8)mStateMachine.mState == cState_Move) {
            railMover->update();
            mRailMover->getPosition(&mPosition);
        }
        CollisionShape* shape = mShape;
        shape->mPosition = mPosition;
        mShape->update();
        modelPosition.setAdd(mPosition, mShakeOffset);
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        makeRotationZXY(&model->mMatrix, 0, mAngle, 0);
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        model2->mMatrix.m[0][3] = modelPosition.x;
        model2->mMatrix.m[1][3] = modelPosition.y;
        model2->mMatrix.m[2][3] = modelPosition.z;
        mModel->updateMatrix();
        mShadow->setPosition(&modelPosition);
    }
}

void MojTrapFloat::exitRecover(s32 next)
{
    f32 x;
    resetModelFrozen(mModel);
    setHitAttr(&mCollider, mDefaultHitAttr);
    mShakeOffset.x = 0.0f;
    mShakeOffset.y = 0.0f;
    mShakeOffset.z = 0.0f;
    playSE(sead::SafeString("SE_OBJ_RECOVER_FROM_ICE"), NULL);
}

void MojTrapFloat::enterRecover()
{
    mRecoverTimer.mDuration = 0x3C;
    mRecoverTimer.mRate = 0.016666668f;
    mRecoverTimer.mTime = 0;
    mShakePhase = 0;
    mShakeRate = 0.0f;
}

void MojTrapFloat::calc()
{
    s32 cooldown = mHitCooldown - 1;
    if (cooldown < 0) cooldown = 0;
    mHitCooldown = cooldown;
    if ((s16)cooldown == 0) checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1608, NULL, NULL);
    mStateMachine.execute();
    updatePosition();
}

void MojTrapFloat::executeMove()
{
    mAngle = sMojTrapFloatSpin + mAngle;
    RailMover* railMover = mRailMover;
    s8 state = railMover->mStateMachine.mState;
    if (state != 1 && state != 2 && !railMover->mIsTriggerMoving) return;
    playSENum("SE_TrapFloat_MOVE", &mPosition, 0, NULL);
}

void MojTrapFloat::executeStop()
{
    s32 freezeFrames = getFreezeFrames();
    if (freezeFrames <= (s32)mStateMachine.mTimer) mStateMachine.change(cState_Recover);
}

MojTrapFloat::MojTrapFloat(ActorParam* param)
    : Actor(param),
      mModel(createModel(1, 0, 0, true, 0, 0)),
      mShadow(createShadow(0)),
      mRailMover(new RailMover(param)),
      mShape(createShape(0)),
      mShakeOffset(sead::Vector3f::zero),
      mShakePhase(0),
      mShakeRate(0.0f),
      mHitCooldown(0),
      mHitDelegate(this, &MojTrapFloat::onHit)
{

    mModel->mFlags |= 0x40000000;
    makeRotationZXY(&mModel->mMatrix, 0, mAngle, 0);
    mModel->mFlags |= 0x40000000;
    mModel->mMatrix.m[0][3] = mPosition.x;
    mModel->mMatrix.m[1][3] = mPosition.y;
    mModel->mMatrix.m[2][3] = mPosition.z;

    mShape->mPosition = mPosition;
    mShape->update();
    mShape->mAttribute = 0xE4;
    mShape->mFlags |= 0x2000;
    s32 ownerId = mId;
    initCollider(&mCollider, mShape, mHitAttr, &ownerId, param->mRoom, NULL, 0xFFFF);
    mShape->mFlags |= 8;
    mShape->mFlags = mShape->mFlags & ~0x1800 | 0x1000;
    mShape->mFlags |= 0x100000;

    mStateMachine.initialize(this, 3);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.registerState(cState_Move, "cState_Move", &MojTrapFloat::enterMove, &MojTrapFloat::executeMove, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &MojTrapFloat::enterStop, &MojTrapFloat::executeStop, NULL);
    mStateMachine.registerState(cState_Recover, "cState_Recover", &MojTrapFloat::enterRecover, &MojTrapFloat::executeRecover, &MojTrapFloat::exitRecover);
    mStateMachine.change(cState_Move);
    updatePosition();
}

MojTrapFloat::~MojTrapFloat()
{

}
