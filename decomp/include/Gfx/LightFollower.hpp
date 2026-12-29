#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// Moves lights of an environment with the player, a little toward the camera. Flags: 1 has a position, 2 active, 4 jumped last time, 8 at the camera itself, 0x10 and 0x20 the second and the third position stay where they are.
// 0xa4 bytes, as far as is known
class LightFollower
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void calc(); // 003879FC v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void calcParams(); // 00387CE4 v14
    virtual void preCalc(); // 003879A8 v18
    void jumpTo(sead::Vector3f* playerPosition); // 003879AC

    s32 mEntryNum; // 4
    s32 mEntryNumMax; // 8
    void* mEntries; // C
    u8 unk10[0x48];
    sead::Vector3f mPositions[3]; // 58
    f32 mDistance; // 7C
    f32 mRate; // 80
    f32 mTargetRate; // 84
    s32 mFrame; // 88
    s32 mFrameNum; // 8C
    f32 mStep; // 90
    sead::Vector3f mDirection; // 94
    u16 mFlags; // A0
    s8 mKind; // A2
    u8 unkA3[0x1];
};
