#include "Camera/TagSageRoomCameraMgrFollow.hpp"

#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/TagSageRoomCameraMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern f32 data_007095B8;
extern s32 data_007095C8;

// Moves along with the rising Triforce of Courage and turns once it has gone on for some time.
void TagSageRoomCameraMgr::followRise(sead::Vector3f* move)
{
    CameraParam param;
    sead::Vector3f target;
    f32 z;
    s32 fullSpeed;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    s32 followFrames = mFollowFrames;
    f32 sSageRoomFollowTurnSpeed2 = flt(sSageRoomFollowTurnSpeed);
    MainCamera* camera = sCameraMgr2->mCamera;
    if (followFrames == 0) {
        f32 rampAngle = 0.0f;
        s32 i = 1;
        s32 j = 0;
        s32 k = 0x32;
        mFollowTurnAngle = sSageRoomEndAngle - camera->mAngleY;
        do {
            s32 v = j * i;
            i++;
            j++;
            s32 rampStep = (s32)(v + ((u32)v >> 0x1F)) >> 1;
            f32 stepAngle = (f32)rampStep * 0.0007843137f * (f32)bits(sSageRoomFollowTurnSpeed2) * 8.381904e-8f;
            if ((f32)rampStep * 0.0007843137f * (f32)bits(sSageRoomFollowTurnSpeed2) * 8.381904e-8f < 0.0f) stepAngle = -stepAngle;
            k--;
            rampAngle = stepAngle + rampAngle;
        } while (k != 0);
        f32 turnSpeed = (f32)bits(sSageRoomFollowTurnSpeed2);
        if (!(turnSpeed > 0.0f)) turnSpeed = -turnSpeed;
        s32 turnFrames = toInt((2147483648.0f - rampAngle * 2.0f) / turnSpeed);
        mFollowTurnFrames = turnFrames;
        mFollowTurnFrames = turnFrames + 0x64;
    }
    s32 turn = 0;
    if (followFrames >= 0x96) {
        s32 followTurnFrames = mFollowTurnFrames;
        if (followTurnFrames >= 0) {
            s32 speed = bits(sSageRoomFollowTurnSpeed2);
            f32 turnFrame = (f32)(followFrames - 0x96);
            if (turnFrame >= 50.0f) {
                sSageRoomFollowTurnSpeed2 = (f32)followTurnFrames - turnFrame;
                if (sSageRoomFollowTurnSpeed2 >= 50.0f) goto L67;
            }
            if (turnFrame >= 50.0f) sSageRoomFollowTurnSpeed2 = flt(followTurnFrames);
            fullSpeed = speed;
            if (turnFrame < 50.0f) sSageRoomFollowTurnSpeed2 = turnFrame;
            if (turnFrame >= 50.0f) sSageRoomFollowTurnSpeed2 = (f32)bits(sSageRoomFollowTurnSpeed2) - turnFrame;
            speed = toInt((f32)fullSpeed * ((f32)toInt((sSageRoomFollowTurnSpeed2 + 1.0f) * sSageRoomFollowTurnSpeed2 * 0.5f) * 0.0007843137f));
        L67:;
            if ((f32)followTurnFrames == turnFrame) {
                speed = 0;
                mFollowTurnFrames = -1;
            }
            turn = toInt((f32)speed * ((f32)mFollowTurnAngle * 4.656613e-10f));
        }
    }
    sead::Vector3f* at = sCameraMgr2->getAt();
    f32 x5 = at->x;
    f32 y = at->y;
    target.z = at->z;
    target.x = x5;
    target.y = y;
    target.setAdd(target, *move);
    f32 angleX = flt(sCameraParams[64].mAngleX);
    f32 angleY = flt(sCameraParams[64].mAngleY);
    f32 distance = sCameraParams[64].mDistance;
    f32 levelDistance = sCameraParams[64].mStereoParam.mLevelDistance;
    f32 factor = sCameraParams[64].mStereoParam.mFactor;
    f32 x10 = data_007095B8;
    f32 x11 = sCameraParams[64].mAtOffset.x;
    param.mFovy = sCameraParams[64].mFovy;
    (f32&)param.mAngleX = angleX;
    (f32&)param.mAngleY = angleY;
    param.mDistance = distance;
    param.mStereoParam.mLevelDistance = levelDistance;
    param.mStereoParam.mFactor = factor;
    field<f32>(&param, 0x18) = x10;
    param.mAtOffset.x = x11;
    f32 y2 = sCameraParams[64].mAtOffset.y;
    z = sCameraParams[64].mAtOffset.z;
    field<s32>(&param, 0x28) = data_007095C8;
    param.mAtOffset.y = y2;
    param.mAtOffset.z = z;
    param.mAngleY = camera->mAngleY + turn;
    param.mAtOffset.x = 0.0f;
    param.mAtOffset.y = 0.0f;
    param.mAtOffset.z = 0.0f;
    camera->updateTopMove(&target, &param);
    mFollowFrames++;
}

void TagSageRoomCameraMgr::executeAppearSage()
{

}

void TagSageRoomCameraMgr::executePlayerExit()
{

}

void TagSageRoomCameraMgr::executePlayerFree()
{
    s32 frames = mFrames;
    s32* p = &mFrames;
    if (frames >= 0) {
        *p = frames + 1;
        if (frames + 1 >= 0x96) {
            sPlayerMgr->setMoveBlocked(false);
            p = (s32*)-1;
            mFrames = (s32)p;
        }
    }
}

void TagSageRoomCameraMgr::executeGetTriForce()
{
    if (mHasArrived) return;
    MainCamera* camera = sCameraMgr->mCamera;
    mHasArrived = chaseRate(&mAt, mTarget, 0.04f, 0.012f, 3.40282347e38f);
    camera->updateMove(&mRequest, &mAt, &mParam);
}
