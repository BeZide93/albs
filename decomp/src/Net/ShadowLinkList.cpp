#include "Net/ShadowLinkSaveData.hpp"

#include "Actor/Npc/NpcCrossOldMan.hpp"
#include "Library/ProfanityFilter.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Net/ShadowLinkListSaveData.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u8 data_006EFD44[];

void ShadowLinkList::load(ShadowLinkListSaveData* data)
{
    s32 i = 0;
    s32 v = i;
    s32 v2 = i;
    do {
        ShadowLinkSaveData* shadowLinkSaveData = &data->mEntries[i];
        mEntries[v].mRoom = -1;
        mEntries[v].mIsNew = v2;
        if (shadowLinkSaveData->mRoom >= 0) {
            ShadowLinkEntry* shadowLinkEntry = &mEntries[v];
            if (checkShadowLinkSaveData(shadowLinkSaveData, false) == 0) {
                shadowLinkEntry->load(shadowLinkSaveData);
            } else {
                shadowLinkEntry->mRoom = -1;
            }
        }
        ShadowLinkEntry* shadowLinkEntry2 = &mEntries[v];
        if (shadowLinkEntry2->mRoom < 0) {
            shadowLinkEntry2->mRoom = -1;
            mEntries[v].mIsNew = v2;
        }
        v++;
        i++;
    } while (v != 0x14);
}

ShadowLinkList::ShadowLinkList()
{
    s32 v2 = 0;
    s32 v3 = v2;
    do {
        if (v2 < 0x14) {
            bool isNew = mEntries[v3].mIsNew;
            s32 room = (u8)mEntries[v3].mRoom;
            loadMadeUpEntry(&mEntries[v3], v2);
            mEntries[v3].mRoom = room;
            mEntries[v3].mIsNew = isNew;
        }
        v3++;
        v2 = (s8)(v2 + 1);
    } while (v3 != 0x14);
}

void ShadowLinkEntry::load(ShadowLinkSaveData* data)
{
    setProfile(data);
    mHasBadgeBee = (u32)(data->mFlags & 0x8000) >> 0xF;
    mHasGanbariPowerUp = (u32)(data->mFlags & 0x2000) >> 0xD;
    mHasPowerUpSword = (u32)(data->mFlags & 0x1000) >> 0xC;
    mIsNew = (u32)(data->mFlags & 0x4000) >> 0xE;
    mRoom = (u8)data->mRoom;
}

bool ShadowLinkEntry::fillBottle(ShadowLinkItem item)
{
    switch (item - 0x12) {
    case 0: case 1: case 2: case 5: case 6: case 7:
        if (mItemY == cShadowLinkItem_EmptyBottle) {
            mItemY = item;
            mItemLevelY = 1;
        } else {
            if (mItemX != cShadowLinkItem_EmptyBottle) break;
            mItemX = item;
            mItemLevelX = 1;
        }
        return true;
    case 3: case 4: default:
        break;
    }
    return false;
}

void ShadowLinkEntry::setProfile(ShadowLinkSaveData* data)
{
    s32 wSafeString[3];
    field<s32>(this, 0x0) = 0;
    field<s32>(this, 0x4) = 0;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    field<s32>(this, 0x10) = 0;
    field<s32>(this, 0x14) = 0;
    field<s32>(this, 0x18) = 0;
    field<s32>(this, 0x1C) = 0;
    field<s32>(this, 0x20) = 0;
    field<s32>(this, 0x24) = 0;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    field<s32>(this, 0x30) = 0;
    field<s32>(this, 0x34) = 0;
    field<s32>(this, 0x38) = 0;
    field<s32>(this, 0x3C) = 0;
    mRoom = -1;
    mItemLevelX = 1;
    mItemLevelY = 1;
    mItemX = cShadowLinkItem_None;
    mItemY = cShadowLinkItem_None;
    mHasBoots = (data->mBits & 0x2000000) >> 0x19;
    mMedalNum = data->mBits >> 0x1A;
    mLife = data->mBits << 0x1B >> 0x19;
    mSwordLevel = data->mBits << 0x19 >> 0x1E;
    mShieldLevel = data->mBits << 0x17 >> 0x1E;
    mClothesLevel = data->mBits << 0x15 >> 0x1E;
    mItemLevelX = data->mBits << 0x13 >> 0x1E;
    mItemLevelY = data->mBits << 0x11 >> 0x1E;
    mItemX = (ShadowLinkItem)(data->mBits << 0xC >> 0x1B);
    mItemY = (ShadowLinkItem)(data->mBits << 7 >> 0x1B);
    mPlayerName[10] = 0;
    ((sead::WSafeString*)wSafeString)->mStringTop = &data->mPlayerName[0];
    field<s32>(((sead::WSafeString*)wSafeString), 0x0) = (s32)data_006F599C;
    s32 v = ((sead::WSafeString*)wSafeString)->calcLength();
    if (0xB <= v) v = 0xA;
    memcpy((void*)mPlayerName, (void*)((sead::WSafeString*)wSafeString)->cstr(), v << 1);
    mPlayerName[v] = 0;
    mUserName[10] = 0;
    ((sead::WSafeString*)wSafeString)->mStringTop = &data->mUserName[0];
    field<s32>(((sead::WSafeString*)wSafeString), 0x0) = (s32)data_006F599C;
    s32 v4 = ((sead::WSafeString*)wSafeString)->calcLength();
    if (0xB <= v4) v4 = 0xA;
    memcpy((void*)mUserName, (void*)((sead::WSafeString*)wSafeString)->cstr(), v4 << 1);
    mUserName[v4] = 0;
    mIsUserNameBad = data->mIsUserNameBad;
}

s32 checkShadowLinkName(const sead::SafeString& name)
{
    u32 b10;
    const char16* bc;
    s32 v2;
    if (countNumbers((const char16*)name.cstr()) > 5) {
        v2 = 2;
    } else {
        nn::ngc::ProfanityFilter profanityFilter;
        profanityFilter.initialize(sSceneMgr->mProfanityFilterWork);
        bc = (const char16*)name.cstr();
        b10 = 0;
        profanityFilter.nn::ngc::ProfanityFilter::checkProfanityWords(&b10, 0, &bc, 1);
        profanityFilter.finalize();
        s32 v10 = b10;
        field<s32>(&profanityFilter, 0x0) = (s32)data_006EFD44;
        if (v10 == 0) {
            profanityFilter.finalize();
            ((nn::os::SharedMemoryBlock*)((u8*)&profanityFilter + 0x4))->freeInHeap();
            return 0;
        }
        profanityFilter.finalize();
        ((nn::os::SharedMemoryBlock*)((u8*)&profanityFilter + 0x4))->freeInHeap();
        v2 = 1;
    }
    return v2;
}

s32 checkShadowLinkSaveData(ShadowLinkSaveData* data, bool checksNames)
{
    if (data->mRoom < -1) return 1;
    return checkShadowLinkProfile(data, checksNames);
}

// An item only has a level where the game has several of it.
static bool isItemWrong(u32 item, u32 level)
{
    return level != 1 && item != cShadowLinkItem_None && isShadowLinkItemLevelless((ShadowLinkItem)item);
}

s32 checkShadowLinkProfile(ShadowLinkSaveData* data, bool checksNames)
{
    enum { cResult_Good = 0, cResult_WrongValue = 1, cResult_BadName = 2 };

    u32 bits = data->mBits;
    if ((bits & 0x1F) - 3 >= 18) return cResult_WrongValue;
    if ((bits >> 7 & 3) > 2 || (bits >> 9 & 3) > 2 || (bits >> 11 & 3) > 2 || (bits >> 13 & 3) > 2) return cResult_WrongValue;
    if ((bits >> 15 & 0x1F) > cShadowLinkItem_MilkMatured || (bits >> 20 & 0x1F) > cShadowLinkItem_MilkMatured) return cResult_WrongValue;
    if (isItemWrong(bits >> 15 & 0x1F, bits >> 11 & 3)) return cResult_WrongValue;
    if (isItemWrong(data->mBits >> 20 & 0x1F, data->mBits >> 13 & 3)) return cResult_WrongValue;
    if (data->mBits >> 26 > 50) return cResult_WrongValue;

    if (data->mIsUserNameBad) return cResult_BadName;
    if (!checksNames) return cResult_Good;
    sead::WFixedSafeString<11> name;
    sead::WSafeString playerName(data->mPlayerName);
    s32 length = playerName.calcLength();
    if (length >= name.mBufferSize) length = name.mBufferSize - 1;
    memcpy(name.mBuffer, playerName.cstr(), length * sizeof(char16));
    name.mBuffer[length] = L'\0';
    return checkShadowLinkName((const sead::SafeString&)name) != 0 ? cResult_BadName : cResult_Good;
}
