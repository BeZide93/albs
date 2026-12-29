#pragma once

#include "Types.hpp"

class Drawable;
struct S_00429F14;
struct S_00429F14_;

// 0x4 bytes, as far as is known
struct S_00429F14
{
    Drawable* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00429F14_
{
    Drawable* unk0; // 0
};

s32 compareModelDrawables(Drawable* a, Drawable* b); // 00429EB4
s32 compareDrawables(Drawable* a, Drawable* b); // 00429EE4
s32 compareListedDrawables(Drawable** a, Drawable** b); // 00429F14
void func_00429F50(); // 00429F50
void func_00429F54(); // 00429F54
void func_00429F58(); // 00429F58
void func_00429F5C(); // 00429F5C
void func_00429F60(); // 00429F60
void func_00429F64(); // 00429F64
void func_00429F68(); // 00429F68
u16 swapBytes16(u16 value); // 00429F6C
u32 swapBytes32(u32 value); // 00429F7C
u32 swapWordBytes(void* object, u32 value); // 00429F84
s32 toFrames(f32 seconds); // 00429F94
bool hasBigText(const char16* text, s32 size, s32 lineNum); // 0042A064
