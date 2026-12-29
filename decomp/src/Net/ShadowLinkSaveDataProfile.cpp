#include "Menu/SRCSignBoardParts.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkSaveData.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Packs the equipment into the bits and copies both names.
void ShadowLinkSaveData::setProfile(ShadowLinkEntry* entry)
{
    s32 name[2];
    s8 life = entry->mLife;
    s32 v = mBits & ~0x1F | (life + ((u32)(life >> 0x1F) >> 0x1E)) * 0x2000000 >> 0x1B;
    mBits = v;
    s32 v2 = v & ~0x60 | 0x60 & entry->mSwordLevel << 5;
    mBits = v2;
    s32 v3 = v2 & ~0x180 | 0x180 & entry->mShieldLevel << 7;
    mBits = v3;
    s32 v4 = v3 & ~0x600 | 0x600 & entry->mClothesLevel << 9;
    mBits = v4;
    s32 v5 = v4 & ~0x1800 | 0x1800 & entry->mItemLevelX << 0xB;
    mBits = v5;
    s32 v6 = v5 & ~0x6000 | 0x6000 & entry->mItemLevelY << 0xD;
    mBits = v6;
    s32 v7 = v6 & ~0xF8000 | 0xF8000 & entry->mItemX << 0xF;
    mBits = v7;
    s32 v8 = v7 & ~0x1F00000 | 0x1F00000 & entry->mItemY << 0x14;
    mBits = v8;
    s32 v9 = v8 & ~0x2000000 | 0x2000000 & entry->mHasBoots << 0x19;
    mBits = v9;
    mBits = v9 & 0x3FFFFFF | entry->mMedalNum << 0x1A;
    mPlayerName[10] = 0;
    field<s32>(((sead::WSafeString*)name), 0x0) = (s32)data_006F599C;
    ((sead::WSafeString*)name)->mStringTop = &entry->mPlayerName[0];
    s32 length = ((sead::WSafeString*)name)->calcLength();
    if (0xB <= length) length = 0xA;
    memcpy((void*)mPlayerName, (void*)((sead::WSafeString*)name)->cstr(), length << 1);
    mPlayerName[length] = 0;
    s32 v13 = field<s32>(entry, 0x28);
    s32 v14 = field<s32>(entry, 0x2C);
    s32 v16 = field<s32>(entry, 0x30);
    s32 v17 = field<s32>(entry, 0x34);
    s32 v15 = field<s32>(entry, 0x38);
    field<s32>(this, 0x30) = field<s32>(entry, 0x3C);
    field<s32>(this, 0x1C) = v13;
    field<s32>(this, 0x20) = v14;
    field<s32>(this, 0x24) = v16;
    field<s32>(this, 0x28) = v17;
    field<s32>(this, 0x2C) = v15;
}
