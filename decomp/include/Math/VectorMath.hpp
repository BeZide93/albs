#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_004D7F70;
namespace sead { class Matrix33f; }

// 0xc bytes, as far as is known
struct S_004D7F70
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

void makeRotationXY(sead::Matrix33f* out, s32 angleX, s32 angleY); // 004D7E0C
void makeMatrix(sead::Matrix34f* matrix, s32 angleX, s32 angleY, sead::Vector3f* position); // 004D7EB0
void rotateY(sead::Vector3f* vector, s32 angleY); // 004D7F70
void calcViewPosition(sead::Vector3f* outPosition, sead::Vector3f* at, s32 angleX, s32 angleY, f32 distance); // 004D7FBC
void moveByAngle(sead::Vector3f* position, s32 angle, f32 distance); // 004D8054
void makeVector(sead::Vector3f* out, s32 angle, f32 length); // 004D80A4
s32 getAngleTo(sead::Vector3f* from, sead::Vector3f* to, s32 defaultAngle); // 004D80EC
void makeVector(sead::Vector3f* out, s32 angleX, s32 angleY, f32 length); // 004D8240
void reflectVector(sead::Vector3f* out, sead::Vector3f* in, sead::Vector3f* normal); // 004D82C4
bool chaseRate(sead::Vector3f* value, const sead::Vector3f& target, f32 rate, f32 min, f32 max); // 004D838C
bool limitLength(sead::Vector3f* vector, f32 maxLength); // 004D8490
