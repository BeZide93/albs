#include "Math/BoundBox3f.hpp"

#include "Collision/TransformedKclShape.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

SceneCameraParamArray::SceneCameraParamArray()
{
    mParams.mPtrNum = 0;
    mParams.mPtrNumMax = 0;
    mParams.mPtrs = NULL;
    mFree = NULL;
    mWork = NULL;
}

void sead::BoundBox3f::merge(sead::Vector3f* point)
{
    f32 x = mMin.x;
    f32 x2 = point->x;
    if (x > x2) x = x2;
    mMin.x = x;
    f32 y = mMin.y;
    f32 y2 = point->y;
    if (y > y2) y = y2;
    mMin.y = y;
    f32 z = mMin.z;
    f32 z2 = point->z;
    if (z > z2) z = z2;
    mMin.z = z;
    f32 x3 = mMax.x;
    f32 x4 = point->x;
    if (!(x3 > x4)) x3 = x4;
    mMax.x = x3;
    f32 y3 = mMax.y;
    f32 y4 = point->y;
    if (!(y3 > y4)) y3 = y4;
    mMax.y = y3;
    f32 z3 = mMax.z;
    f32 z4 = point->z;
    if (!(z3 > z4)) z3 = z4;
    mMax.z = z3;
}

void sead::BoundBox3f::setAround(sead::Vector3f* center, f32 sizeX, f32 sizeY, f32 sizeZ)
{
    f32 z = center->z;
    f32 x = center->x;
    f32 halfX = sizeX * 0.5f;
    f32 halfY = sizeY * 0.5f;
    f32 halfZ = sizeZ * 0.5f;
    f32 y = center->y;
    mMin.x = x - halfX;
    mMin.y = y - halfY;
    mMin.z = z - halfZ;
    mMax.x = x + halfX;
    mMax.y = y + halfY;
    mMax.z = z + halfZ;
}

void sead::BoundBox3f::set(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1)
{
    if (x0 < x1) {
        mMin.x = x0;
        mMax.x = x1;
    } else {
        mMin.x = x1;
        mMax.x = x0;
    }
    if (y0 < y1) {
        mMin.y = y0;
        mMax.y = y1;
    } else {
        mMin.y = y1;
        mMax.y = y0;
    }
    if (z0 < z1) {
        mMin.z = z0;
        mMax.z = z1;
    } else {
        mMin.z = z1;
        mMax.z = z0;
    }
}
