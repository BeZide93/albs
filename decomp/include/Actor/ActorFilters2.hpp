#pragma once

#include "Types.hpp"

class ActorBase;
struct S_0058F734;

// 0x5 bytes, as far as is known
struct S_0058F734
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

bool isMediumFire(void* arg, ActorBase* actor); // 0058F64C
bool isBoomerang(void* filter, ActorBase* actor); // 0058F6C0
bool isFlatLightArrowInDirection(void* filter, ActorBase* actor); // 0058F734
bool isMediumSummons(void* arg, ActorBase* actor); // 0058F808
bool isMediumThunder(void* filter, ActorBase* actor); // 0058F87C
