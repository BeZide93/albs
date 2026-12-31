#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_004983C0_0;
namespace sead { class Controller; }
namespace sead { class ControllerAccelerometerAddon; }

// 0x14 bytes, as far as is known
struct S_004983C0_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// Reads the console's accelerometer for the controller that it belongs to.
// 0x2c bytes
class sead::ControllerAccelerometerAddon
{
public:
    ControllerAccelerometerAddon(sead::Controller* controller); // 004983C0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual bool calc(); // 004982DC v10

    sead::ListNode mListNode; // 4
    u8 unkC; // C
    u8 unkD[0x3];
    sead::Controller* mController; // 10
    bool mIsValid; // 14
    u8 unk15[0x3];
    sead::Vector3f mAcceleration; // 18
    s16 mRaw[3]; // 24
    u8 unk2A[0x2];
};
