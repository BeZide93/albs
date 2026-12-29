#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class LineXZ;
struct S_0015E550_980;
struct S_0015E550_980_0;
struct S_00160430;
struct S_00160430_0;
struct S_0032F024;
struct S_0032F024_0;
struct S_0032F024_0_28;
struct S_0032F024__C;

// 0xc bytes, as far as is known
struct S_00160430_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1f0 bytes, as far as is known
struct S_0015E550_980
{
    S_0015E550_980_0* unk0; // 0
    u8 unk4[0x160];
    s32 unk164; // 164
    u8 unk168[0x84];
    s32* unk1EC; // 1EC
};

// 0x14 bytes, as far as is known
struct S_0015E550_980_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// A line from one point to another, seen from above; the height plays no part in it.
// 0x28 bytes, as far as is known
class LineXZ
{
public:
    LineXZ* set(sead::Vector3f* start, sead::Vector3f* end); // 0032EF74
    void rotate(s32 angle); // 0032EDFC
    static F3 calcNormal(sead::Vector3f* start, sead::Vector3f* end); // 0032EF0C
    f32 getSide(LineXZ* toPoint); // 005500C0
    bool isOnRight(sead::Vector3f* point); // 00550078
    bool isWithinAngle(sead::Vector3f* point, s32 angle); // 005500FC
    bool getIntersection(sead::Vector3f* point, LineXZ* other); // 0054FF8C
    static bool isCrossing(sead::Vector3f* start1, sead::Vector3f* end1, sead::Vector3f* start2, sead::Vector3f* end2); // 0032ECE0

    sead::Vector3f mStart; // 0
    sead::Vector3f mEnd; // C
    sead::Vector3f mNormal; // 18
    f32 mDistance; // 24
};

// 0x4 bytes, as far as is known
struct S_0032F024__C
{
    u8 unk0[0x4];
};

// 0x80 bytes, as far as is known
struct S_00160430
{
    S_00160430_0* unk0; // 0
    u8 unk4[0x78];
    u8 unk7C; // 7C
    u8 unk7D[0x3];
};

// 0x24 bytes, as far as is known
struct S_0032F024
{
    S_0032F024_0* unk0; // 0
    u8 unk4[0x4];
    S_0032F024* unk8; // 8
    u8 unkC[0xc];
    s32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
};

// 0x2c bytes, as far as is known
struct S_0032F024_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    S_0032F024_0_28* unk28; // 28
};

// 0x24 bytes, as far as is known
struct S_0032F024_0_28
{
    S_0032F024_0_28* unk0; // 0
    u8 unk4[0x14];
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
};

bool isMediumSoldier(s32* filter, ActorBase* actor); // 0058F528
bool isMediumClone(s32* filter, ActorBase* actor); // 0058F5A4

extern s32 sFlatTextureWidth;
extern s32 sFlatTextureHeight;
extern sead::SafeString sEnemyMediumFlatAnimNames[2];
