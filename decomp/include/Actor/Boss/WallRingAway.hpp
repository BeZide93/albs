#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0054FC98;
class WallSegment;

// One of the walls around an arena; its normal points into the room.
// 0x34 bytes, as far as is known
class WallSegment
{
public:
    WallSegment(); // 0032F46C

    sead::Vector3f mStart; // 0
    sead::Vector3f mEnd; // C
    sead::Vector3f mCenter; // 18
    sead::Vector3f mNormal; // 24
    bool mIsGap; // 30
    u8 unk31[0x3];
};

// 0x4 bytes, as far as is known
struct S_0054FC98
{
    u8 unk0[0x4];
};
