#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class StripeData; } }

// 0x28 bytes, as far as is known
class nw::eft::StripeData
{
public:
    s32 mType; // 0
    s32 mOption; // 4
    s32 mConnection; // 8
    s32 mTextureMode; // C
    s32 mHistoryMax; // 10
    f32 mStartAlpha; // 14
    f32 mEndAlpha; // 18
    s32 mDivisionNum; // 1C
    f32 mHistoryInterpolation; // 20
    f32 mDirectionInterpolation; // 24
};
