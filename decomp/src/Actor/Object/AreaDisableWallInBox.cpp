#include "Actor/Object/AreaDisableWallIn.hpp"
#include "Types.hpp"

void AreaDisableWallIn::calcBox()
{
    f32 x = mStartScale.x;
    f32 z = mStartScale.z;
    f32 y = mStartScale.y;
    f32 halfWidth = x * 0.5f;
    f32 x3 = -(x * 0.5f);
    f32 halfDepth = z * 0.5f;
    f32 x5 = -(z * 0.5f);
    if (halfWidth < x3) {
        mBox.mMin.x = halfWidth;
        mBox.mMax.x = x3;
    } else {
        mBox.mMin.x = x3;
        mBox.mMax.x = halfWidth;
    }
    if (y < 0.0f) {
        mBox.mMin.y = y;
        mBox.mMax.y = 0.0f;
    } else {
        mBox.mMin.y = 0.0f;
        mBox.mMax.y = y;
    }
    if (halfDepth < x5) {
        mBox.mMin.z = halfDepth;
        mBox.mMax.z = x5;
    } else {
        mBox.mMin.z = x5;
        mBox.mMax.z = halfDepth;
    }
    f32 x6 = mPosition.x;
    f32 y2 = mPosition.y;
    f32 z2 = mPosition.z;
    mBox.mMin.x += x6;
    mBox.mMin.y += y2;
    mBox.mMin.z += z2;
    mBox.mMax.x += x6;
    mBox.mMax.y += y2;
    mBox.mMax.z += z2;
}
