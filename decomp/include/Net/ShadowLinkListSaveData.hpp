#pragma once

#include "Net/ShadowLinkSaveData.hpp"
#include "Types.hpp"

// 0x600 bytes, as far as is known
class ShadowLinkListSaveData
{
public:
    void reset(); // 00256810

    ShadowLinkSaveData mEntries[20]; // 0
    s32 mReceivedNum; // 460
    s32 mMadeUpNum; // 464
    s32 mNewNum; // 468
    u8 unk46C[0x190];
    s32 mChecksum; // 5FC
};
