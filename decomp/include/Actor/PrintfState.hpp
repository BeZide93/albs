#pragma once

#include "Types.hpp"

// What printf and its relatives know while they work: where the format comes from, where the text goes, and the conversion at hand.
// 0x3c bytes, as far as is known
class PrintfState
{
public:
    void put(s32 character) { ((void (*)(s32, void*))mPut)(character, mOut); }
    s32 get() { return ((s32 (*)(PrintfState*))mGet)(this); }
    u32 mFlags; // 0
    void* mPut; // 4
    void* mOut; // 8
    void* mGet; // C
    void* mFormat; // 10
    s32 mIsWide; // 14
    s32 mWidth; // 18
    s32 mPrecision; // 1C
    s32 mCount; // 20
    char mBuffer[24]; // 24
};
