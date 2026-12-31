#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultCamera.hpp"
#include "Minigame/ShadowLinkResultEvent.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern f32 data_00708F04;
extern s32 data_00708F14;

void ShadowLinkResultCamera::update()
{
    CameraParam cameraParam;
    sead::Vector3f vector;
    f32 x;
    f32 z;
    f32 y;
    if (!mHasReturned) {
        s32 returnTimer = mReturnTimer;
        if (returnTimer > 0) {
            mReturnTimer = returnTimer - 1;
            if (returnTimer == 1) {
                MainCamera* camera = sCameraMgr->mCamera;
                if (camera) {
                    vector = *sPlayerMgr->mPlayerPosition;
                    vector.y = camera->mAt.y;
                    f32 angleX = flt(sCameraParams[25].mAngleX);
                    f32 angleY = flt(sCameraParams[25].mAngleY);
                    f32 distance = sCameraParams[25].mDistance;
                    f32 levelDistance = sCameraParams[25].mStereoParam.mLevelDistance;
                    f32 factor = sCameraParams[25].mStereoParam.mFactor;
                    x = data_00708F04;
                    f32 x2 = sCameraParams[25].mAtOffset.x;
                    cameraParam.mFovy = sCameraParams[25].mFovy;
                    (f32&)cameraParam.mAngleX = angleX;
                    (f32&)cameraParam.mAngleY = angleY;
                    cameraParam.mDistance = distance;
                    cameraParam.mStereoParam.mLevelDistance = levelDistance;
                    cameraParam.mStereoParam.mFactor = factor;
                    field<f32>(&cameraParam, 0x18) = x;
                    cameraParam.mAtOffset.x = x2;
                    y = sCameraParams[25].mAtOffset.y;
                    z = sCameraParams[25].mAtOffset.z;
                    field<s32>(&cameraParam, 0x28) = data_00708F14;
                    cameraParam.mAtOffset.y = y;
                    cameraParam.mAtOffset.z = z;
                    cameraParam.mFovy = camera->mFovy;
                    cameraParam.mAngleX = camera->mAngleX;
                    cameraParam.mAngleY = camera->mAngleY;
                    cameraParam.mDistance = camera->mDistance;
                    f32 levelDistance2 = camera->mStereoParam.mLevelDistance;
                    f32 factor2 = camera->mStereoParam.mFactor;
                    field<s32>(&cameraParam, 0x18) = field<s32>(camera, 0x1A0);
                    cameraParam.mStereoParam.mLevelDistance = levelDistance2;
                    cameraParam.mStereoParam.mFactor = factor2;
                    ShadowLinkResultEvent* event = mEvent;
                    event->setCamera(&vector, &cameraParam, (sead::Vector3f*)&sead::Vector3f::zero);
                }
                mHasReturned = true;
                goto L23;
            }
        }
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2) {
            EnemyShadowLink* shadowLink = sShadowLinkMgr2->getShadowLink();
            if (shadowLink) {
                f32 x7 = shadowLink->mSmoothPosition.x;
                f32 y2 = shadowLink->mSmoothPosition.y;
                mShadowLinkPosition.z = shadowLink->mSmoothPosition.z;
                mShadowLinkPosition.x = x7;
                mShadowLinkPosition.y = y2;
            }
        }
        MainCamera* camera2 = sCameraMgr->mCamera;
        if (camera2) camera2->addFocus(&mShadowLinkPosition, 0x64);
    }
L23:;
    mFrame++;
}
