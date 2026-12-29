#include "Net/ShadowLinkEntry.hpp"

#include "Net/ShadowLinkBottleItem.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ShadowLinkEntry::useItem(ShadowLinkItem item)
{
    if (isShadowLinkItemConsumable(item)) {
        s32 newItem = isShadowLinkBottleItem(item);
        if (mItemX != item) {
            if (mItemY == item) {
                if (newItem != 0) newItem = 0xD;
                mItemY = (ShadowLinkItem)newItem;
                mItemLevelY = 1;
            }
        } else {
            if (newItem != 0) newItem = 0xD;
            mItemX = (ShadowLinkItem)newItem;
            mItemLevelX = 1;
        }
    }
}

void ShadowLinkEntry::setUserName(const char16* name)
{
    s32 string[1];
    mIsUserNameBad = false;
    mUserName[10] = 0;
    ((void (*)(s32))data_006F59A4)((s32)string);
    s32 length = sead::WSafeString::calcLength(name);
    if (0xB <= length) length = 0xA;
    ((void (*)(s32))data_006F59A4)((s32)string);
    memcpy((void*)mUserName, (void*)name, length << 1);
    mUserName[length] = 0;
}

void ShadowLinkEntry::setPlayerName(const char16* name)
{
    s32 string[1];
    mPlayerName[10] = 0;
    ((void (*)(s32))data_006F59A4)((s32)string);
    s32 length = sead::WSafeString::calcLength(name);
    if (0xB <= length) length = 0xA;
    ((void (*)(s32))data_006F59A4)((s32)string);
    memcpy((void*)mPlayerName, (void*)name, length << 1);
    mPlayerName[length] = 0;
}
