#include "Actor/Object/ObjPictureZeldaEnter.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcMedium.hpp"
#include "Actor/Object/ObjPictureZelda.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void ObjPictureZelda::enterFall()
{
    sead::Vector3f wallEnd;
    sead::Vector3f groundCorrection;
    s32 groundQuery[11];
    sead::Vector3f start;
    s32 groundEnd[3];
    s32 wallCorrection[3];
    s32 wallQuery[11];
    f32 x;
    s32 leanAngle;
    start = mPosition;
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    field<s32>(groundEnd, 0x0) = bits(mPosition.x);
    field<s32>(groundEnd, 0x4) = y;
    field<s32>(groundEnd, 0x8) = z;
    field<f32>(groundEnd, 0x4) = flt(y) - 3.0f;
    groundCorrection = *&sead::Vector3f::zero;
    field<s32>(groundQuery, 0x4) = 0;
    field<s32>(groundQuery, 0x8) = 0;
    field<s32>(groundQuery, 0x10) = (s32)this & (-0x10000) | (u32)-1 >> 16;
    field<s32>(groundQuery, 0xC) = 0;
    field<s32>(groundQuery, 0x18) = 0;
    field<f32>(groundQuery, 0x24) = 0.0f;
    field<u8>(groundQuery, 0x28) = 0;
    field<u8>(groundQuery, 0x29) = 1;
    field<s32>(groundQuery, 0x14) = 3;
    field<s32>(groundQuery, 0x0) = (s32)&groundCorrection;
    field<s32>(groundQuery, 0x20) = (s32)&start;
    field<s32>(groundQuery, 0x1C) = (s32)groundEnd;
    if (sCollisionMgr->checkLine((SweepQuery*)groundQuery, 0xFF)) mGroundDistance = 3.0f - groundCorrection.y;
    wallEnd.x = 0.0f;
    wallEnd.y = 0.0f;
    wallEnd.z = -2.0f;
    rotateY(&wallEnd, mAngle);
    wallEnd.setAdd(wallEnd, mPosition);
    field<s32>(wallQuery, 0x4) = 0;
    field<s32>(wallQuery, 0x8) = 0;
    field<s16>(wallQuery, 0x10) = -1;
    field<s32>(wallQuery, 0xC) = 0;
    field<s32>(wallQuery, 0x18) = 0;
    field<f32>(wallQuery, 0x24) = 0.0f;
    field<u8>(wallQuery, 0x28) = 0;
    field<u8>(wallQuery, 0x29) = 1;
    s32 x13 = bits(sead::Vector3f::zero.x);
    s32 y2 = bits(sead::Vector3f::zero.y);
    s32 z2 = bits(sead::Vector3f::zero.z);
    field<s32>(wallQuery, 0x20) = (s32)&start;
    field<s32>(wallQuery, 0x1C) = (s32)&wallEnd;
    field<s32>(wallCorrection, 0x0) = x13;
    field<s32>(wallCorrection, 0x4) = y2;
    field<s32>(wallCorrection, 0x8) = z2;
    field<s32>(wallQuery, 0x14) = 9;
    field<s32>(wallQuery, 0x0) = (s32)wallCorrection;
    if (!sCollisionMgr->checkLine((SweepQuery*)wallQuery, 0xFF)) {
        mLeanAngle = 0x40000000;
    } else {
        f32 correctionX = field<f32>(wallCorrection, 0x0);
        f32 correctionZ = field<f32>(wallCorrection, 0x8);
        f32 wallDistance = 2.0f - __builtin_sqrtf(correctionX * correctionX + correctionZ * correctionZ);
        if (!(wallDistance >= 0.0f)) {
            if (!(2.15f >= -wallDistance)) {
                leanAngle = atanTable(2.15f / -wallDistance) + (s32)(s32)0xC0000000;
            } else {
                leanAngle = -atanTable(-wallDistance / 2.15f);
            }
        } else if (!(2.15f >= wallDistance)) {
            leanAngle = 0x40000000 - atanTable(2.15f / wallDistance);
        } else {
            leanAngle = atanTable(wallDistance / 2.15f);
        }
        mLeanAngle = leanAngle;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTiltSpeed = 0;
    mFallOffset = 0.0f;
}

void ObjPictureZelda::enterHide()
{
    mModel->setVisible(false);
}

void ObjPictureZelda::enterMove()
{
    mIsHeld = false;
    mMoveStartPosition = mPosition;
}

void ObjPictureZelda::enterRail()
{
    mViewDistanceSq = -1.0f;
    mFlags |= 4;
}

void ObjPictureZelda::enterCarry()
{
    AnimRequest animRequest(1, 0xA, false);
    mAnimator->play(&animRequest);
}

void ObjPictureZelda::enterFlash()
{

}

void ObjPictureZelda::enterFloat()
{

}

void ObjPictureZelda::executeSenseTalk()
{

}

void calcEventCamera(CameraParam* out, ObjPictureZelda* picture, f32 rate)
{
    f32 x;
    f32 x3 = interpolateSmoothly(20.0f, 32.0f, rate);
    f32 x6 = flt(toInt(interpolateSmoothly((f32)sObjPictureZeldaCameraStartAngleX, (f32)sObjPictureZeldaCameraEndAngleX, rate)));
    f32 x9 = flt(toInt(interpolateSmoothly((f32)sObjPictureZeldaCameraStartAngleY, (f32)sObjPictureZeldaCameraEndAngleY, rate)));
    f32 x12 = interpolateSmoothly(8.0f, 7.0f, rate);
    f32 x15 = interpolateSmoothly(4.0f, 4.0f, rate);
    f32 x18 = interpolateSmoothly(0.5f, 0.5f, rate);
    f32 x21 = flt(toUInt(interpolateSmoothly(0.0f, 0.0f, rate)));
    f32 x24 = interpolateSmoothly(sObjPictureZeldaCameraStartOffset.x, sObjPictureZeldaCameraEndOffset.x, rate);
    f32 x27 = interpolateSmoothly(sObjPictureZeldaCameraStartOffset.y, sObjPictureZeldaCameraEndOffset.y, rate);
    f32 x30 = interpolateSmoothly(sObjPictureZeldaCameraStartOffset.z, sObjPictureZeldaCameraEndOffset.z, rate);
    out->mFovy = x3;
    out->mAtOffset.z = x30;
    (f32&)out->mAngleX = x6;
    (f32&)out->mAngleY = x9;
    out->mDistance = x12;
    out->mStereoParam.mLevelDistance = x15;
    out->mStereoParam.mFactor = x18;
    field<f32>(out, 0x18) = x21;
    out->mAtOffset.x = x24;
    out->mAtOffset.y = x27;
    field<s32>(out, 0x28) = (u16)0 | 0;
}

void ObjPictureZelda::enterAppear()
{
    mIsAttached = false;
    Actor* actor = sActorMgr->mTable.findById(mTargetId);
    NpcMedium* yuga = sead::DynamicCast<NpcMedium>(actor);
    if (yuga) {
        AnimRequest animRequest(2, 0x3C, false);
        mAnimator->play(&animRequest);
    }
}

void ObjPictureZelda::enterRevert()
{

}

// Holds the camera for 180 frames, then moves it for 300; returns true at the end.
bool ObjPictureZelda::updateEventCamera()
{
    s32 params[41];
    s32 frames2;
    s32 isEnd;
    s32 frames = mFrames;
    MainCamera* camera = sCameraMgr->mCamera;
    if (frames == 0) {
        if (camera) {
            calcEventCamera((CameraParam*)((s32)params + 0x64), this, 0.0f);
            f32 x5 = field<f32>(params, 0x68);
            f32 x6 = field<f32>(params, 0x6C);
            f32 x7 = field<f32>(params, 0x70);
            f32 x8 = field<f32>(params, 0x74);
            f32 x9 = field<f32>(params, 0x78);
            f32 x10 = field<f32>(params, 0x7C);
            f32 x11 = field<f32>(params, 0x80);
            field<f32>(params, 0xC) = field<f32>(params, 0x64);
            field<f32>(params, 0x10) = x5;
            field<f32>(params, 0x14) = x6;
            field<f32>(params, 0x18) = x7;
            field<f32>(params, 0x1C) = x8;
            field<f32>(params, 0x20) = x9;
            field<f32>(params, 0x24) = x10;
            field<f32>(params, 0x28) = x11;
            copy<3>((void*)((s32)params + 0x2C), (void*)((s32)params + 0x84));
            field<f32>(params, 0x98) = -1.0f;
            field<f32>(params, 0x9C) = 0.0f;
            field<f32>(params, 0xA0) = -1.0f;
            field<s32>(params, 0x8) = (s32)params + 0x98;
            field<s32>(params, 0x0) = 0;
            field<s32>(params, 0x4) = 0;
            camera->moveTo(&mCameraRequest, &mPosition, (CameraParam*)((s32)params + 0xC), field<s32>(params, 0x0), field<s32>(params, 0x4), (sead::Vector3f*)field<s32>(params, 0x8));
            frames2 = mFrames;
            goto L4A;
        }
    } else if (camera) {
        s32 moveFrames = frames - 0xB4;
        if (moveFrames < 0) moveFrames = 0;
        calcEventCamera((CameraParam*)params, this, ((f32)moveFrames - 0.0f) / 300.0f);
        f32 x20 = field<f32>(params, 0x4);
        f32 x21 = field<f32>(params, 0x8);
        f32 x22 = field<f32>(params, 0xC);
        f32 x23 = field<f32>(params, 0x10);
        f32 x24 = field<f32>(params, 0x14);
        f32 x25 = field<f32>(params, 0x18);
        f32 x26 = field<f32>(params, 0x1C);
        field<f32>(params, 0x38) = field<f32>(params, 0x0);
        field<f32>(params, 0x3C) = x20;
        field<f32>(params, 0x40) = x21;
        field<f32>(params, 0x44) = x22;
        field<f32>(params, 0x48) = x23;
        field<f32>(params, 0x4C) = x24;
        field<f32>(params, 0x50) = x25;
        field<f32>(params, 0x54) = x26;
        copy<3>((void*)((s32)params + 0x58), (void*)((s32)params + 32));
        camera->updateMove(&mCameraRequest, &mPosition, (CameraParam*)((s32)params + 0x38));
        frames2 = mFrames;
        if ((u32)frames2 < 0x1E0) goto L4A;
        isEnd = 1;
        mFrames = 0;
        return isEnd;
    }
    return true;
L4A:;
    mFrames = frames2 + 1;
    isEnd = 0;
    return isEnd;
}

void ObjPictureZelda::executeEventCamera()
{
    s32 cameraStep = mCameraStep;
    if (cameraStep == 0) {
        if (mFrames != 0) {
            mFrames = 0;
            mCameraStep = 1;
        } else {
            mFrames = 1;
        }
        return;
    }
    if (cameraStep == 1) {
        if (!updateEventCamera()) return;
    } else {
        if (cameraStep != 2) {
            if (cameraStep != 3) return;
            s32 railMover = (s32)mRailMover;
            if (railMover != 0) railMover = 7;
            mStateMachine.change(railMover);
            return;
        }
        if (mFrames == 0) {
            mColorFade.start(0x3C, 0x82, 0x3C, cColorFadeColor_Black, 3, true);
            mFrames++;
            return;
        }
        if (mColorFade.mInFrames != 0 || mColorFade.mHoldFrames == 0) return;
        MainCamera* camera = sCameraMgr->mCamera;
        if (camera) camera->CameraBase::release(&mCameraRequest, 0, 0);
    }
    mCameraStep++;
    return;
}
