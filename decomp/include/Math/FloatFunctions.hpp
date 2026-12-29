#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_005919C4;

// 0x4 bytes, as far as is known
struct S_005919C4
{
    s32 unk0; // 0
};

f32 cosF(f32 angle); // 005909A0
f32 expF(f32 x); // 00590B1C
f32 floorF(f32 x); // 00590D4C
f32 fmodF(f32 x, f32 y); // 00590DEC
f32 powf(f32 x, f32 y); // 00590EC8
f32 sinF(f32 angle); // 0059163C
f32 tanF(f32 radians); // 00591804
f32 underflowF(); // 005919B4
f32 reduceAngleF(s32* outQuadrant, s32 bits, f32 angle); // 005919C4
void func_00591B08(); // 00591B08
