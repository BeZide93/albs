#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class ActivateTarget;
class CollisionTriangle;
class KimoPositions;
struct S_00689E18;
struct S_00689E6C;
struct S_00689E6C_;
struct S_00689F5C;
struct S_00689F5C_;
struct S_00689FCC;
struct S_00689FCC_;
struct S_0068A050;
struct S_0068A080;
struct S_0068A080_;
struct S_0068A19C;
struct S_0068A19C_;
struct S_0068A244;
struct S_0068A244_;
struct S_0068A374;
struct S_0068A3A0;
class ShapeTriangles;
namespace sead { namespace hostio { class CurveDataInfo; } }

// Where the kinds stand when 1, 2 or 3 of them are shown.
// 0x8 bytes, as far as is known
class KimoPositions
{
public:
    KimoPositions(); // 00689DF8

    s32 mNum; // 0
    sead::Vector3f* mPositions; // 4
};

// The triangles that stand for one type of a simple shape, for checks that only know triangles.
// 0x8 bytes, as far as is known
class ShapeTriangles
{
public:
    ShapeTriangles(); // 00689E08

    s32 mNum; // 0
    CollisionTriangle* mTriangles; // 4
};

// 0x4 bytes, as far as is known
struct S_00689E18
{
    u8 unk0[0x3];
    u8 unk3; // 3
};

// 0x4 bytes, as far as is known
struct S_00689E6C
{
    u8 unk0[0x3];
    u8 unk3; // 3
};

// 0x8 bytes, as far as is known
struct S_00689E6C_
{
    f32 unk0; // 0
    u8 unk4[0x4];
};

// 0x4 bytes, as far as is known
struct S_00689F5C_
{
    f32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00689F5C
{
    u8 unk0[0x3];
    u8 unk3; // 3
};

// 0xc bytes, as far as is known
struct S_00689FCC_
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00689FCC
{
    u8 unk0[0x3];
    u8 unk3; // 3
};

// 0x8 bytes, as far as is known
struct S_0068A050
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_0068A080_
{
    f32 unk0; // 0
    u8 unk4[0x8];
    f32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0068A080
{
    u8 unk0[0x3];
    u8 unk3; // 3
};

// 0xc bytes, as far as is known
struct S_0068A19C_
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0068A19C
{
    u8 unk0[0x3];
    u8 unk3; // 3
};

// 0x10 bytes, as far as is known
struct S_0068A244_
{
    f32 unk0; // 0
    u8 unk4[0x8];
    f32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0068A244
{
    u8 unk0[0x3];
    u8 unk3; // 3
};

// 0x8 bytes, as far as is known
struct S_0068A374
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0068A3A0
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x10 bytes, as far as is known
class ActivateTarget
{
public:
    s32 mActorId; // 0
    s16 mOrder; // 4
    bool mIsOn; // 6
    u8 unk7[0x1];
    sead::ListNode mListNode; // 8
};

f32 curveStep(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 00689E18
f32 curveHermit(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 00689E6C
f32 curveLinear(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 00689F5C
f32 curveStep2D(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 00689FCC
f32 curveSinPow2(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 0068A050
f32 curveHermit2D(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 0068A080
f32 curveLinear2D(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 0068A19C
f32 curveHermit2DSmooth(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 0068A244
f32 curveNonuniformSpline(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 0068A368
f32 curveCos(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 0068A374
f32 curveSin(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate); // 0068A3A0
s32 compareTargetOrder(ActivateTarget* a, ActivateTarget* b); // 0068A3CC
void constructVector2f_0068A3E8(sead::Vector2f* vector); // 0068A3E8
bool setLength(sead::Vector3f* vector, f32 length); // 0068A3EC
f32 calcNormalized(sead::Vector3f* out, sead::Vector3f* vector); // 0068A458
bool chasePosition(sead::Vector3f* position, sead::Vector3f* target, f32 step); // 0068A4B4
void lerp(sead::Vector3f* out, sead::Vector3f* from, sead::Vector3f* to, f32 rate); // 0068A560
void constructVector3f(sead::Vector3f* vector); // 0068A5A0
