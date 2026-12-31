#include "Collision/CollisionShapeOrientedBox.hpp"

#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CollisionShapeOrientedBox::updateBounds()
{
    sead::Vector3f negativeHalfSize;
    s32 corners[24];
    sead::Vector3f corner;
    sead::Vector3f halfSize;
    sead::Vector3f negativeSize;
    f32 y;
    f32 z;
    f32 x;
    __aeabi_vec_ctor_nocookie_nodtor(corners, (void*)&constructVector3f, 0xC, 8);
    halfSize.setMul(mSize, 0.5f);
    mMax = halfSize;
    f32 negativeZ = -mSize.z;
    f32 negativeY = -mSize.y;
    negativeSize.x = -mSize.x;
    negativeSize.y = negativeY;
    negativeSize.z = negativeZ;
    negativeHalfSize.setMul(negativeSize, 0.5f);
    y = negativeHalfSize.y;
    z = negativeHalfSize.z;
    mMin.x = negativeHalfSize.x;
    mMin.y = y;
    mMin.z = z;
    field<s32>(corners, 0x0) = bits(mMin.x);
    field<f32>(corners, 0x4) = y;
    field<f32>(corners, 0x8) = z;
    s32 y2 = bits(mMin.y);
    s32 z2 = bits(mMin.z);
    field<s32>(corners, 0xC) = bits(mMax.x);
    field<s32>(corners, 0x10) = y2;
    field<s32>(corners, 0x14) = z2;
    s32 y3 = bits(mMin.y);
    s32 z3 = bits(mMax.z);
    field<s32>(corners, 0x18) = bits(mMax.x);
    field<s32>(corners, 0x1C) = y3;
    field<s32>(corners, 0x20) = z3;
    s32 z4 = bits(mMax.z);
    copy<2>((void*)((s32)corners + 0x24), &mMin);
    field<s32>(corners, 0x2C) = z4;
    s32 y4 = bits(mMax.y);
    s32 z5 = bits(mMin.z);
    field<s32>(corners, 0x30) = bits(mMin.x);
    field<s32>(corners, 0x34) = y4;
    field<s32>(corners, 0x38) = z5;
    s32 x13 = bits(mMax.x);
    s32 y5 = bits(mMax.y);
    field<s32>(corners, 0x44) = bits(mMin.z);
    field<s32>(corners, 0x3C) = x13;
    field<s32>(corners, 0x40) = y5;
    copy<3>((void*)((s32)corners + 0x48), &mMax);
    s32 y6 = bits(mMax.y);
    s32 z6 = bits(mMax.z);
    s32 i = 0;
    field<s32>(corners, 0x54) = bits(mMin.x);
    field<s32>(corners, 0x58) = y6;
    field<s32>(corners, 0x5C) = z6;
    mMin.x = 3.40282347e38f;
    mMin.y = 3.40282347e38f;
    mMin.z = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    mMax.z = -3.40282347e38f;
    do {
        transformVector(&corner, &mRotation, (sead::Vector3f*)((s32)corners + i * 0xC));
        f32 maxX = corner.x;
        f32 minX = mMin.x;
        i++;
        f32 minY = mMin.y;
        if (minX > maxX) minX = maxX;
        mMin.x = minX;
        f32 cornerY = corner.y;
        if (minY > cornerY) minY = cornerY;
        f32 minZ = mMin.z;
        mMin.y = minY;
        f32 cornerZ = corner.z;
        if (minZ > cornerZ) minZ = cornerZ;
        f32 prevMaxX = mMax.x;
        mMin.z = minZ;
        if (prevMaxX > maxX) maxX = prevMaxX;
        f32 prevMaxY = mMax.y;
        mMax.x = maxX;
        f32 maxY = corner.y;
        if (prevMaxY > maxY) maxY = prevMaxY;
        f32 maxZ = mMax.z;
        mMax.y = maxY;
        f32 otherZ = corner.z;
        if (!(maxZ > otherZ)) maxZ = otherZ;
        mMax.z = maxZ;
    } while (i < 8);
    f32 centerX = mPosition.x;
    f32 centerY = mPosition.y;
    f32 centerZ = mPosition.z;
    f32 worldMaxZ = mMax.z + centerZ;
    f32 worldMinX = mMin.x + centerX;
    f32 worldMinY = mMin.y + centerY;
    f32 worldMaxX = mMax.x + centerX;
    f32 worldMaxY = mMax.y + centerY;
    mMin.z += centerZ;
    mMax.x = worldMaxX;
    mMax.y = worldMaxY;
    mMax.z = worldMaxZ;
    mMin.x = worldMinX;
    mMin.y = worldMinY;
}
