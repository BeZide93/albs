#pragma once

#include "Types.hpp"

// mTiming: 0 before the layouts are drawn, 1 at the end. mScreen: 0 top for the left eye, 1 top for the right eye, 2 bottom.
// 0x14 bytes, as far as is known
class CaptureRequest
{
public:
    u32 mAddress; // 0
    u32 mConvertedAddress; // 4
    u16 mWidth; // 8
    u16 mHeight; // A
    u8 mTiming; // C
    u8 mScreen; // D
    bool mIsConverted; // E
    u8 unkF[0x1];
    u8* mIsDone; // 10
};
