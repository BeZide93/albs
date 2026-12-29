#pragma once

#include "Types.hpp"

class Actor;
class ActorBase;
struct S_001207F4;
struct S_001207F4_;

// 0x2d0 bytes, as far as is known
struct S_001207F4_
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
};

// 0x2d8 bytes, as far as is known
struct S_001207F4
{
    s32* unk0; // 0
    u8 unk4[0x4c];
    s32 unk50; // 50
    u8 unk54[0x283];
    u8 unk2D7; // 2D7
};

void setWeaponActiveInEvents(Actor* actor); // 001206B8
void clearActiveInEvents(Actor* actor, s32 actorId); // 00120740
void endLavaUp(ActorBase* actor); // 00120770
void removeMediumMagic(ActorBase* actor, Actor* owner); // 001207F4

extern s32 cActorId_ObjArrow;
extern s32 cActorId_ObjFirePillar;
extern s32 cActorId_ObjFireBall;
extern s32 cActorId_ObjShockWave;
