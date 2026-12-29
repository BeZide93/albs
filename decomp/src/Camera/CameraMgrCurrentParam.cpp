#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CameraMgr::getCurrentParam(CameraParam* param)
{
    param->mFovy = mCamera->mProjection.mAngle * 57.295776f;
    param->mAngleX = mCamera->mAngleX;
    param->mAngleY = mCamera->mAngleY;
    param->mDistance = mCamera->mDistance;
    MainCamera* camera = mCamera;
    f32 factor = camera->mStereoParam.mFactor;
    param->mStereoParam.mLevelDistance = camera->mStereoParam.mLevelDistance;
    param->mStereoParam.mFactor = factor;
    field<s32>(param, 0x18) = 0;
}
