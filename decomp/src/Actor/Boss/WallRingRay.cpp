#include "Actor/Boss/WallRingRay.hpp"

#include "Actor/Boss/LineXZ.hpp"
#include "Actor/Boss/WallRingAway.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

F3 WallRing::castRayFromCenter(s32 angle, s32* outWall)
{
    s32 v;
    F3 q1;
    q1 = castRay(&mCenter, angle, outWall);
    f32 hitX = q1.v[0];
    f32 hitY = q1.v[1];
    f32 hitZ = q1.v[2];
    return pack(hitX, hitY, hitZ);
}

// The point where a ray along the ground hits the walls.
F3 WallRing::castRay(sead::Vector3f* position, s32 angle, s32* outWall)
{
    s32 work[69];
    f32 x;
    sead::Vector3f* result;
    copy<3>((void*)((s32)work + 0x14), position);
    makeVector((sead::Vector3f*)((s32)work + 0xD0), angle, 1.0f);
    field<f32>(work, 0xD4) = 0.0f;
    ((sead::Vector3f*)((s32)work + 32))->setMul(*(sead::Vector3f*)((s32)work + 0xD0), 0.5f);
    copy<3>(work, (void*)((s32)work + 32));
    ((sead::Vector3f*)((s32)work + 0x14))->setAdd(*(sead::Vector3f*)((s32)work + 0x14), *(sead::Vector3f*)work);
    ((sead::Vector3f*)((s32)work + 32))->setMul(*(sead::Vector3f*)((s32)work + 0xD0), 100.0f);
    copy<3>(work, (void*)((s32)work + 32));
    ((sead::Vector3f*)((s32)work + 32))->setAdd(*(sead::Vector3f*)((s32)work + 0x14), *(sead::Vector3f*)work);
    s32 wall = 0;
    copy<3>((void*)((s32)work + 0x48), (void*)((s32)work + 32));
    if (mWallNum > 0) {
        for (;;) {
            WallSegment* wallSegment = &mWalls[safeIndex(wall, 0x14)];
            ((LineXZ*)((s32)work + 0xE8))->set((sead::Vector3f*)((s32)work + 0x14), (sead::Vector3f*)((s32)work + 0x48));
            ((LineXZ*)((s32)work + 0x58))->set(&wallSegment->mStart, &wallSegment->mEnd);
            ((LineXZ*)((s32)work + 32))->set((sead::Vector3f*)((s32)work + 0xE8), (sead::Vector3f*)((s32)work + 0xF4));
            ((LineXZ*)((s32)work + 128))->set((sead::Vector3f*)((s32)work + 0xE8), (sead::Vector3f*)((s32)work + 0x58));
            ((LineXZ*)((s32)work + 0xA8))->set((sead::Vector3f*)((s32)work + 0xE8), (sead::Vector3f*)((s32)work + 0x64));
            f32 wallStartSide = ((LineXZ*)((s32)work + 32))->getSide((LineXZ*)((s32)work + 128));
            f32 side4 = ((LineXZ*)((s32)work + 32))->getSide((LineXZ*)((s32)work + 0xA8));
            if (!(wallStartSide * side4 > 0.0f)) {
                ((LineXZ*)((s32)work + 32))->set((sead::Vector3f*)((s32)work + 0x58), (sead::Vector3f*)((s32)work + 0x64));
                ((LineXZ*)((s32)work + 128))->set((sead::Vector3f*)((s32)work + 0x58), (sead::Vector3f*)((s32)work + 0xE8));
                ((LineXZ*)((s32)work + 0xA8))->set((sead::Vector3f*)((s32)work + 0x58), (sead::Vector3f*)((s32)work + 0xF4));
                f32 rayStartSide = ((LineXZ*)((s32)work + 32))->getSide((LineXZ*)((s32)work + 128));
                f32 side11 = ((LineXZ*)((s32)work + 32))->getSide((LineXZ*)((s32)work + 0xA8));
                if (!(rayStartSide * side11 > 0.0f)) {
                    ((LineXZ*)((s32)work + 32))->set((sead::Vector3f*)((s32)work + 0x14), (sead::Vector3f*)((s32)work + 0x48));
                    ((LineXZ*)((s32)work + 0x58))->set(&wallSegment->mStart, &wallSegment->mEnd);
                    bool intersection = ((LineXZ*)((s32)work + 32))->getIntersection((sead::Vector3f*)((s32)work + 128), (LineXZ*)((s32)work + 0x58));
                    if (intersection) break;
                }
            }
            wall++;
            if (mWallNum <= wall) goto L8B;
        }
        result = (sead::Vector3f*)((s32)work + 128);
        if (!outWall) return pack(result->x, result->y, result->z);
        *outWall = wall;
        return pack(result->x, result->y, result->z);
    }
L8B:;
    result = &mWalls[0].mCenter;
    return pack(result->x, result->y, result->z);
}

sead::Vector3f* WallRing::getEnd(s32 wall)
{
    WallRing* self = this;
    if ((u32)self->mWallNum > (u32)wall) self = (WallRing*)&self->mWalls[safeIndex(wall, 0x14)].mEnd;
    return &self->mCenter;
}

sead::Vector3f* WallRing::getWallCenter(s32 wall)
{
    WallRing* self = this;
    if ((u32)self->mWallNum > (u32)wall) self = (WallRing*)&self->mWalls[safeIndex(wall, 0x14)].mCenter;
    return &self->mCenter;
}

sead::Vector3f* WallRing::getNormal(s32 wall)
{
    if ((u32)mWallNum > (u32)wall) return &mWalls[safeIndex(wall, 0x14)].mNormal;
    if ((data_0070A848 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A848) != 0) {
        sWallRingDefaultNormal.x = 0.0f;
        sWallRingDefaultNormal.y = 0.0f;
        sWallRingDefaultNormal.z = 1.0f;
    }
    return &sWallRingDefaultNormal;
}

sead::Vector3f* WallRing::getStart(s32 wall)
{
    WallRing* self = this;
    if ((u32)wall < (u32)self->mWallNum) {
        self = (WallRing*)self->mWalls;
        if ((u32)wall < 0x14) self = (WallRing*)((u8*)self + wall * 52);
    }
    return &self->mCenter;
}

s32 WallRing::getAngle(s32 wall)
{
    sead::Vector3f* normal;
    f32 x;
    if ((u32)mWallNum <= (u32)wall) {
        if ((data_0070A848 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A848) != 0) {
            sWallRingDefaultNormal.x = 0.0f;
            sWallRingDefaultNormal.y = 0.0f;
            sWallRingDefaultNormal.z = 1.0f;
        }
        normal = &sWallRingDefaultNormal;
    } else {
        normal = &mWalls[safeIndex(wall, 0x14)].mNormal;
    }
    return angleOf(*normal);
}

s32 WallRing::countBackward(s32 from, s32 to)
{
    s32 i = 0;
    if (from != to) {
        s32 wallNum = mWallNum;
        do {
            from--;
            if ((u32)wallNum <= (u32)from) from = wallNum - 1;
            i++;
        } while (from != to);
    }
    return i;
}

s32 WallRing::countForward(s32 from, s32 to)
{
    s32 i = 0;
    if (from != to) {
        s32 wallNum = mWallNum;
        do {
            from++;
            if ((u32)wallNum <= (u32)from) from = 0;
            i++;
        } while (from != to);
    }
    return i;
}

// The wall before this one; the first is followed by the last.
s32 WallRing::getPrev(s32 wall)
{
    s32 wallNum = mWallNum;
    s32 prev = wall - 1;
    if ((u32)wallNum <= (u32)prev) prev = wallNum - 1;
    return prev;
}
