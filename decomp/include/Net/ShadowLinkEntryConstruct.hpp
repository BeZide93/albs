#pragma once

#include "Net/ShadowLinkItem.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ShadowLinkPacket;
class ShadowLinkSaveData;

// What is known of one shadow Link: its equipment, items, names and the room where it stands (-1 if the entry is free).
// 0x40 bytes, as far as is known
class ShadowLinkEntry
{
public:
    ShadowLinkEntry(ShadowLinkPacket* packet); // 00370A58
    ShadowLinkEntry(); // 00370A9C
    s32 getReward(); // 005583F8
    void setProfile(ShadowLinkSaveData* data); // 0037081C
    void load(ShadowLinkSaveData* data); // 00370754
    bool fillBottle(ShadowLinkItem item); // 003707B0
    void useItem(ShadowLinkItem item); // 003705A0
    void setPlayerName(const char16* name); // 003706B0
    void setUserName(const char16* name); // 00370608
    void initPractice(s32 stage); // 003B6EFC

    bool mIsPractice; // 0
    bool mHasBadgeBee; // 1
    bool mHasBoots; // 2
    bool mHasGanbariPowerUp; // 3
    bool mHasPowerUpSword; // 4
    bool mIsNew; // 5
    s8 mRoom; // 6
    u8 mMedalNum; // 7
    s8 mLife; // 8
    s8 mSwordLevel; // 9
    s8 mShieldLevel; // A
    s8 mClothesLevel; // B
    u8 mItemLevelX; // C
    u8 mItemLevelY; // D
    ShadowLinkItem mItemX; // E
    ShadowLinkItem mItemY; // F
    char16 mPlayerName[11]; // 10
    u8 unk26[0x2];
    char16 mUserName[11]; // 28
    bool mIsUserNameBad; // 3E
    u8 unk3F[0x1];
};
