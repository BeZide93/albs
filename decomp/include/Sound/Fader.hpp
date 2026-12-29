#pragma once

#include "Types.hpp"

class FaderCallback;

// The object at 14, if there is one, is told every new value.
// 0x18 bytes, as far as is known
class Fader
{
public:
    Fader(f32 value); // 0010C864
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void update(); // 00489AD8 v08
    void set(s32 frames, f32 target); // 0010C7F8
    void setBySpeed(f32 target, f32 speed); // 00489A8C

    f32 mValue; // 4
    f32 mTarget; // 8
    f32 mStep; // C
    s32 mFrames; // 10
    FaderCallback* mCallback; // 14
};
