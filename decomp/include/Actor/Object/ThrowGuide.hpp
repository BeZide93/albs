#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// Moves a thrown object sideways onto the line in front of the thrower over some frames, while its speed changes from one value to another.
// 0x4c bytes, as far as is known
class ThrowGuide
{
public:
    ThrowGuide(sead::Vector3f* position, sead::Vector3f* velocity); // 0037C4E0
    bool update(); // 0037C06C
    void start(sead::Vector3f* origin, s32 angle, u32 frames, f32 startRate, f32 endRate); // 0037C358
    void scaleSpeed(f32 rate); // 0037C320

    sead::Vector3f* mPosition; // 0
    sead::Vector3f* mVelocity; // 4
    sead::Vector3f mOrigin; // 8
    sead::Vector3f mSide; // 14
    f32 mSideDistance; // 20
    sead::Vector3f mPositionOnLine; // 24
    s32 mAngle; // 30
    Timer mTimer; // 34
    f32 mStartSpeed; // 40
    f32 mEndSpeed; // 44
    u8 mState; // 48
    u8 mMode; // 49
    u8 unk4A[0x2];
};
