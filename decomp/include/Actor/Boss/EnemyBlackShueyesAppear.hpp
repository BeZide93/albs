#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class Rail;
class RailPoint;
struct S_0032BE50_A94_28;

// Path of points in a map that actors follow.
// 0x2c bytes, as far as is known
class Rail
{
public:
    s32 mNumber; // 0
    bool mIsClosed; // 4
    u8 unk5[0x3];
    s32 mArgs[4]; // 8
    f32 mFloatArgs[2]; // 18
    sead::PtrArray<RailPoint> mPoints; // 20
};

// 0x4 bytes, as far as is known
struct S_0032BE50_A94_28
{
    RailPoint* unk0; // 0
};
