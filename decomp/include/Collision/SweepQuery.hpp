#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CollisionModel;
class ContactDelegate;
class ContactQuery;
class HitAttr;
struct S_0042E7F4_0;
struct S_0043033C;
struct S_0043081C;
struct S_00431F28_0;
struct S_00431F44_1C;
struct S_00431F44_20;
struct S_0068156C;
struct S_00681D10;
class SphereSweepQuery;
class SweepQuery;
namespace sead { class BoundBox3f; }

// 0x18 bytes, as far as is known
struct S_0042E7F4_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_0043033C
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_00431F28_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_0068156C
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_00681D10
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0043081C
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0xc bytes, as far as is known
struct S_00431F44_1C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00431F44_20
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// What a line or a moving sphere is checked with; the collision fills in mCorrection and calls the delegates.
// 0x2c bytes, as far as is known
class SweepQuery
{
public:
    SweepQuery(ContactQuery* query); // 00436384

    sead::Vector3f* mCorrection; // 0
    ContactDelegate* mContactDelegate; // 4
    ContactDelegate* mFilterDelegate; // 8
    s32 mOwnerId; // C
    s16 mRoom; // 10
    u8 unk12[0x2];
    s32 mCodeMask; // 14
    HitAttr* mHitAttr; // 18
    sead::Vector3f* mEnd; // 1C
    sead::Vector3f* mStart; // 20
    f32 mLength; // 24
    bool mUsesCachedPolygons; // 28
    bool mIgnoresSideHits; // 29
    u8 unk2A[0x2];
};

extern s32 data_00694750;
extern s32 data_00694754;
extern s32 data_00694758;
extern s32 data_0069475C;
extern u8 data_00694760[];
extern u8 data_006F0F80[];
extern u8 data_006F7BD8[];
extern s8 sIsSlitOn;
extern f32 sKclMinThickness;
extern SphereSweepQuery* sKclLineQuery;
extern SphereSweepQuery* sKclSphereQuery;
extern sead::Vector3f sKclSphereCenter;
extern f32 sKclSphereRadius;
extern sead::Vector3f sKclLineStart;
extern sead::Vector3f sKclLineEnd;
extern sead::BoundBox3f* sKclCorrection;
extern CollisionModel* sKclModel;
extern f32 sKclThickness;
extern sead::Vector3f sKclMovement;
extern sead::Vector3f sKclSphereStart;
extern f32 data_0073083C;
extern f32 sKclMoveLength;
extern s32 sKclCodeMask;
extern bool sKclIsTouched;
extern bool sKclIsHit;
extern bool sKclIsStopped;
