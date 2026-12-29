#include "Camera/TagSageRoomCameraMgrRise.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/TagSageRoomCameraMgr.hpp"
#include "Camera/TagSageRoomCameraMgrFollow.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

extern f32 data_0070937C;

void TagSageRoomCameraMgr::enterAppearTriForce()
{
    mFlags |= 2;
    mFrames = 0;
    mTurnFrames = -1;
}

void TagSageRoomCameraMgr::enterAppearWarpHole()
{
    mReleaseFrames = 0x28;
    mHasArrived = false;
    Actor* actor = sActorMgr->mTable.findById(mWarpId);
    Actor* actor2 = sead::DynamicCast<Actor>(actor);
    mTarget = actor2->mPosition;
    sPlayerMgr->setMoveBlocked(true);
    mFrames = 0;
}

void TagSageRoomCameraMgr::enterGetEndTriForce()
{
    sead::Vector3f limit;
    mTarget = sSageRoomGetEndCameraAt;
    mParam.mFovy = sCameraParams[51].mFovy;
    mParam.mAngleX = sCameraParams[51].mAngleX;
    mParam.mAngleY = sCameraParams[51].mAngleY;
    mParam.mDistance = sCameraParams[51].mDistance;
    f32 factor = sCameraParams[51].mStereoParam.mFactor;
    f32 x = data_0070937C;
    mParam.mStereoParam.mLevelDistance = sCameraParams[51].mStereoParam.mLevelDistance;
    mParam.mStereoParam.mFactor = factor;
    field<f32>(this, 0x474) = x;
    mParam.mAtOffset = sCameraParams[51].mAtOffset;
    mParam.mStartFrames = sCameraParams[51].mStartFrames;
    mParam.mEndFrames = sCameraParams[51].mEndFrames;
    MainCamera* camera = sCameraMgr->mCamera;
    limit.x = -1.0f;
    limit.y = 0.0f;
    limit.z = -1.0f;
    camera->moveTo(&mEndRequest, &mTarget, &mParam, mParam.mStartFrames, 0, &limit);
    mFrames = 0;
    mFlags |= 2;
}

void TagSageRoomCameraMgr::executeRiseSagesPlaceStep()
{
    sead::Vector3f rise;
    s32 frame = mFrames + 1;
    mFrames = frame;
    s32 turnFrames = mTurnFrames;
    s32 isTurning = 0;
    if (frame < turnFrames) {
        s32 rampFrame = frame;
        s32 rampFrames = 0xB4;
        if (rampFrame >= rampFrames) {
            rampFrame = turnFrames - frame;
            rampFrames = 0xB4;
        }
        s32 sSageRoomRiseTurnSpeed2 = sSageRoomRiseTurnSpeed;
        if (rampFrame < rampFrames) {
            if (frame >= 0xB4) frame = turnFrames - frame;
            sSageRoomRiseTurnSpeed2 = toInt((f32)sSageRoomRiseTurnSpeed2 * ((f32)toInt(((f32)frame + 1.0f) * (f32)frame * 0.5f) * 0.000061387356f));
        }
        isTurning = 1;
        mParam.mAngleY += sSageRoomRiseTurnSpeed2;
    }
    s32 frames = mFrames;
    s32 riseFrames = mRiseFrames;
    if (riseFrames <= frames) {
        if (isTurning == 0) return;
    } else {
        f32 riseSpeed = 0.039f;
        if (frames < 0xB4 || riseFrames - frames < 0xB4) {
            if (frames >= 0xB4) frames = mRiseFrames - frames;
            riseSpeed = (f32)toInt(((f32)frames + 1.0f) * (f32)frames * 0.5f) * 0.000061387356f * riseSpeed;
        }
        rise.x = 0.0f;
        rise.y = riseSpeed;
        rise.z = 0.0f;
        mTarget.setAdd(mTarget, rise);
    }
    sCameraMgr->mCamera->updateTopMove(&mTarget, &mParam);
}

void TagSageRoomCameraMgr::executeAppearTriForceBrave()
{
    sPlayerMgr->setMoveBlocked(true);
}

void TagSageRoomCameraMgr::enterRiseEndTriForce()
{
    mFlags &= ~2;
    s32 turn = degToAngle(335.0f);
    if (sSageRoomRiseTurnSpeed < 0) {
        f32 negatedTurn = (f32)turn * -1.0f;
        turn = toInt(negatedTurn);
        if ((f32)turn != negatedTurn && !(0.0f <= negatedTurn)) turn--;
    }
    CameraMgr* sCameraMgr2 = sCameraMgr;
    sCameraMgr2->mResumeAngleY = turn + sSageRoomEndAngle;
    sCameraMgr2->mHasResumeAngleY = true;
    sCameraMgr2->mCamera->CameraBase::release(&mRequest, (u16)mReleaseFrames, 0);
}

void TagSageRoomCameraMgr::enterRiseSagesPlaceStep()
{
    f32 y;
    mFlags |= 2;
    MainCamera* camera = sCameraMgr->mCamera;
    camera->getParam(&mParam);
    f32 rampDegrees = 0.0f;
    s32 sSageRoomRiseTurnSpeed2 = sSageRoomRiseTurnSpeed;
    s32 i = 1;
    s32 j = 0;
    s32 k = 0xB4;
    do {
        s32 degreeStep = (s32)(j * i + ((u32)(j * i) >> 0x1F)) >> 1;
        k--;
        i++;
        j++;
        rampDegrees = (!((f32)degreeStep * 0.000061387356f * (f32)sSageRoomRiseTurnSpeed2 * 8.381904e-8f < 0.0f) ? (f32)degreeStep * 0.000061387356f * (f32)sSageRoomRiseTurnSpeed2 * 8.381904e-8f : -((f32)degreeStep * 0.000061387356f * (f32)sSageRoomRiseTurnSpeed2 * 8.381904e-8f)) + rampDegrees;
    } while (k != 0);
    s32 v2 = 1;
    f32 degreesPerFrame = (f32)sSageRoomRiseTurnSpeed2 * 8.381904e-8f;
    if (!(degreesPerFrame > 0.0f)) degreesPerFrame = -degreesPerFrame;
    f32 evenRise = 0.0f;
    f32 oddRise = evenRise;
    mTurnFrames = toInt((335.0f - rampDegrees * 2.0f) / degreesPerFrame) + 0x168;
    s32 v3 = 0;
    s32 m = 0x5A;
    do {
        m--;
        s32 evenStep = (s32)(v3 * v2 + ((u32)(v3 * v2) >> 0x1F)) >> 1;
        s32 v5 = v3 + 1;
        v3 += 2;
        s32 oddStep = v5 * (v2 + 1);
        evenRise = evenRise + (f32)evenStep * 0.000061387356f * 0.039f;
        v2 += 2;
        oddRise = oddRise + (f32)(s32)((s32)(oddStep + ((u32)oddStep >> 0x1F)) >> 1) * 0.000061387356f * 0.039f;
    } while (m != 0);
    mRiseFrames = toInt((15.0f - (evenRise + oddRise) * 2.0f) * 25.641026f) + 0x168;
    mFrames = 0;
    field<f32>(this, 0x4D0) = 0.0f;
    mAt.x = camera->mAt.x;
    mAt.y = camera->mAt.y;
    f32 z = camera->mAt.z;
    mAt.z = z;
    mTarget.x = mAt.x;
    y = mAt.y;
    mTarget.z = z;
    mTarget.y = y;
}

void TagSageRoomCameraMgr::enterAppearTriForceBrave()
{
    sPlayerMgr->setMoveBlocked(true);
}
