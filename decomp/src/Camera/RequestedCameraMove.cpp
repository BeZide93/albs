#include "Camera/CameraParam.hpp"
#include "Camera/RequestedCamera.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void RequestedCamera::updateMove(sead::Vector3f* target, CameraParam* param)
{
    mTarget.x = target->x;
    mTarget.y = target->y;
    mTarget.z = target->z;
    mParam.mFovy = param->mFovy;
    mParam.mAngleX = param->mAngleX;
    mParam.mAngleY = param->mAngleY;
    mParam.mDistance = param->mDistance;
    f32 factor = param->mStereoParam.mFactor;
    f32 isRelative = field<f32>(param, 0x18);
    mParam.mStereoParam.mLevelDistance = param->mStereoParam.mLevelDistance;
    mParam.mStereoParam.mFactor = factor;
    field<f32>(this, 0x44) = isRelative;
    mParam.mAtOffset = param->mAtOffset;
    mParam.mStartFrames = param->mStartFrames;
    mParam.mEndFrames = param->mEndFrames;
    if (field<s32>(this, 0x44) != 0) {
        f32 newDistance = mParam.mDistance + mBaseDistance;
        mParam.mDistance = newDistance;
        f32 levelDistance = mParam.mStereoParam.mLevelDistance;
        if (newDistance <= 1.0f) newDistance = 1.0f;
        f32 baseLevelDistance = mBaseLevelDistance;
        mParam.mDistance = newDistance;
        f32 newLevelDistance = levelDistance + baseLevelDistance;
        mParam.mStereoParam.mLevelDistance = newLevelDistance;
        if (newLevelDistance <= 1.0f) newLevelDistance = 1.0f;
        mParam.mStereoParam.mLevelDistance = newLevelDistance;
        field<s32>(this, 0x44) = 0;
    }
    copy<2>(&mAngleX, &mParam.mAngleX);
}
