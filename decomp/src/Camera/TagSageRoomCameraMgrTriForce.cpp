#include "Camera/TagSageRoomCameraMgrTriForce.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/TagSageRoomCameraMgr.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

extern f32 data_00709350;
extern f32 data_00709668;
extern f32 data_007099AC;

void TagSageRoomCameraMgr::executeAppearTriForce()
{
    sead::Vector3f cameraAt;
    sead::Matrix34f rotation;
    sead::Quatf quat;
    f32 x;
    s32 frames = mFrames;
    if (frames >= 0x78) {
        MainCamera* camera = sCameraMgr->mCamera;
        s32 frame = frames - 0x78;
        if (frame == 0) {
            s32 i = 0x12C;
            mParam.mFovy = sCameraParams[87].mFovy;
            mParam.mAngleX = sCameraParams[87].mAngleX;
            mParam.mAngleY = sCameraParams[87].mAngleY;
            mParam.mDistance = sCameraParams[87].mDistance;
            f32 factor = sCameraParams[87].mStereoParam.mFactor;
            x = data_007099AC;
            mParam.mStereoParam.mLevelDistance = sCameraParams[87].mStereoParam.mLevelDistance;
            f32 rampTurn = 0.0f;
            mParam.mStereoParam.mFactor = factor;
            field<f32>(this, 0x474) = x;
            mParam.mAtOffset = sCameraParams[87].mAtOffset;
            s32 j = 0;
            mParam.mStartFrames = sCameraParams[87].mStartFrames;
            s32 k = 1;
            mParam.mEndFrames = sCameraParams[87].mEndFrames;
            s32 sSageRoomTriForceTurnSpeed2 = sSageRoomTriForceTurnSpeed;
            do {
                s32 rampStep = (s32)(j * k + ((u32)(j * k) >> 0x1F)) >> 1;
                i--;
                k++;
                j++;
                rampTurn = (!((f32)rampStep * 0.000022148395f * (f32)sSageRoomTriForceTurnSpeed2 * 8.381904e-8f < 0.0f) ? (f32)rampStep * 0.000022148395f * (f32)sSageRoomTriForceTurnSpeed2 * 8.381904e-8f : -((f32)rampStep * 0.000022148395f * (f32)sSageRoomTriForceTurnSpeed2 * 8.381904e-8f)) + rampTurn;
            } while (i != 0);
            f32 turnPerFrame = (f32)sSageRoomTriForceTurnSpeed2 * 8.381904e-8f;
            if (!(turnPerFrame > 0.0f)) turnPerFrame = -turnPerFrame;
            s32 fullTurnFrames = toInt((308.99f - rampTurn * 2.0f) / turnPerFrame);
            mRiseFrames = fullTurnFrames;
            mRiseFrames = fullTurnFrames + 0x258;
            camera->getParam(&mResumeParam);
            mTarget = camera->mAt;
            if (1 == 0) goto LB2;
        } else {
            s32 riseFrames = mRiseFrames;
            if (frame >= riseFrames) {
                if (frame - riseFrames >= 0x2D) {
                    if (mTurnFrames >= 0) goto LB2;
                    camera->updateTopMove(&mTarget, &mResumeParam);
                    mTurnFrames = 0;
                    goto LB2;
                }
            } else {
                s32 sSageRoomTriForceTurnSpeed3 = sSageRoomTriForceTurnSpeed;
                if (frame < 0x12C || riseFrames - frame < 0x12C) {
                    if (frame >= 0x12C) frame = riseFrames - frame;
                    sSageRoomTriForceTurnSpeed3 = toInt((f32)sSageRoomTriForceTurnSpeed3 * ((f32)toInt(((f32)frame + 1.0f) * (f32)frame * 0.5f) * 0.000022148395f));
                }
                mParam.mAngleY += sSageRoomTriForceTurnSpeed3;
            }
        }
        cameraAt.z = -5.0f;
        cameraAt.x = 0.0f;
        cameraAt.y = 0.5f;
        makeQuat(&quat, &sead::Vector3f::ey, mParam.mAngleY);
        makeRotation(&rotation, &quat);
        transformPoint(&cameraAt, &rotation, &cameraAt);
        camera->updateTopMove(&cameraAt, &mParam);
    }
LB2:;
    mFrames++;
}

void TagSageRoomCameraMgr::executeAppearWarpHole()
{
    mFrames++;
}

void TagSageRoomCameraMgr::executeGetEndTriForce()
{
    s32 frames = mFrames + 1;
    mFrames = frames;
    s32 sSageRoomGetEndTurnSpeed2 = sSageRoomGetEndTurnSpeed;
    if (frames < 0xB4) {
        s32 rampProduct = frames * (frames + 1);
        sSageRoomGetEndTurnSpeed2 = toInt((f32)sSageRoomGetEndTurnSpeed2 * ((f32)(s32)((s32)(rampProduct + ((u32)rampProduct >> 0x1F)) >> 1) * 0.000061387356f));
    }
    mParam.mAngleY = sSageRoomGetEndTurnSpeed2 + mParam.mAngleY;
    sCameraMgr->mCamera->updateMove(&mEndRequest, &mTarget, &mParam);
}

void TagSageRoomCameraMgr::enterAppearSage()
{

}

void TagSageRoomCameraMgr::enterPlayerExit()
{
    sead::Vector3f limit;
    mTarget = sSageRoomExitCameraAt;
    MainCamera* camera = sCameraMgr->mCamera;
    mParam.mFovy = sCameraParams[68].mFovy;
    mParam.mAngleX = sCameraParams[68].mAngleX;
    mParam.mAngleY = sCameraParams[68].mAngleY;
    mParam.mDistance = sCameraParams[68].mDistance;
    f32 factor = sCameraParams[68].mStereoParam.mFactor;
    f32 x = data_00709668;
    mParam.mStereoParam.mLevelDistance = sCameraParams[68].mStereoParam.mLevelDistance;
    mParam.mStereoParam.mFactor = factor;
    field<f32>(this, 0x474) = x;
    mParam.mAtOffset = sCameraParams[68].mAtOffset;
    mParam.mStartFrames = sCameraParams[68].mStartFrames;
    mParam.mEndFrames = sCameraParams[68].mEndFrames;
    mParam.mAngleY = camera->mAngleY;
    limit.x = -1.0f;
    limit.y = 0.0f;
    limit.z = -1.0f;
    camera->moveTo(&mEndRequest, &mTarget, &mParam, mParam.mStartFrames, 0, &limit);
}

void TagSageRoomCameraMgr::enterPlayerFree()
{
    CameraMgr* sCameraMgr2 = sCameraMgr;
    sCameraMgr2->mResumeAngleY = mParam.mAngleY;
    sCameraMgr2->mHasResumeAngleY = true;
    sCameraMgr2->mCamera->CameraBase::release(&mRequest, (u16)mReleaseFrames, 0);
}

void TagSageRoomCameraMgr::enterGetTriForce()
{
    sead::Vector3f limit;
    f32 x;
    mFlags &= ~2;
    mHasArrived = false;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_ObjTriForceBrave, sActorMgr2->mTable.mActors);
    ActorBase* p2 = *p;
    Actor* actor = sead::DynamicCast<Actor>(p2);
    if (actor) {
        mTriForceId = actor->mId;
        mTarget = actor->mPosition;
    }
    mParam.mFovy = sCameraParams[50].mFovy;
    mParam.mAngleX = sCameraParams[50].mAngleX;
    mParam.mAngleY = sCameraParams[50].mAngleY;
    mParam.mDistance = sCameraParams[50].mDistance;
    f32 factor = sCameraParams[50].mStereoParam.mFactor;
    f32 x5 = data_00709350;
    mParam.mStereoParam.mLevelDistance = sCameraParams[50].mStereoParam.mLevelDistance;
    mParam.mStereoParam.mFactor = factor;
    field<f32>(this, 0x474) = x5;
    mParam.mAtOffset = sCameraParams[50].mAtOffset;
    mParam.mStartFrames = sCameraParams[50].mStartFrames;
    mParam.mEndFrames = sCameraParams[50].mEndFrames;
    MainCamera* camera = sCameraMgr->mCamera;
    limit.x = -1.0f;
    limit.y = 0.0f;
    limit.z = -1.0f;
    camera->moveTo(&mRequest, &mTarget, &mParam, mParam.mStartFrames, 0, &limit);
}

void TagSageRoomCameraMgr::executeRiseEndTriForce()
{

}
