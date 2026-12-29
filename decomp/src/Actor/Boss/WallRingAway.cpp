#include "Actor/Boss/WallRingAway.hpp"

#include "Actor/Boss/LineXZ.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/WallRingRay.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

s32 WallRing::getNext(s32 wall)
{
    s32 next = wall + 1;
    if ((u32)mWallNum <= (u32)next) next = 0;
    return next;
}

// The nearest wall, or the one next to it if the player stands closer to the way there.
s32 WallRing::findAwayFromPlayer(sead::Vector3f* position, bool* outIsNeighbor, f32 distance)
{
    s32 work[27];
    sead::Vector3f* wallNormal;
    f32 nearestDistance = 1024.0f;
    s32 nearest = -1;
    s32 wallNum = mWallNum;
    s32 wall = 0;
    if (wallNum > 0) {
        f32 positionX = position->x;
        f32 positionZ = position->z;
        do {
            sead::Vector3f* vector3f = &mWalls[safeIndex(wall, 0x14)].mCenter;
            f32 diffX = vector3f->x - positionX;
            f32 diffZ = vector3f->z - positionZ;
            f32 centerDistance = __builtin_sqrtf(diffX * diffX + diffZ * diffZ);
            if (centerDistance < nearestDistance) {
                nearestDistance = centerDistance;
                nearest = wall;
            }
            wall++;
        } while (wallNum > wall);
    }
    if ((u32)wallNum <= (u32)nearest) nearest = 0;
    WallRing* wallRing = (u32)wallNum <= (u32)nearest ? this : (WallRing*)((u8*)this + ((u32)nearest < 0x14 ? nearest * 0xD : 0) * 4 + 0x28);
    s32 wallX = bits(wallRing->mCenter.x);
    s32 wallY = bits(wallRing->mCenter.y);
    field<s32>(work, 0x8) = bits(wallRing->mCenter.z);
    field<s32>(work, 0x0) = wallX;
    field<s32>(work, 0x4) = wallY;
    if ((u32)mWallNum <= (u32)nearest) {
        if ((data_0070A848 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A848) != 0) {
            sWallRingDefaultNormal.x = 0.0f;
            sWallRingDefaultNormal.y = 0.0f;
            sWallRingDefaultNormal.z = 1.0f;
        }
        wallNormal = &sWallRingDefaultNormal;
    } else {
        wallNormal = (sead::Vector3f*)((u8*)this + ((u32)nearest < 0x14 ? nearest * 0xD : 0) * 4 + 0x34);
    }
    copy<3>((void*)((s32)work + 0xC), wallNormal);
    ((sead::Vector3f*)((s32)work + 0xC))->setMul(*(sead::Vector3f*)((s32)work + 0xC), distance);
    ((sead::Vector3f*)work)->setAdd(*(sead::Vector3f*)work, *(sead::Vector3f*)((s32)work + 0xC));
    f32 positionZ2 = position->z;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    sead::Vector3f* playerPosition = sPlayerMgr2 ? sPlayerMgr2->mPlayerPosition : (sead::Vector3f*)&sead::Vector3f::zero;
    f32 playerX = playerPosition->x;
    f32 playerY = playerPosition->y;
    f32 playerZ = playerPosition->z;
    f32 targetDiffX = field<f32>(work, 0x0) - playerX;
    f32 targetDiffY = field<f32>(work, 0x4) - playerY;
    f32 targetDiffZ = field<f32>(work, 0x8) - playerZ;
    f32 targetDistanceSq = targetDiffX * targetDiffX + targetDiffY * targetDiffY + targetDiffZ * targetDiffZ;
    f32 positionX2 = position->x;
    f32 positionY = position->y;
    if (outIsNeighbor) *outIsNeighbor = false;
    f32 positionDistanceSq = (positionX2 - playerX) * (positionX2 - playerX) + (positionY - playerY) * (positionY - playerY) + (positionZ2 - playerZ) * (positionZ2 - playerZ);
    f32 difference = targetDistanceSq - positionDistanceSq;
    if (!(difference > 0.0f)) difference = -difference;
    if (difference < 0.1f || !(targetDistanceSq < positionDistanceSq)) return nearest;
    ((LineXZ*)((s32)work + 0x18))->set((u32)nearest >= (u32)mWallNum ? &mCenter : (sead::Vector3f*)((u8*)this + ((u32)nearest < 0x14 ? nearest * 0xD : 0) * 4 + 0x28), (sead::Vector3f*)work);
    if (outIsNeighbor) *outIsNeighbor = true;
    ((LineXZ*)((s32)work + 64))->set((sead::Vector3f*)((s32)work + 0x18), playerPosition);
    f32 side = ((LineXZ*)((s32)work + 0x18))->getSide((LineXZ*)((s32)work + 64));
    s32 wallNum2 = mWallNum;
    if (!(side > 0.0f)) {
        s32 prev = nearest - 1;
        if ((u32)wallNum2 <= (u32)prev) prev = wallNum2 - 1;
        return prev;
    }
    s32 next = nearest + 1;
    if ((u32)wallNum2 <= (u32)next) next = 0;
    return next;
}

// Where the two lines meet if they went on forever; false if they are parallel.
bool LineXZ::getIntersection(sead::Vector3f* point, LineXZ* other)
{
    point->x = 0.0f;
    point->y = 0.0f;
    point->z = 0.0f;
    f32 normalX = mNormal.x;
    f32 otherNormalX = other->mNormal.x;
    f32 determinant = normalX * other->mNormal.z - otherNormalX * mNormal.z;
    f32 absDeterminant = determinant;
    if (!(determinant > 0.0f)) absDeterminant = -absDeterminant;
    if (absDeterminant >= 0.001f) {
        f32 crossZ = (otherNormalX * mDistance - normalX * other->mDistance) / determinant;
        point->z = crossZ;
        f32 absNormalX = mNormal.x;
        f32 ownNormalX = absNormalX;
        if (!(0.0f < absNormalX)) absNormalX = -absNormalX;
        if (absNormalX < 0.001f) {
            f32 otherNormalX2 = other->mNormal.x;
            s32 otherSizeBits = otherNormalX2 > 0.0f ? bits(otherNormalX2) : bits(-otherNormalX2);
            if (otherSizeBits < 0x3A83126F) return false;
            point->x = -(other->mNormal.z * crossZ + other->mDistance) / otherNormalX2;
        } else {
            point->x = -(mNormal.z * crossZ + mDistance) / ownNormalX;
        }
        return true;
    }
    return false;
}
