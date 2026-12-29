#pragma once

#include "Types.hpp"

class ActorBase;
struct S_004C505C;
struct S_004C505C_0;

// 0x4 bytes, as far as is known
struct S_004C505C
{
    S_004C505C_0* unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_004C505C_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

void removeRoomActor(ActorBase* actor, s32 roomParity); // 004C505C
