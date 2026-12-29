#include "Camera/RequestedCameraParts.hpp"

#include "Actor/Player/PlayerMgrCameraInfo.hpp"
#include "Camera/CameraController.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraStackView.hpp"
#include "Camera/RequestedCamera.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void RequestedCamera::resume()
{
    CameraController::resume();
}

void RequestedCamera::end()
{
    CameraController::end();
}

void RequestedCamera::startRoomScroll(sead::Vector3f* outAt, s32* outAngleY)
{

}

void RequestedCamera::calc(CameraView* view, PlayerCameraInfo* player)
{
    sead::Vector3f offset;
    f32 x = mParam.mAtOffset.x;
    f32 y = mParam.mAtOffset.y;
    f32 z = mParam.mAtOffset.z;
    view->mFovy = mParam.mFovy;
    offset.x = x;
    offset.y = y;
    offset.z = z;
    rotateY(&offset, mAngleY);
    view->mAt.setAdd(mTarget, offset);
    calcViewPosition(&view->mPosition, &view->mAt, mAngleX, mAngleY, mParam.mDistance);
    CameraController::calc(view, player);
}

RequestedCamera::RequestedCamera(s32* id, sead::Vector3f* target, CameraParam* param, f32 distance, f32 addDistance, f32* levelDistance, s32 addAngleX)
    : CameraController(id)
{
    mTarget = *target;
    s32 isRelative = field<s32>(param, 0x18);
    f32 x = param->mAtOffset.x;
    f32 angleX = flt(param->mAngleX);
    f32 angleY = flt(param->mAngleY);
    f32 distance2 = param->mDistance;
    f32 levelDistance2 = param->mStereoParam.mLevelDistance;
    f32 factor = param->mStereoParam.mFactor;
    mParam.mFovy = param->mFovy;
    (f32&)mParam.mAngleX = angleX;
    (f32&)mParam.mAngleY = angleY;
    mParam.mDistance = distance2;
    mParam.mStereoParam.mLevelDistance = levelDistance2;
    mParam.mStereoParam.mFactor = factor;
    field<s32>(this, 0x44) = isRelative;
    mParam.mAtOffset.x = x;
    copy<3>(&mParam.mAtOffset.y, &param->mAtOffset.y);
    mBaseDistance = distance + addDistance;
    mBaseLevelDistance = *levelDistance;
    mParam.mDistance = distance2 + addDistance;
    if (isRelative != 0) {
        f32 distanceNow = distance2 + addDistance + distance;
        mParam.mDistance = distanceNow;
        if (distanceNow <= 1.0f) distanceNow = 1.0f;
        mParam.mDistance = distanceNow;
        f32 levelDistanceNow = levelDistance2 + *levelDistance;
        mParam.mStereoParam.mLevelDistance = levelDistanceNow;
        if (levelDistanceNow <= 1.0f) levelDistanceNow = 1.0f;
        mParam.mStereoParam.mLevelDistance = levelDistanceNow;
        *levelDistance = levelDistanceNow;
        field<s32>(this, 0x44) = 0;
    }
    s32 angleXNow = mParam.mAngleX + addAngleX;
    mAngleX = angleXNow;
    if (addAngleX != 0) {
        s32 angleXMin = (0x3FEDCBC0 >> 0x1E) + (s32)(s32)0xC0123440;
        if (angleXNow > 0x3FEDCBC0) {
            mAngleX = 0x3FEDCBC0;
        } else if (angleXMin > angleXNow) {
            mAngleX = angleXMin;
        }
    }
    mAngleY = mParam.mAngleY;
}
