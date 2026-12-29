#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/KinStaKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjKinSta::executeGetDemo()
{

}

void ObjKinSta::startBound()
{
    s32 v;
    if ((u8)mStateMachine.mState != cState_Stop) return;
    KinStaKind kind = mKind;
    if (kind == (KinStaKind)3 || kind == (KinStaKind)6 || kind == (KinStaKind)7) {
        v = 4;
    } else {
        if (kind != (KinStaKind)8) return;
        v = 0xC;
    }
    mStateMachine.change(v);
}

void ObjKinSta::executeBrokeOut()
{
    f32 y;
    mVelocity.y -= 0.02f;
    f32 x = mVelocity.x;
    mVelocity.x = x + -x * 0.045f;
    f32 z = mVelocity.z;
    mVelocity.z = z + -z * 0.045f;
    EaseOutAngle* fallAngle = mFallAngle;
    fallAngle->mValue = stepEaseOut(&fallAngle->mProgress, fallAngle->mFrom, fallAngle->mTo, fallAngle->mStep);
    mAngleX = mFallAngle->getAngle();
    mPosition.setAdd(mPosition, mVelocity);
    if ((s32)mStateMachine.mTimer > 0x19) {
        collideWithGround();
        if (isOnWall()) {
            if (isOnGround()) {
                y = -0.02f;
                mVelocity.y = y;
            } else {
                y = mVelocity.y;
            }
            if (y > 0.0f) mVelocity.y = y * 0.2f;
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
        }
        if (isOnGround()) {
            mStateMachine.change(cState_Bound);
            playSE(sead::SafeString("SE_KinSta_BOUND"), NULL);
        }
    }
}

void ObjKinSta::enterFall()
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = -0.175f;
}

void ObjKinSta::enterStop()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsPulledOff = false;
}

void ObjKinSta::enterWait()
{
    AnimRequest animRequest(2, 6, false);
    mAnimator->play(&animRequest);
}

void ObjKinSta::executeSandFall()
{
    mPosition.setAdd(mPosition, mVelocity);
    u32 timer = mStateMachine.mTimer;
    mVelocity.y -= 0.02f;
    if ((s32)timer > 0x1E && collideWithGround() != 0) mVelocity.y = -0.02f;
    f32 heightDiff = mStartPosition.y - mPosition.y;
    if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
    f32 heightDiffBits = heightDiff;
    if (mVelocity.y < 0.0f && heightDiffBits < 1.0f) mStateMachine.change(cState_SandBound);
}

void ObjKinSta::executeBoundWait()
{
    if ((s32)mStateMachine.mTimer == 0x3C) mStateMachine.change(cState_Bound);
}

void ObjKinSta::enterBound()
{
    if (!mModel->mIsVisible) playSE(sead::SafeString("SE_KinSta_APPEAR"), NULL);
    mModel->setVisible(true);
    mShadow->setVisible(true);
    if (mKind == (KinStaKind)7) {
        AnimRequest animRequest(5, 6, false);
        mAnimator->play(&animRequest);
    } else {
        AnimRequest animRequest2(1, 6, false);
        mAnimator->play(&animRequest2);
    }
    mVelocity.y = 0.0f;
    mChirpsReversed = true;
}

void ObjKinSta::enterErase()
{
    mIsDead = true;
}

void ObjKinSta::enterWater()
{
    AnimRequest animRequest(0, 6, false);
    mAnimator->play(&animRequest);
    AnimRequest animRequest2(0, 6, false);
    mMaterialAnimator->play(&animRequest2);
    CollisionShape* touchShape = mTouchShape;
    field<f32>(touchShape, 0x58) *= 3.0f;
}

void ObjKinSta::executeSandBound()
{
    f32 y;
    mPosition.setAdd(mPosition, mVelocity);
    mVelocity.y -= 0.02f;
    if (collideWithGround() != 0) mVelocity.y = -0.02f;
    if (mAnimator->mTracks->mAnim == 2 && checkHitInRoom(mTouchShape, (ContactDelegate*)&mTouchDelegate, 0x100, NULL, NULL)) mStateMachine.change(cState_GetDemo);
    y = mVelocity.y;
    f32 heightDiff = mStartPosition.y - mPosition.y;
    if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
    f32 heightDiffBits = heightDiff;
    if (y < -0.19999999f && heightDiffBits < 1.0f) mStateMachine.change(cState_SandBound);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        AnimRequest request(2, 6, false);
        mAnimator->play(&request);
    }
}
