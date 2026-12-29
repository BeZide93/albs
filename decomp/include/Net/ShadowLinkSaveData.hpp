#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0019CE50;
class ShadowLinkEntry;
class ShadowLinkSaveData;

// 0x40 bytes, as far as is known
struct S_0019CE50
{
    u8 unk0[0x9];
    u8 unk9; // 9
    u8 unkA; // A
    u8 unkB[0x35];
};

// A shadow Link in the save file, packed like the StreetPass message.
// 0x38 bytes, as far as is known
class ShadowLinkSaveData
{
public:
    void set(ShadowLinkEntry* entry); // 00293C70
    void setProfile(ShadowLinkEntry* entry); // 003C4AAC

    u32 mBits; // 0
    char16 mPlayerName[11]; // 4
    u8 unk1A[0x2];
    char16 mUserName[11]; // 1C
    bool mIsUserNameBad; // 32
    u8 unk33[0x1];
    s8 mRoom; // 34
    u8 unk35[0x1];
    u16 mFlags; // 36
};

s32 checkShadowLinkName(const sead::SafeString& name); // 00539210
s32 checkShadowLinkSaveData(ShadowLinkSaveData* data, bool checksNames); // 00540270
s32 checkShadowLinkProfile(ShadowLinkSaveData* data, bool checksNames); // 00560AB8
