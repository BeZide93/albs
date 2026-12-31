#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CameraView;
struct S_0053085C_8;
struct S_0053085C_8_24;

// 0x28 bytes, as far as is known
struct S_0053085C_8
{
    u8 unk0[0x24];
    S_0053085C_8_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_0053085C_8_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// Where a camera is, what it looks at and its vertical field of view in degrees.
// 0x1c bytes, as far as is known
class CameraView
{
public:
    CameraView(); // 00152078

    sead::Vector3f mPosition; // 0
    sead::Vector3f mAt; // C
    f32 mFovy; // 18
};
