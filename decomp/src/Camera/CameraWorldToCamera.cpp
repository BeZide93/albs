#include "Camera/CameraWorldToCamera.hpp"

#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"

sead::Vector3f* sead::Camera::worldPosToCameraPos(sead::Vector3f* out, sead::Vector3f* position)
{
    transformPoint(out, &mMatrix, position);
    return out;
}
