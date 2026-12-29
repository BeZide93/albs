#pragma once

#include "Library/CurveType.hpp"
#include "Types.hpp"

namespace sead { namespace hostio { class CurveDataInfo; } }

// 0x4 bytes, as far as is known
class sead::hostio::CurveDataInfo
{
public:
    CurveType mCurveType; // 0
    u8 unk1[0x1];
    u8 mFloatNum; // 2
    u8 mUsedNum; // 3
};
