#include "Camera/MainCameraParam.hpp"

#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MainCamera::getParam(CameraParam* out)
{
    out->mFovy = mFovy;
    out->mAngleX = mAngleX;
    out->mAngleY = mAngleY;
    out->mDistance = mDistance;
    f32 factor = mStereoParam.mFactor;
    out->mStereoParam.mLevelDistance = mStereoParam.mLevelDistance;
    out->mStereoParam.mFactor = factor;
    field<s32>(out, 0x18) = 0;
    out->mAtOffset.x = 0.0f;
    out->mAtOffset.y = 0.0f;
    out->mAtOffset.z = 0.0f;
    out->mStartFrames = 0;
    out->mEndFrames = 0;
}

// How far the position is from the line of sight, squared.
f32 getViewDistanceSq(MainCamera* camera, sead::Vector3f* position)
{
    sead::Vector3f viewPosition;
    f32 x;
    transformPoint(&viewPosition, &camera->mLookAtCamera.mMatrix, position);
    f32 x5 = viewPosition.x;
    f32 y = viewPosition.y;
    return x5 * x5 + y * y;
}
