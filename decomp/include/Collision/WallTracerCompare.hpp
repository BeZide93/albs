#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class FrescoSegment;
class WallCandidate;
class WallPolygon;

// A polygon where a step along the wall can go on; the nearest comes first, then the one that faces the step the most.
// 0xc bytes, as far as is known
class WallCandidate
{
public:
    WallPolygon* mPolygon; // 0
    f32 mTurn; // 4
    f32 mDistance; // 8
};

// A flat piece of the wall that the painting covers, with the part of its texture that belongs there.
// 0x9c bytes, as far as is known
class FrescoSegment
{
public:
    FrescoSegment(); // 001FE4E0
    void copyFrom(FrescoSegment* other); // 001FE514

    sead::Vector3f mDirection; // 0
    sead::Vector3f mUp; // C
    sead::Vector3f mNormal; // 18
    sead::Vector3f mStart; // 24
    sead::Vector3f mEnd; // 30
    sead::Vector3f mStartCorner; // 3C
    sead::Vector3f mEndCorner; // 48
    sead::Vector3f mTopStart; // 54
    sead::Vector3f mTopEnd; // 60
    f32 mCornerLength; // 6C
    f32 mStartU; // 70
    f32 mEndU; // 74
    f32 mTopStartU; // 78
    f32 mTopEndU; // 7C
    f32 mTopStartDistance; // 80
    f32 mTopEndDistance; // 84
    f32 mStartDistance; // 88
    f32 mEndDistance; // 8C
    s8 mIsRight; // 90
    bool mIsStartAdjusted; // 91
    bool mIsEndAdjusted; // 92
    bool mIsBottom; // 93
    bool mHasStartCorner; // 94
    bool mHasEndCorner; // 95
    bool mReachesTop; // 96
    bool mIsTriangle; // 97
    bool mHasNoTop; // 98
    u8 unk99[0x3];
};

s32 compareWallCandidates(WallCandidate* a, WallCandidate* b); // 001E9020
s32 compareFrescoSegments(FrescoSegment* a, FrescoSegment* b); // 001E906C
