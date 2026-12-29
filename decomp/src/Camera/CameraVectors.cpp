#include "Camera/CameraWorldToCamera.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void sead::Camera::getUpVectorByMatrix(sead::Vector3f* out)
{
    f32 m = mMatrix.m[1][1];
    f32 m2 = mMatrix.m[1][2];
    out->x = mMatrix.m[1][0];
    out->y = m;
    out->z = m2;
}

void sead::Camera::getLookVectorByMatrix(sead::Vector3f* out)
{
    f32 m = mMatrix.m[2][1];
    f32 m2 = mMatrix.m[2][2];
    out->x = mMatrix.m[2][0];
    out->y = m;
    out->z = m2;
}

void sead::Camera::getRightVectorByMatrix(sead::Vector3f* out)
{
    f32 m = mMatrix.m[0][1];
    f32 m2 = mMatrix.m[0][2];
    out->x = mMatrix.m[0][0];
    out->y = m;
    out->z = m2;
}
