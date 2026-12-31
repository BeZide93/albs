#include "Net/ShadowLinkMgrOpponent.hpp"

#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Types.hpp"

const char16* ShadowLinkMgr::getOpponentUserName()
{
    ShadowLinkEntry* opponent = mOpponent;
    return opponent ? &opponent->mUserName[0] : (const char16*)data_00712510;
}

s32 ShadowLinkMgr::getOpponentMedalNum()
{
    ShadowLinkEntry* opponent = mOpponent;
    if (opponent) opponent = (ShadowLinkEntry*)(s8)opponent->mMedalNum;
    return (s32)opponent;
}

const char16* ShadowLinkMgr::getOpponentPlayerName()
{
    ShadowLinkEntry* opponent = mOpponent;
    return opponent ? &opponent->mPlayerName[0] : (const char16*)data_00712510;
}
