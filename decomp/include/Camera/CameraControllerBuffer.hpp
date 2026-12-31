#pragma once

#include "Types.hpp"

class CameraControllerBuffer;
struct S_C_006D2468_E24_0;
struct S_C_006D2468_EE8;

// Room for a camera of any kind on the camera stack.
// 0x2d0 bytes, as far as is known
class CameraControllerBuffer
{
public:
    S_C_006D2468_E24_0* unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x2c8];
};

// 0x18 bytes, as far as is known
struct S_C_006D2468_E24_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
struct S_C_006D2468_EE8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};
