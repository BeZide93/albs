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
