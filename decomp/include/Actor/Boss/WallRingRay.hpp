#pragma once

#include "Actor/Boss/WallRingAway.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_0054F9B8;
struct S_0054F9E4;
struct S_0054FA98;
class WallRing;

// The walls around an arena, one after the other; they come from a rail of the map.
// 0x424 bytes, as far as is known
class WallRing
{
public:
    WallRing() : mCenter(sead::Vector3f::zero), mWallNum(0), mIsSet(false) {}
    void set(s32 railIndex, f32 height); // 0032F024
    sead::Vector3f* getStart(s32 wall); // 0054FA98
    sead::Vector3f* getEnd(s32 wall); // 0054F9B8
    sead::Vector3f* getWallCenter(s32 wall); // 0054F9E4
    sead::Vector3f* getNormal(s32 wall); // 0054FA10
    s32 getAngle(s32 wall); // 0054FAC0
    s32 getPrev(s32 wall); // 0054FBB0
    s32 getNext(s32 wall); // 0054FC84
    s32 findNearest(sead::Vector3f* position, f32* outLead); // 0054FBC4
    s32 countBackward(s32 from, s32 to); // 0054FB50
    s32 countForward(s32 from, s32 to); // 0054FB80
    bool isGap(s32 wall); // 00550244
    F3 castRay(sead::Vector3f* position, s32 angle, s32* outWall); // 0054F774
    F3 castRayFromCenter(s32 angle, s32* outWall); // 0054F764
    s32 findAwayFromPlayer(sead::Vector3f* position, bool* outIsNeighbor, f32 distance); // 0054FC98

    sead::Vector3f mCenter; // 0
    s32 mWallNum; // C
    WallSegment mWalls[20]; // 10
    bool mIsSet; // 420
    u8 unk421[0x3];
};

// 0x10 bytes, as far as is known
struct S_0054F9B8
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0054F9E4
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0054FA98
{
    u8 unk0[0xc];
    s32 unkC; // C
};

extern s32 data_0070A848;
extern sead::Vector3f sWallRingDefaultNormal;
