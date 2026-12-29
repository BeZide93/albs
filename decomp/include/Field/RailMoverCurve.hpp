#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class Rail;
class RailPoint;

// One point of a rail.
// 0xb4 bytes, as far as is known
class RailPoint
{
public:
    sead::Vector3f mScale; // 0
    sead::Vector3f mRotation; // C
    sead::Vector3f mPosition; // 18
    sead::Vector3f mControlPoints[2]; // 24
    s32 mRailNumber; // 3C
    s32 mIndex; // 40
    s32 mArgs[4]; // 44
    f32 mFloatArgs[2]; // 54
    u8 unk5C[0x38];
    sead::PtrArrayImpl mNextPoints; // 94
    sead::PtrArrayImpl mPrevPoints; // A0
    Rail* mRail; // AC
    bool mIsFirst; // B0
    bool mIsLast; // B1
    u8 unkB2[0x2];
};

sead::Vector3f* calcRailCurve(sead::Vector3f* out, RailPoint* from, RailPoint* to, bool isReverse, f32 rate); // 00518490
