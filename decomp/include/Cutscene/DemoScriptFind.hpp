#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoPaintingNames;

// The last place is Link's.
// 0x74 bytes, as far as is known
class DemoPaintingNames
{
public:
    s32 find(const sead::SafeString& name); // 00691E50

    sead::FixedSafeString<16> mNames[4]; // 0
    s32 mNum; // 70
};

u32 floatBitsToUInt(s32 bits); // 00691F18
