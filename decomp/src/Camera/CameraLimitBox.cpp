#include "Camera/CameraLimitBox.hpp"

#include "Field/MapRoom.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void CameraLimitBox::start()
{

}

void CameraLimitBox::limitLookAround(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition, sead::Vector3f* baseCameraPosition)
{
    limitCamera(offset, cameraPosition, playerPosition);
}

void CameraLimitBox::limitCamera(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition)
{
    sead::Vector3f correction;
    sead::Vector3f localPosition;
    f32 x;
    correction.x = 0.0f;
    correction.y = 0.0f;
    correction.z = 0.0f;
    localPosition.setSub(*cameraPosition, mRoom->mCenter);
    f32 localX = localPosition.x;
    f32 limitX = mMax.x;
    sead::Vector3f* vector3f = &mMax;
    if (!(localX > limitX)) {
        limitX = mMin.x;
        if (!(localX < limitX)) goto L1B;
    }
    correction.x = limitX - localX;
L1B:;
    f32 limitZ = vector3f->z;
    f32 localZ = localPosition.z;
    if (!(localZ > limitZ)) {
        limitZ = mMin.z;
        if (!(localZ < limitZ)) goto L26;
    }
    correction.z = limitZ - localZ;
L26:;
    if (correction.x != 0.0f || correction.y != 0.0f || correction.z != 0.0f) {
        vector3f = offset;
        vector3f->setAdd(*offset, correction);
    }
}
