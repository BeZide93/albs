#pragma once

#include "Net/ShadowLinkItem.hpp"
#include "Types.hpp"

class ShadowLinkEntry;

// The message sent over StreetPass; the equipment is packed into bits and a CRC-32 follows.
// 0x3c bytes, as far as is known
class ShadowLinkPacket
{
public:
    ShadowLinkPacket(); // 002E2EDC
    void setFromPlayer(); // 002E29F8
    void setFromPlayerWithItems(ShadowLinkItem itemX, ShadowLinkItem itemY); // 002E2A54
    void setItems(ShadowLinkItem itemX, ShadowLinkItem itemY); // 002E28B8
    void set(ShadowLinkEntry* entry); // 002E2940
    s32 getReward(); // 00548798

    u32 mBits; // 0
    char16 mPlayerName[11]; // 4
    u8 unk1A[0x2];
    char16 mUserName[11]; // 1C
    bool mIsUserNameBad; // 32
    u8 unk33[0x1];
    s32 mVersionFlags; // 34
    s32 mCrc; // 38
};
