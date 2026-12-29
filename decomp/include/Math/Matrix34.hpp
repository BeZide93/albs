#pragma once

#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00491A18;
struct S_00491C08;
struct S_00491D78____10;
struct S_00725B50;
namespace sead { class QuadArg; }

// 0xc bytes, as far as is known
struct S_00491A18
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x30 bytes, as far as is known
struct S_00491C08
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    S_00725B50* unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x38 bytes, as far as is known
class sead::QuadArg
{
public:
    void setColorHorizontal(sead::Color4f* left, sead::Color4f* right); // 004950A0
    void setColorVertical(sead::Color4f* top, sead::Color4f* bottom); // 004950C4

    sead::Vector3f mCenter; // 0
    sead::Vector2f mSize; // C
    sead::Color4f mColor0; // 14
    sead::Color4f mColor1; // 24
    bool mIsHorizontal; // 34
    u8 unk35[0x3];
};

// 0x8 bytes, as far as is known
struct S_00491D78____10
{
    f32 unk0; // 0
    f32 unk4; // 4
};

void scaleMatrix(sead::Matrix34f* matrix, f32 x, f32 y, f32 z); // 004918CC
void makeRotationZXY(sead::Matrix34f* out, s32 angleX, s32 angleY, s32 angleZ); // 00491938
void makeMatrixZXY(sead::Matrix34f* out, s32* angles, sead::Vector3f* position); // 00491A18
void scaleMatrix(sead::Matrix34f* matrix, f32 scale); // 00491AFC
void makeRotation(sead::Matrix34f* out, sead::Quatf* quat); // 00491B3C
void makeQuat(sead::Quatf* out, sead::Matrix34f* matrix); // 00491C08
void makeSrtMatrix(sead::Matrix34f* out, sead::Vector3f* scale, sead::Vector3f* rotation, sead::Vector3f* translation); // 00491D78
sead::Matrix34f* makeRotation(sead::Matrix34f* out, s32 angleX, s32 angleY, s32 angleZ); // 00491E80
