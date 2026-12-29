#include "Actor/Player/PlayerMgrCameraInfo.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/SceneCameraParam.hpp"
#include "Field/IsInField.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void MainCamera::calc(PlayerCameraInfo* player)
{
    SceneCameraParam* sceneParam;
    s32 sceneParamRequest = mSceneParamRequest;
    if (sceneParamRequest != 0) {
        if ((sceneParamRequest & 2) == 0) {
            if ((sceneParamRequest & 1) == 0) goto L15;
            sceneParam = mSceneParam;
        } else {
            SceneCameraParamMgr* sSceneCameraParamMgr2 = sSceneCameraParamMgr;
            if (isInField()) {
                sceneParam = &sSceneCameraParamMgr2->mFlatApplField;
            } else {
                sceneParam = &sSceneCameraParamMgr2->mFlatAppl;
            }
        }
        mTargetLevelDistance = sceneParam->mLevelDistance;
        mTargetStereoParam.mFactor = sceneParam->mStereoFactor;
    L15:;
        mSceneParamRequest = 0;
        mLevelDistanceFrames = 1;
    }
    s32 levelDistanceFrames = mLevelDistanceFrames;
    s32 v = levelDistanceFrames - 1;
    mLevelDistanceFrames = v;
    if (levelDistanceFrames < 1) {
        mLevelDistanceFrames = 0;
    } else {
        if (v <= 1) v = 1;
        f32 levelDistance = mTargetStereoParam.mLevelDistance;
        mTargetStereoParam.mLevelDistance = levelDistance + (mTargetLevelDistance - levelDistance) * (1.0f / (f32)v);
    }
    CameraBase::calc(player);
    sWorldRenderer->setNear(mProjection.mNear);
    sWorldRenderer->setFar(5000.0f);
    sWorldRenderer->setProjection(&mProjection);
    sWorldRenderer->setLookAtCamera(&mLookAtCamera);
}
