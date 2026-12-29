#pragma once

#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Actor;

// How a part of an actor turned and moved in this frame, so that what touches it goes along. A RotationTracker with a position of its own; Stalblind's shield has one.
// 0x90 bytes, as far as is known
class TransformTracker
{
public:
    virtual void getMove(sead::Vector3f* out, sead::Vector3f* position); // 00429B64 v00
    virtual void savePrevious(); // 00429D08 v04

    Actor* mActor; // 4
    sead::Matrix33f mPrevRotation; // 8
    sead::Matrix33f mRotation; // 2C
    sead::Matrix33f mTurn; // 50
    bool mIsDirty; // 74
    bool mIsOrthonormal; // 75
    u8 unk76[0x2];
    sead::Vector3f mPrevPosition; // 78
    sead::Vector3f mPosition; // 84
};
