#include "Field/RailWalker.hpp"

#include "Actor/RailWalker.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void RailWalker::initialize(sead::Vector3f* position)
{
    mMaxTurn = 0x40000000;
    mMinTurn = 0x38E38E3;
    mPrevPointPosition.x = position->x;
    mPrevPointPosition.y = position->y;
    mPrevPointPosition.z = position->z;
}

RailWalker::RailWalker()
{
    mRail = NULL;
    mPrevPointPosition.x = 0.0f;
    mPrevPointPosition.y = 0.0f;
    mPrevPointPosition.z = 0.0f;
    mAngle = 0;
    mMaxTurn = 0;
    mMinTurn = 0;
    mSpeed = 0.0f;
    mPoint = 0;
    mPrevPoint = 0;
    mIsGoingBack = 0;
    mIsOneWay = 0;
    mIsReversed = 0;
    mSkipsRandomly = 0;
    mSkipsUnseen = false;
    mSlowsInTurns = 1;
}
