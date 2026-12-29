#pragma once

#include "Types.hpp"

class Actor;
class JointParents;
class MojJewelRockCandle;
class ObjMediumFire;
struct S_0011F444;
struct S_0011F444_;

// 0x8 bytes, as far as is known
struct S_0011F444
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0011F444_
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

// 0xc bytes, as far as is known
class JointParents
{
public:
    bool isBelow(s32 joint, s32 ancestor); // 0011F6B4

    u8 unk0[0x4];
    u16* mParents; // 4
    u32 mJointNum; // 8
};

void killMediumFire(ObjMediumFire* actor); // 0011F324
void checkCandleBurning(MojJewelRockCandle* actor); // 0011F3A4
s32 compareUnitX(S_0011F444* a, S_0011F444_* b); // 0011F444
f32 calcGanonBallSpeed(s32 rallyNum, s32 level); // 0011F468
void setActiveInEvents(Actor* actor, s32 actorId); // 0011F6E4
