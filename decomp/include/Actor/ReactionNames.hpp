#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class KclData;
class KclPrism;
struct S_00433ABC_0;
struct S_00433ABC_C;
struct S_00433ABC___0;
struct S_00433ABC___0_4;
struct S_00433ABC___4;

// The header of a KCL file; the first four fields are offsets in the file and become addresses when it is loaded.
// 0x3c bytes, as far as is known
class KclData
{
public:
    sead::Vector3f* mPositions; // 0
    sead::Vector3f* mNormals; // 4
    KclPrism* mPrisms; // 8
    s32* mBlocks; // C
    f32 mThickness; // 10
    sead::Vector3f mMin; // 14
    s32 mMaskX; // 20
    s32 mMaskY; // 24
    s32 mMaskZ; // 28
    s32 mBlockShift; // 2C
    s32 mRowShift; // 30
    s32 mLayerShift; // 34
    f32 mSphereRadius; // 38
};

// A triangle of a KCL file: a corner, the normals of the triangle and of its three edges, and the height over the first corner.
// 0x10 bytes, as far as is known
class KclPrism
{
public:
    f32 mHeight; // 0
    u16 mPositionIndex; // 4
    u16 mNormalIndex; // 6
    u16 mEdgeNormalIndexA; // 8
    u16 mEdgeNormalIndexB; // A
    u16 mEdgeNormalIndexC; // C
    u16 mAttribute; // E
};

// 0x4 bytes, as far as is known
struct S_00433ABC_0
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00433ABC___4
{
    f32 unk0; // 0
    u8 unk4[0x2];
    u16 unk6; // 6
    u16 unk8; // 8
    u16 unkA; // A
    u16 unkC; // C
    u16 unkE; // E
};

// 0x14 bytes, as far as is known
struct S_00433ABC___0
{
    u8 unk0[0x4];
    S_00433ABC___0_4* unk4; // 4
    u8 unk8[0x8];
    s32 unk10; // 10
};

// 0x4000 bytes, as far as is known
struct S_00433ABC___0_4
{
    s32 unk0; // 0
    u8 unk4[0x3ffc];
};

// 0x4 bytes, as far as is known
struct S_00433ABC_C
{
    s32 unk0; // 0
};

s32 getReactionDamageIndex(const sead::SafeString& name); // 0043377C
s32 getReactionWeaponIndex(const sead::SafeString& name); // 00433944
