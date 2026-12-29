#pragma once

#include "Field/Course.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class ByamlIter;
struct S_0027B680;
struct S_0027BA50;
struct S_0027BA50_;
class StageLocation;

// 0xc bytes, as far as is known
struct S_0027BA50
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0027BA50_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x2a4 bytes, as far as is known
struct S_0027B680
{
    u8 unk0[0x59];
    u8 unk59; // 59
    u8 unk5A[0x242];
    s32 unk29C; // 29C
    s32 unk2A0; // 2A0
};

bool readRails(sead::PtrArrayImpl* rails, ByamlIter* iter, sead::Vector3f* offset); // 0027A604
void spawnColiseumAudience(Course course); // 0027AE1C
bool placeObjects(void* byaml, sead::Vector3f* offset); // 0027AE98
void destroyActorsOnFarFloors(s32 floor); // 0027B078
void destroyRoomActors(s32 room); // 0027B0A8
void linkRailPoints(sead::PtrArrayImpl* rails); // 0027B0F0
void spawnSimpleVr(StageLocation* location); // 0027B7B4
bool readTransform(sead::Vector3f* scale, sead::Vector3f* rotation, sead::Vector3f* position, ByamlIter* iter); // 0027BA50
void placeSystemObject(s32 id, ByamlIter* iter, sead::Vector3f* offset); // 0027BAFC
