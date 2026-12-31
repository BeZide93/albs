#pragma once

#include "Camera/CameraLimitRail.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class RailPoint;

// 0x4c bytes, as far as is known
class CameraLimitRailSegment : public sead::TreeNode
{
public:
    RailPoint* mStartPoint; // 14
    RailPoint* mEndPoint; // 18
    Segment2f mLine; // 1C
    sead::Vector3f mDirection; // 2C
    sead::Vector3f mSide; // 38
    f32 mLength; // 44
    f32 mInvLength; // 48
};
