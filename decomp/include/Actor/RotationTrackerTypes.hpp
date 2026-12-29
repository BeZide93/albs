#pragma once

#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class Actor;
class RotationTracker;
struct S_C_006E4B8C_4;

// 0x3dc bytes, as far as is known
struct S_C_006E4B8C_4
{
    u8 unk0[0x368];
    sead::Vector3f unk368; // 368
    u8 unk374[0x5c];
    sead::Vector3f unk3D0; // 3D0
};

// How a piece of the map turned in this frame, so that who stands on it turns along.
// 0x78 bytes, as far as is known
class RotationTracker
{
public:
    virtual void getMove(sead::Vector3f* out, sead::Vector3f* position); // 0036D34C v00
    virtual void savePrevious(); // 0036D4FC v04
    void getTurn(s32* angle); // 0036D100

    Actor* mActor; // 4
    sead::Matrix33f mPrevRotation; // 8
    sead::Matrix33f mRotation; // 2C
    sead::Matrix33f mTurn; // 50
    bool mIsDirty; // 74
    bool mIsOrthonormal; // 75
    u8 unk76[0x2];
};
