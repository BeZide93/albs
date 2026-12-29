#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

sead::LookAtCamera::LookAtCamera(sead::Vector3f* position, sead::Vector3f* at, sead::Vector3f* up)
{
    nn::math::MTX34Copy(&mMatrix, &sIdentityMatrix);
    mPosition = *position;
    mAt = *at;
    mUp = *up;
    mUp.normalize();
}

void sead::LookAtCamera::doUpdateMatrix(sead::Matrix34f* matrix)
{
    sead::Vector3f backward;
    sead::Vector3f up;
    sead::Vector3f right;
    f32 x;
    f32 y;
    f32 z;
    if (mPosition.x == mAt.x && mPosition.y == mAt.y && mPosition.z == mAt.z) return;
    backward = mPosition;
    backward.setSub(backward, mAt);
    backward.normalize();
    crossProduct(&right, &mUp, &backward);
    right.normalize();
    crossProduct(&up, &backward, &right);
    f32 x21 = mPosition.x;
    f32 x22 = right.x;
    y = mPosition.y;
    z = mPosition.z;
    f32 rightOffset = -(x22 * x21 + right.y * y + right.z * z);
    f32 upOffset = -(up.z * z + (up.x * x21 + up.y * y));
    f32 x25 = backward.x;
    f32 y2 = backward.y;
    f32 z2 = backward.z;
    matrix->m[0][0] = x22;
    matrix->m[0][1] = right.y;
    matrix->m[0][2] = right.z;
    matrix->m[0][3] = rightOffset;
    matrix->m[1][0] = up.x;
    matrix->m[1][1] = up.y;
    matrix->m[1][2] = up.z;
    matrix->m[1][3] = upOffset;
    matrix->m[2][0] = backward.x;
    matrix->m[2][1] = backward.y;
    matrix->m[2][2] = backward.z;
    matrix->m[2][3] = -(z2 * z + (x25 * x21 + y2 * y));
}
