#pragma once

#include "Types.hpp"

class InteractActor;
class RailPoint;
struct S_001E5FC4_0;
struct S_001E5FC4__0;
struct S_001E5FC4__28;
struct S_00725B50;

// 0x30 bytes, as far as is known
struct S_001E5FC4__0
{
    u8 unk0[0x30];
};

// 0x4 bytes, as far as is known
struct S_001E5FC4__28
{
    RailPoint* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_001E5FC4_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

void func_002DD8F4(); // 002DD8F4

extern InteractActor* data_00726A60;
extern S_00725B50* data_00726A64;
