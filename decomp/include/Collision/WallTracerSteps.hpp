#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CollisionMgr;
class FrescoSegmentArray;
struct S_0063ADF4_0;
struct S_0063ADF4_1C;
struct S_0063ADF4_24;
struct S_0063ADF4_24_0;
struct S_0063ADF4_24_8;
struct S_0063ADF4_28;
struct S_0063ADF4_2C;
struct S_0063ADF4_2C_0;
struct S_0063ADF4_4;
struct S_0063ADF4_8;
struct S_0063ADF4_C;
struct S_0063ADF4__0;
struct S_0063ADF4___0;
struct S_0063ADF4___10;
struct S_0063ADF4___20;
struct S_0063ADF4___4;
struct S_00649E18__0;
struct S_00649E18__20;
struct S_00649E18__24;
struct S_00649E18__24_0;
struct S_00649E18__24_8;
struct S_00649E18__28;
struct S_00649E18__2C;
struct S_00649E18__2C_0;
struct S_00649E18__4;
struct S_00649E18__8;
struct S_0064B4A0_24;
struct S_0064B4A0_24_0;
struct S_0064B4A0_24_8;
struct S_0064B4A0_28;
struct S_0064B4A0_2C;
struct S_0064B4A0_2C_0;
class StageMassFlags;
class StageRemovedFlags;
class WallPolygon;
class WallStep;
class WallStepResult;
class WallTurnArray;
namespace sead { class OffsetListHead; }

// One bit for each actor of a stage that is gone, by its serial number.
// 0x38 bytes, as far as is known
class StageRemovedFlags
{
public:
    StageRemovedFlags(); // 0063ADA0

    s32 mFlags[14]; // 0
};

// One bit for each unit of a mass actor that is gone on this stage or floor.
// 0xc bytes, as far as is known
class StageMassFlags
{
public:
    StageMassFlags(); // 0063ADE0

    s32 mFlags[3]; // 0
};

// 0x4 bytes, as far as is known
struct S_00649E18__28
{
    u8 unk0[0x4];
};

// 0x9c bytes, as far as is known
struct S_00649E18__24_8
{
    sead::Vector3f unk0; // 0
    u8 unkC[0x24];
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    u8 unk3C[0x38];
    S_00649E18__0* unk74; // 74
    u8 unk78[0x24];
};

// 0xc bytes, as far as is known
struct S_00649E18__24
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_00649E18__24_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0064B4A0_28
{
    u8 unk0[0x4];
};

// 0x9c bytes, as far as is known
struct S_0064B4A0_24_8
{
    sead::Vector3f unk0; // 0
    u8 unkC[0x24];
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    u8 unk3C[0x38];
    S_00649E18__0* unk74; // 74
    u8 unk78[0x24];
};

// 0xc bytes, as far as is known
struct S_0064B4A0_24
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_0064B4A0_24_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0063ADF4_28
{
    u8 unk0[0x4];
};

// 0xc8 bytes, as far as is known
struct S_0063ADF4_1C
{
    s32 unk0; // 0
    S_0063ADF4_8* unk4; // 4
    S_0063ADF4_C* unk8; // 8
    u8 unkC[0xb8];
    u8 unkC4; // C4
    u8 unkC5[0x3];
};

// 0x9c bytes, as far as is known
struct S_0063ADF4_24_8
{
    sead::Vector3f unk0; // 0
    u8 unkC[0x24];
    S_0063ADF4_4* unk30; // 30
    S_0063ADF4_8* unk34; // 34
    S_0063ADF4_C* unk38; // 38
    u8 unk3C[0x38];
    S_0063ADF4_0* unk74; // 74
    u8 unk78[0x24];
};

// 0xc bytes, as far as is known
struct S_0063ADF4_24
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_0063ADF4_24_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0063ADF4___20
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0063ADF4___10
{
    u8 unk0[0x4];
};

// 0x6c bytes, as far as is known
struct S_0063ADF4_0
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
    sead::Vector3f unk30; // 30
    u8 unk3C[0x2c];
    f32 unk68; // 68
};

// How far a step along the wall came; mRest is what was left of the length when something stopped it.
// 0x30 bytes, as far as is known
class WallStepResult
{
public:
    WallStepResult(); // 001FE680

    f32 mRest; // 0
    sead::Vector3f mPosition; // 4
    sead::Vector3f mDirection; // 10
    sead::Vector3f* mTopPosition; // 1C
    WallPolygon* mPolygon; // 20
    FrescoSegmentArray* mSegments; // 24
    s32 mStepNum; // 28
    WallTurnArray* mTurns; // 2C
};

// 0x3c bytes, as far as is known
struct S_00649E18__0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC[0x18];
    sead::Vector3f unk24; // 24
    f32 unk30; // 30
    CollisionMgr* unk34; // 34
    S_0064B4A0_24* unk38; // 38
};

// 0xc8 bytes, as far as is known
struct S_00649E18__20
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    S_00649E18__0 unk3C; // 3C
    u8 unk78[0x4c];
    u8 unkC4; // C4
    u8 unkC5[0x3];
};

// 0xc bytes, as far as is known
struct S_00649E18__2C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00649E18__2C_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00649E18__24_0
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00649E18__4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00649E18__8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0064B4A0_2C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0064B4A0_2C_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0064B4A0_24_0
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0063ADF4_4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0063ADF4_8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0063ADF4_C
{
    S_0063ADF4_4* unk0; // 0
    S_0063ADF4_8* unk4; // 4
    S_0063ADF4_C* unk8; // 8
};

// 0x6c bytes, as far as is known
struct S_0063ADF4__0
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    S_0063ADF4_4 unk3C; // 3C
    S_0063ADF4_8 unk48; // 48
    S_0063ADF4_C unk54; // 54
    u8 unk60[0x8];
    f32 unk68; // 68
};

// 0xc bytes, as far as is known
struct S_0063ADF4___4
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0063ADF4_2C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0063ADF4_2C_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0063ADF4_24_0
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0063ADF4___0
{
    S_0063ADF4___0* unk0; // 0
    u8 unk4[0x4];
    S_0063ADF4___0* unk8; // 8
};

// A straight step along the wall, sideways or upward, from polygon to polygon.
// 0x38 bytes, as far as is known
class WallStep
{
public:
    WallPolygon* mPolygon; // 0
    sead::Vector3f mPosition; // 4
    sead::Vector3f mDirection; // 10
    sead::Vector3f mNormal; // 1C
    sead::Vector3f* mUp; // 28
    f32 mLength; // 2C
    sead::OffsetListHead* mPolygons; // 30
    s32 mSegment; // 34
};

extern sead::Vector3f* data_007A9234;
extern sead::Vector3f* data_007A9238;
