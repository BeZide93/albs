#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

// The rocks of one group that may hide rupees, each with its chance; sixteen at most.
// 0xd4 bytes, as far as is known
class MassRockCandidates
{
public:
    MassRockCandidates(); // 00688B2C

    sead::PtrArrayImpl mArray; // 0
    void* mFree; // C
    void* mEntries; // 10
    u8 mEntryBuffer[128]; // 14
    void* mPtrBuffer[16]; // 94
};
