#include "Camera/CameraLimitPolygon.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Camera/CameraLimitWall.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShapePlane.hpp"
#include "Collision/SweepQuery.hpp"
#include "Field/MapRoom.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006F0E74[];
extern s32 data_0070897C;
extern s32 data_00708980;
extern f32 data_0073069C;
extern f32 data_007306A0;
extern f32 data_007306A4;
extern f32 data_007306A8;
extern f32 data_007306AC;
extern f32 data_007306B0;
extern f32 data_007306B4;
extern f32 data_007306B8;
extern f32 data_007306BC;
extern f32 data_007306C0;
extern f32 data_007306C4;
extern f32 data_007306C8;

void CameraLimitPolygon::limitCamera(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition)
{
    sead::Vector3f scaledPush;
    sead::Vector3f crossSum;
    sead::Vector3f pushSum;
    sead::Vector3f crossStepBack;
    sead::Vector3f wallPush;
    sead::Vector3f crossStep;
    sead::Vector3f pushMin;
    sead::Vector3f pushMax;
    sead::Vector3f crossStepCopy;
    sead::Vector3f pushFurther;
    sead::Vector3f crossMin;
    sead::Vector3f crossMax;
    sead::Vector3f crossPush;
    sead::Vector3f totalPush;
    sead::Vector3f fromPoint;
    f32 push;
    f32 x22;
    f32 x23;
    f32 y2;
    f32 z2;
    f32 y3;
    f32 z3;
    f32 x24;
    f32 y4;
    f32 z4;
    f32 y;
    f32 z;
    s32 isBesideWall;
    if ((data_0070897C & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070897C) != 0) {
        data_0073069C = 0.0f;
        data_007306A8 = 0.0f;
        data_007306A0 = 0.0f;
        data_007306AC = 0.0f;
        data_007306A4 = 0.0f;
        data_007306B0 = 0.0f;
    }
    s32 isPushed = 0;
    s32 isCrossed = isPushed;
    s32 i = isPushed;
    f32 x = data_0073069C;
    f32 x2 = data_007306A0;
    f32 x3 = data_007306A4;
    f32 x4 = data_007306A8;
    f32 x5 = data_007306AC;
    f32 x6 = data_007306B0;
    pushMin.x = x;
    pushMin.y = x2;
    pushMin.z = x3;
    pushMax.x = x4;
    pushMax.y = x5;
    pushMax.z = x6;
    crossMin.x = x;
    crossMin.y = x2;
    crossMin.z = x3;
    crossMax.x = x4;
    crossMax.y = x5;
    crossMax.z = x6;
    s32 wallNum = mWallNum;
    if (wallNum > 0) {
        do {
            CameraLimitWall* wall = (u32)wallNum <= (u32)i ? mWalls : &mWalls[i];
            RailPoint* point = wall->mPoint;
            f32 depth = point->mFloatArgs[0];
            f32 frontDistance = wall->mNormal.x * cameraPosition->x + wall->mNormal.y * cameraPosition->y + wall->mNormal.z * cameraPosition->z - wall->mDistance;
            if (!mKeepsCameraOut) {
                if (frontDistance >= 0.0f) goto LA1;
                push = -frontDistance;
            } else {
                f32 pushDepth = 0.1f - frontDistance;
                if (pushDepth <= 0.0f || pushDepth >= depth) goto LA1;
                fromPoint.setSub(*cameraPosition, point->mPosition);
                f32 along = wall->mDirection.x * fromPoint.x + wall->mDirection.y * fromPoint.y + wall->mDirection.z * fromPoint.z;
                if (along <= -0.1f) goto LA1;
                f32 length = wall->mLength;
                if (along >= length + 0.1f) goto LA1;
                if (along >= 0.0f && length >= along) {
                    isBesideWall = 1;
                } else {
                    isBesideWall = 0;
                    f32 pastEnd = along <= 0.0f ? -along : along - length;
                    f32 frontDistanceAbs = frontDistance;
                    if (!(frontDistance > 0.0f)) frontDistanceAbs = -frontDistanceAbs;
                    if (pastEnd > frontDistanceAbs) goto LA1;
                    f32 roundedSq = 0.010000001f - pastEnd * pastEnd;
                    if (frontDistanceAbs * frontDistanceAbs > roundedSq) goto LA1;
                    pushDepth = __builtin_sqrtf(roundedSq) - frontDistance;
                }
                if (!mIsFirst && (isBesideWall == 0 || 0.0f > frontDistance)) {
                    f32 x18 = wall->mNormal.x;
                    y = wall->mNormal.y;
                    z = wall->mNormal.z;
                    f32 distance = wall->mDistance;
                    if (x18 * mPrevCameraPosition.x + y * mPrevCameraPosition.y + z * mPrevCameraPosition.z - distance < 0.0f) {
                        f32 crossDepth = x18 * cameraPosition->x + y * cameraPosition->y + z * cameraPosition->z - distance;
                        if (!(crossDepth < 0.0f)) goto LA1;
                        isCrossed = 1;
                        crossStep.setMul(wall->mNormal, crossDepth);
                        crossStepCopy = crossStep;
                        crossStepBack.setMul(crossStepCopy, -1.0f);
                        f32 x32 = crossStepBack.x;
                        f32 x33 = crossMin.x;
                        f32 y5 = crossStepBack.y;
                        f32 z5 = crossStepBack.z;
                        if (x33 > x32) x33 = x32;
                        crossMin.x = x33;
                        f32 y6 = crossMin.y;
                        if (y6 > y5) y6 = y5;
                        crossMin.y = y6;
                        f32 z6 = crossMin.z;
                        if (z6 > z5) z6 = z5;
                        crossMin.z = z6;
                        f32 x34 = crossMax.x;
                        if (x34 > x32) x32 = x34;
                        crossMax.x = x32;
                        f32 y7 = crossMax.y;
                        if (y7 > y5) y5 = y7;
                        crossMax.y = y5;
                        f32 z7 = crossMax.z;
                        if (z7 > z5) z5 = z7;
                        crossMax.z = z5;
                        goto LA1;
                    }
                }
                if (pushDepth <= 0.1f) goto LA1;
                push = pushDepth - 0.1f;
            }
            wallPush.setMul(wall->mNormal, push);
            x22 = wallPush.x;
            x23 = pushMin.x;
            y2 = wallPush.y;
            z2 = wallPush.z;
            isPushed = 1;
            if (x23 > x22) x23 = x22;
            pushMin.x = x23;
            y3 = pushMin.y;
            if (y3 > y2) y3 = y2;
            pushMin.y = y3;
            z3 = pushMin.z;
            if (z3 > z2) z3 = z2;
            pushMin.z = z3;
            x24 = pushMax.x;
            if (x24 > x22) x22 = x24;
            pushMax.x = x22;
            y4 = pushMax.y;
            if (y4 > y2) y2 = y4;
            pushMax.y = y2;
            z4 = pushMax.z;
            if (z4 > z2) z2 = z4;
            pushMax.z = z2;
        LA1:;
            wallNum = mWallNum;
            i++;
        } while (wallNum > i);
    }
    sead::Vector3f* isFirst = (sead::Vector3f*)mIsFirst;
    if (isFirst) {
        isFirst = NULL;
        mPrevCameraPosition.x = cameraPosition->x;
        mPrevCameraPosition.y = cameraPosition->y;
        mPrevCameraPosition.z = cameraPosition->z;
        mIsFirst = (s32)isFirst;
    }
    if (isPushed == 0) {
        mPrevCameraPosition.x = cameraPosition->x;
        mPrevCameraPosition.y = cameraPosition->y;
        mPrevCameraPosition.z = cameraPosition->z;
        if (isCrossed == 0) return;
    }
    pushSum.setAdd(pushMax, pushMin);
    totalPush = pushSum;
    if (isCrossed != 0) {
        crossPush.setAdd(crossMax, crossMin);
        crossSum = crossPush;
        totalPush.setAdd(totalPush, crossSum);
    }
    offset->setAdd(*offset, totalPush);
    scaledPush.setMul(totalPush, 1.1f);
    pushFurther = scaledPush;
    isFirst = &mPrevCameraPosition;
    isFirst->setAdd(*cameraPosition, pushFurther);
}

void CameraLimitPolygon::start()
{
    mIsFirst = true;
    mPrevCameraPosition.x = 0.0f;
    mPrevCameraPosition.y = 0.0f;
    mPrevCameraPosition.z = 0.0f;
}

void CameraLimitPolygon::limitLookAround(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition, sead::Vector3f* baseCameraPosition)
{
    s32 b1d8[93];
    s32 angleToWall;
    f32 y;
    f32 z;
    offset->x = 0.0f;
    offset->y = 0.0f;
    offset->z = 0.0f;
    if ((data_00708980 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00708980) != 0) {
        data_007306B4 = 0.0f;
        data_007306C0 = 0.0f;
        data_007306B8 = 0.0f;
        data_007306C4 = 0.0f;
        data_007306BC = 0.0f;
        data_007306C8 = 0.0f;
    }
    f32 limitSq = -1.0f;
    f32 hitLimitSq = limitSq;
    ((sead::Vector3f*)b1d8)->setSub(*cameraPosition, *baseCameraPosition);
    f32 x7 = field<f32>(b1d8, 0x0);
    f32 x8 = field<f32>(b1d8, 0x4);
    f32 x9 = field<f32>(b1d8, 0x8);
    copy<3>((void*)((s32)b1d8 + 0xD0), cameraPosition);
    field<s32>(b1d8, 0xDC) = field<s32>(b1d8, 0x0);
    field<f32>(b1d8, 0xE0) = x8;
    field<f32>(b1d8, 0xE4) = x9;
    f32 lookLengthSq = x7 * x7 + x8 * x8 + x9 * x9;
    ((sead::Vector3f*)((s32)b1d8 + 0xDC))->normalize();
    s32 v = field<s32>(b1d8, 0xD0);
    s32 v2 = field<s32>(b1d8, 0xD4);
    s32 v4 = field<s32>(b1d8, 0xD8);
    s32 v5 = field<s32>(b1d8, 0xDC);
    s32 v6 = field<s32>(b1d8, 0xE0);
    s32 v3 = field<s32>(b1d8, 0xE4);
    field<s32>(b1d8, 0x138) = (s32)data_006F0FAC;
    field<s32>(b1d8, 0x13C) = v;
    field<s32>(b1d8, 0x140) = v2;
    field<s32>(b1d8, 0x144) = v4;
    field<s32>(b1d8, 0x148) = v5;
    field<s32>(b1d8, 0x14C) = v6;
    field<s32>(b1d8, 0x150) = v3;
    bool keepsCameraOut = mKeepsCameraOut;
    field<s32>(b1d8, 0x134) = 0;
    field<s32>(b1d8, 0x158) = 1;
    if (keepsCameraOut) {
        s32 i = 0;
        if (mWallNum > 0) {
            for (;;) {
                sead::Vector3f* normal = &((u32)mWallNum > (u32)i ? &mWalls[i] : mWalls)->mNormal;
                f32 x15 = normal->x;
                y = normal->y;
                z = normal->z;
                f32 x16 = field<f32>(normal, 0xC);
                field<u16>(b1d8, 0x18) = 0;
                if (x15 * baseCameraPosition->x + y * baseCameraPosition->y + z * baseCameraPosition->z - x16 > 0.0001f) break;
                i++;
                if (mWallNum <= i) goto L67;
            }
            field<s32>(b1d8, 0x158) = 0;
        }
    }
L67:;
    s32 j = 0;
    if (mWallNum > 0) {
        field<s32>(b1d8, 0x164) = (s32)data_006F0F80;
        do {
            f32 x17 = -1.0f;
            s32 isHit = 0;
            CameraLimitWall* walls = mWalls;
            if ((u32)mWallNum > (u32)j) walls = &walls[j];
            sead::Vector3f* wallNormal = &walls->mNormal;
            f32 x18 = wallNormal->x;
            f32 y2 = wallNormal->y;
            f32 z2 = wallNormal->z;
            f32 x19 = field<f32>(wallNormal, 0xC);
            f32 depth = walls->mPoint->mFloatArgs[0];
            field<f32>(b1d8, 0x14) = 0.0f;
            field<f32>(b1d8, 0x18) = 0.0f;
            field<f32>(b1d8, 0x1C) = 0.0f;
            field<f32>(b1d8, 0x20) = 0.0f;
            field<f32>(b1d8, 0x24) = 0.0f;
            field<f32>(b1d8, 0x28) = 0.0f;
            field<f32>(b1d8, 0x2C) = 0.0f;
            field<f32>(b1d8, 0x30) = 0.0f;
            field<f32>(b1d8, 0x34) = 0.0f;
            field<f32>(b1d8, 0x68) = x18;
            field<f32>(b1d8, 0x6C) = y2;
            field<f32>(b1d8, 0x70) = z2;
            field<f32>(b1d8, 0x74) = x19;
            field<u16>(b1d8, 0xC) = 0;
            field<s32>(b1d8, 0xC) = 0;
            u16 v8 = field<u16>(b1d8, 0xC);
            field<s32>(b1d8, 0x3C) = 0;
            field<u8>(b1d8, 0x40) = 0;
            field<u16>(b1d8, 0x38) = v8;
            field<f32>(b1d8, 0x44) = 3.40282347e38f;
            field<f32>(b1d8, 0x48) = 3.40282347e38f;
            field<f32>(b1d8, 0x4C) = 3.40282347e38f;
            field<f32>(b1d8, 0x50) = -3.40282347e38f;
            field<f32>(b1d8, 0x54) = -3.40282347e38f;
            field<f32>(b1d8, 0x58) = -3.40282347e38f;
            field<s32>(b1d8, 0x60) = 0;
            field<s32>(b1d8, 0x5C) = 0;
            field<u16>(b1d8, 0x64) = 5;
            field<s32>(b1d8, 0x10) = (s32)data_006F0E74;
            f32 x20 = wallNormal->x;
            f32 y3 = wallNormal->y;
            f32 z3 = wallNormal->z;
            f32 x21 = x20 * cameraPosition->x + y3 * cameraPosition->y + z3 * cameraPosition->z - field<f32>(wallNormal, 0xC);
            if (!mKeepsCameraOut) {
                if (!(x21 >= 0.0f)) {
                    field<s32>(b1d8, 0x134) = 1;
                    field<s32>(b1d8, 0xE8) = field<s32>(b1d8, 0x164);
                    field<f32>(b1d8, 0x104) = 0.0f;
                    field<u16>(b1d8, 0xC) = 0x1F;
                    field<s32>(b1d8, 0xC) = 0x1F;
                    field<u16>(b1d8, 0x108) = field<u16>(b1d8, 0xC);
                    field<s32>(b1d8, 0x11C) = 0;
                    field<s32>(b1d8, 0x10C) = 0;
                    field<s32>(b1d8, 0x118) = 0;
                    field<s32>(b1d8, 0x110) = 0;
                    field<u8>(b1d8, 0x120) = 0;
                    field<s32>(b1d8, 0x90) = (s32)b1d8 + 16;
                    field<s32>(b1d8, 0x78) = (s32)b1d8 + 0xE8;
                    ((sead::Vector3f*)((s32)b1d8 + 0xA4))->setMul(*(sead::Vector3f*)((s32)b1d8 + 0x148), 5000.0f);
                    copy<3>((void*)((s32)b1d8 + 128), (void*)((s32)b1d8 + 0xA4));
                    ((sead::Vector3f*)((s32)b1d8 + 0xA4))->setSub(*(sead::Vector3f*)((s32)b1d8 + 0x13C), *(sead::Vector3f*)((s32)b1d8 + 128));
                    copy<3>((void*)((s32)b1d8 + 0x98), (void*)((s32)b1d8 + 0xA4));
                    bool v9 = checkRayPlane((CollisionShapePlane*)field<s32>(b1d8, 0x90), (sead::Vector3f*)((s32)b1d8 + 0x98), (sead::Vector3f*)((s32)b1d8 + 0x148), (ContactInfo*)field<s32>(b1d8, 0x78), 10000.0f);
                    if (v9) {
                        ((sead::Vector3f*)((s32)b1d8 + 0x84))->setSub(*(sead::Vector3f*)((s32)b1d8 + 0xF8), *baseCameraPosition);
                        f32 x37 = field<f32>(b1d8, 0x84);
                        f32 x38 = field<f32>(b1d8, 0x88);
                        f32 x39 = field<f32>(b1d8, 0x8C);
                        if (!(x37 * field<f32>(b1d8, 0x0) + x38 * field<f32>(b1d8, 0x4) + x39 * field<f32>(b1d8, 0x8) >= 0.0f)) return;
                        x17 = x37 * x37 + x38 * x38 + x39 * x39;
                    }
                }
            } else {
                f32 x40 = field<f32>(b1d8, 0x4);
                f32 x41 = field<f32>(b1d8, 0x8);
                f32 x42 = field<f32>(b1d8, 0x0) * x20;
                field<s32>(b1d8, 0x80) = field<s32>(b1d8, 0x164);
                field<f32>(b1d8, 0x9C) = 0.0f;
                field<u16>(b1d8, 0xC) = 0x1F;
                field<s32>(b1d8, 0xC) = 0x1F;
                u16 v11 = field<u16>(b1d8, 0xC);
                field<s32>(b1d8, 0xA4) = 0;
                field<u8>(b1d8, 0xB8) = 0;
                field<u16>(b1d8, 0xA0) = v11;
                field<s32>(b1d8, 0xB4) = 0;
                field<s32>(b1d8, 0xA8) = 0;
                field<s32>(b1d8, 0xB0) = 0;
                field<s32>(b1d8, 0xC) = (s32)b1d8 + 16;
                field<s32>(b1d8, 0xF4) = (s32)b1d8 + 0x13C;
                f32 x43 = x42 + x40 * y3 + x41 * z3;
                field<s32>(b1d8, 0x78) = (s32)b1d8 + 128;
                ((sead::Vector3f*)((s32)b1d8 + 0x124))->setMul(*(sead::Vector3f*)((s32)b1d8 + 0x148), 5000.0f);
                copy<3>((void*)((s32)b1d8 + 0xE8), (void*)((s32)b1d8 + 0x124));
                ((sead::Vector3f*)((s32)b1d8 + 0x124))->setSub(*(sead::Vector3f*)field<s32>(b1d8, 0xF4), *(sead::Vector3f*)((s32)b1d8 + 0xE8));
                copy<3>((void*)((s32)b1d8 + 0x118), (void*)((s32)b1d8 + 0x124));
                checkRayPlane((CollisionShapePlane*)field<s32>(b1d8, 0xC), (sead::Vector3f*)((s32)b1d8 + 0x118), (sead::Vector3f*)((s32)b1d8 + 0x148), (ContactInfo*)field<s32>(b1d8, 0x78), 10000.0f);
                ((sead::Vector3f*)((s32)b1d8 + 0x100))->setSub(*(sead::Vector3f*)((s32)b1d8 + 0x90), *baseCameraPosition);
                f32 x59 = wallNormal->x;
                f32 y4 = wallNormal->y;
                f32 z4 = wallNormal->z;
                f32 x60 = field<f32>(b1d8, 0x100);
                f32 x61 = field<f32>(b1d8, 0x104);
                f32 x62 = field<f32>(b1d8, 0x108);
                f32 x63 = x60 * x60 + x61 * x61 + x62 * x62;
                f32 x64 = x60 * x59 + x61 * y4 + x62 * z4;
                if (x43 < -0.0001f || x43 > 0.0001f || x64 < -0.0001f || x64 > 0.0001f) {
                    if (!(x43 > 0.0f)) {
                        if (!(0.0f > x64)) {
                            if (field<s32>(b1d8, 0x158) == 0) goto L1EB;
                            f32 x65 = field<f32>(b1d8, 0x0) * x59 + field<f32>(b1d8, 0x4) * y4 + field<f32>(b1d8, 0x8) * z4;
                            crossProduct((sead::Vector3f*)((s32)b1d8 + 0xEC), (sead::Vector3f*)b1d8, wallNormal);
                            f32 x70 = field<f32>(b1d8, 0xEC);
                            f32 x71 = field<f32>(b1d8, 0xF0);
                            f32 x72 = field<f32>(b1d8, 0xF4);
                            f32 x73 = __builtin_sqrtf(x70 * x70 + x71 * x71 + x72 * x72);
                            if (x65 == 0.0f && x73 == 0.0f) {
                                angleToWall = 0;
                            } else if (!(x65 >= 0.0f)) {
                                if (!(x73 >= 0.0f)) {
                                    if (!(x65 <= x73)) {
                                        angleToWall = (s32)(s32)0xC0000000 - atanTable(x65 / x73);
                                    } else {
                                        angleToWall = atanTable(x73 / x65) + (s32)(s32)0x80000000;
                                    }
                                } else if (!(-x65 >= x73)) {
                                    angleToWall = atanTable(-x65 / x73) + 0x40000000;
                                } else {
                                    angleToWall = (s32)(s32)0x80000000 - atanTable(x73 / -x65);
                                }
                            } else if (!(x73 >= 0.0f)) {
                                if (!(x65 >= -x73)) {
                                    angleToWall = atanTable(x65 / -x73) + (s32)(s32)0xC0000000;
                                } else {
                                    angleToWall = -atanTable(-x73 / x65);
                                }
                            } else if (!(x65 >= x73)) {
                                angleToWall = 0x40000000 - atanTable(x65 / x73);
                            } else {
                                angleToWall = atanTable(x73 / x65);
                            }
                            f32 x98 = field<f32>(b1d8, 0x68) * baseCameraPosition->x + field<f32>(b1d8, 0x6C) * baseCameraPosition->y + field<f32>(b1d8, 0x70) * baseCameraPosition->z - field<f32>(b1d8, 0x74);
                            if (!(x98 > 0.0f)) x98 = -x98;
                            f32 x99 = x98;
                            if ((u32)angleToWall <= 0x55555555) {
                                if (x99 >= 2.5f) goto L1EB;
                            } else if (x99 < 2.5f) {
                                return;
                            }
                        } else if (!(x63 > lookLengthSq)) {
                            x17 = x63;
                            isHit = 1;
                            field<s32>(b1d8, 0x134) = isHit;
                            goto L1EB;
                        }
                    } else if (!(x64 < 0.0f) && !(x63 < lookLengthSq)) {
                        f32 x100 = field<f32>(b1d8, 0x68) * baseCameraPosition->x + field<f32>(b1d8, 0x6C) * baseCameraPosition->y + field<f32>(b1d8, 0x70) * baseCameraPosition->z - field<f32>(b1d8, 0x74);
                        if (!(x100 > 0.0f)) x100 = -x100;
                        if (!(x100 < depth)) goto L1EB;
                    }
                } else {
                    f32 x101 = field<f32>(b1d8, 0x68) * baseCameraPosition->x + field<f32>(b1d8, 0x6C) * baseCameraPosition->y + field<f32>(b1d8, 0x70) * baseCameraPosition->z - field<f32>(b1d8, 0x74);
                    if (!(x101 > 0.0f)) x101 = -x101;
                    if (!(x101 < depth)) goto L1EB;
                }
                x17 = lookLengthSq;
                field<s32>(b1d8, 0x134) = 1;
            }
        L1EB:;
            if (x17 >= 0.0f && (limitSq < 0.0f || limitSq > x17)) limitSq = x17;
            if (isHit != 0 && 0.0f <= x17 && (hitLimitSq < 0.0f || x17 > hitLimitSq)) hitLimitSq = x17;
            j++;
        } while (mWallNum > j);
        if (field<s32>(b1d8, 0x134) != 0) {
            if (mKeepsCameraOut && 0.0f <= hitLimitSq && limitSq < lookLengthSq) limitSq = hitLimitSq;
            if (limitSq < 0.0f) return;
            f32 x102 = field<f32>(b1d8, 0x0);
            f32 x103 = field<f32>(b1d8, 0x4);
            f32 x104 = field<f32>(b1d8, 0x8);
            f32 limit = __builtin_sqrtf(limitSq);
            f32 lookLength = __builtin_sqrtf(x102 * x102 + x103 * x103 + x104 * x104);
            if (lookLength > 0.0f) {
                f32 scale = limit / lookLength;
                field<f32>(b1d8, 0x0) = x102 * scale;
                field<f32>(b1d8, 0x4) = x103 * scale;
                field<f32>(b1d8, 0x8) = x104 * scale;
            }
        }
    }
    offset->setAdd(*offset, *(sead::Vector3f*)b1d8);
}

CameraLimitPolygon::CameraLimitPolygon(MapRoom* room, sead::PtrArrayImpl* rails)
{
    sead::Vector3f normal;
    sead::Vector3f direction;
    sead::Vector3f upPart;
    sead::Vector3f upPartCopy;
    f32 y;
    f32 z;
    s32 isOutside;
    f32 x;
    CameraLimitWall* wall;
    mAreaId = room->mParam.mPlacementId;
    mRoom = NULL;
    s32 pointNum = 0;
    mType = 1;
    mWallNum = 0;
    mWallNumMax = 0;
    mWalls = NULL;
    mPrevCameraPosition = *&sead::Vector3f::zero;
    s32 i = 0;
    mIsFirst = true;
    mKeepsCameraOut = false;
    s32 railNum = room->mRailNum;
    if (railNum > 0) {
        s32 ptrNum = rails->mPtrNum;
        do {
            s32 railIndex = room->mRails[i * 2];
            i++;
            pointNum = pointNum + field<s32>((u32)ptrNum > (u32)railIndex ? rails->mPtrs[railIndex] : NULL, 0x20);
        } while (railNum > i);
    }
    s32 j = 0;
    sead::Heap* heap = (sead::Heap*)j;
    if (pointNum > 0) {
        void* walls3 = operator new[](pointNum * 0x24, heap, 4);
        if (walls3) {
            mWalls = (CameraLimitWall*)walls3;
            mWallNumMax = pointNum;
            mWallNum = 0;
        }
    }
    for (s32 k = 0; room->mRailNum > k; k++) {
        s32 railIndex2 = room->mRails[k * 2];
        void* rail = (u32)rails->mPtrNum > (u32)railIndex2 ? rails->mPtrs[railIndex2] : NULL;
        for (s32 m = 0; field<s32>(rail, 0x20) > m; m++) {
            s32 wallNum = mWallNum;
            if (wallNum >= mWallNumMax) {
                wall = NULL;
            } else {
                wall = &mWalls[wallNum];
                mWallNum = wallNum + 1;
            }
            s32 points = field<s32>(rail, 0x28);
            wall->mPoint = points != 0 && (u32)field<s32>(rail, 0x20) > (u32)m ? (RailPoint*)field<s32>(points, m * 4) : NULL;
        }
        s32 firstWall = j;
        s32 turnNum = firstWall;
        while (mWallNum > j) {
            RailPoint* point = ((u32)mWallNum > (u32)j ? &mWalls[j] : mWalls)->mPoint;
            direction.setSub(*(sead::Vector3f*)((u8*)(point->mNextPoints.mPtrNum != 0 ? *point->mNextPoints.mPtrs : NULL) + 0x18), point->mPosition);
            upPart.setMul(sead::Vector3f::ey, direction.x * sead::Vector3f::ey.x + direction.y * flt((s32)data_007A9240) + direction.z * flt((s32)data_007A9244));
            upPartCopy = upPart;
            direction.setSub(direction, upPartCopy);
            f32 x16 = direction.x;
            y = direction.y;
            z = direction.z;
            s32 v6 = mWallNum;
            s32 v7 = j;
            CameraLimitWall* walls = mWalls;
            if ((u32)v6 > (u32)v7) walls = &walls[j];
            sead::Vector3f* wallDirection = &((u32)v6 > (u32)v7 ? &mWalls[j] : mWalls)->mDirection;
            f32 x17 = __builtin_sqrtf(x16 * x16 + y * y + z * z);
            if (x17 > 0.0f) {
                f32 invLength = 1.0f / x17;
                wallDirection->x = x16 * invLength;
                wallDirection->y = direction.y * invLength;
                wallDirection->z = direction.z * invLength;
            }
            walls->mLength = x17;
            s32 v8 = mWallNum;
            sead::Vector3f* wallNormal = &((u32)v8 > (u32)j ? &mWalls[j] : mWalls)->mNormal;
            crossProduct(&normal, &sead::Vector3f::ey, &((u32)v8 <= (u32)j ? mWalls : &mWalls[j])->mDirection);
            wallNormal->x = normal.x;
            wallNormal->y = normal.y;
            wallNormal->z = normal.z;
            wallNormal->normalize();
            field<f32>(wallNormal, 0xC) = wallNormal->x * point->mPosition.x + wallNormal->y * point->mPosition.y + wallNormal->z * point->mPosition.z;
            if (j != firstWall) {
                s32 wallNum2 = mWallNum;
                sead::Vector3f* prevDirection = &((u32)wallNum2 > (u32)(j - 1) ? &mWalls[j - 1] : mWalls)->mDirection;
                CameraLimitWall* curWall = (u32)wallNum2 > (u32)j ? &mWalls[j] : mWalls;
                if (prevDirection->z * curWall->mDirection.x - prevDirection->x * curWall->mDirection.z < 0.0f) turnNum++;
            }
            j++;
        }
        s32 wallNum3 = mWallNum;
        CameraLimitWall* walls2 = mWalls;
        s32 lastDirection = (s32)((u8*)walls2 + wallNum3 * 36 - 0x10);
        if (field<f32>(lastDirection, 0x8) * walls2->mDirection.x - field<f32>(lastDirection, 0x0) * walls2->mDirection.z < 0.0f) turnNum++;
        if (turnNum == 0) {
            isOutside = 0;
        } else {
            if (wallNum3 != turnNum && turnNum < (s32)((s32)(wallNum3 + ((u32)wallNum3 >> 0x1F)) >> 1)) {
                mKeepsCameraOut = false;
                goto L108;
            }
            isOutside = 1;
        }
        mKeepsCameraOut = isOutside;
    L108:;
        j = mWallNum;
    }
}
