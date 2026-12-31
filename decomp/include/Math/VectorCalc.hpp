#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00115C54;
struct S_00115C54_;
struct S_00115C70;
struct S_00115C70_;
struct S_00115D54;
struct S_00115D54_;
struct S_00115D54__;
namespace sead { class Matrix33f; }

// 0xc bytes, as far as is known
struct S_00115C54
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00115C54_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00115C70
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00115C70_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00115D54_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00115D54__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00115D54
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

bool makeVectorRotation(sead::Quatf* out, sead::Vector3f* from, sead::Vector3f* to); // 00115B68
f32 normalizeVector(sead::Vector2f* vector); // 00115C14
void multiplyComponents(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b); // 00115C8C
void transformPoint(sead::Vector3f* out, sead::Matrix34f* matrix, sead::Vector3f* point); // 00115CA8
void transformVector(sead::Vector3f* out, sead::Matrix33f* matrix, sead::Vector3f* vector); // 00115CE4
void rotateVector(sead::Vector3f* out, sead::Matrix34f* matrix, sead::Vector3f* vector); // 00115D18
void divideComponents(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b); // 00115D54
void crossProduct(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b); // 00115E10
