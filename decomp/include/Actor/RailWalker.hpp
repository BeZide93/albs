#pragma once

#include "Field/RailWalkResult.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Actor;
class Rail;

// Walks an actor along a rail: turns it smoothly toward the next point and moves it forward.
// 0x28 bytes, as far as is known
class RailWalker
{
public:
    RailWalker(); // 001E6898
    void start(Actor* actor, s32 rail, u8 isReversed, f32 speed, bool a4); // 001E6778
    RailWalkResult walk(sead::Vector3f* position, s32* angle, u8* point, f32 speed, Rail* rail); // 001E5FC4
    void skipUnseen(sead::Vector3f* position, s32* angle, s32 point, Rail* rail); // 001E64E4
    bool getPointPosition(sead::Vector3f* outPosition); // 001E6680
    s32 getPrevPointArg(s32 index); // 001E66D8
    bool getStartPosition(sead::Vector3f* outPosition); // 001E6720
    void initialize(sead::Vector3f* position); // 001E686C

    Rail* mRail; // 0
    sead::Vector3f mPrevPointPosition; // 4
    s32 mAngle; // 10
    s32 mMaxTurn; // 14
    s32 mMinTurn; // 18
    f32 mSpeed; // 1C
    u8 mPoint; // 20
    u8 mPrevPoint; // 21
    u8 mIsGoingBack; // 22
    u8 mIsOneWay; // 23
    u8 mIsReversed; // 24
    u8 mSkipsRandomly; // 25
    bool mSkipsUnseen; // 26
    u8 mSlowsInTurns; // 27
};
