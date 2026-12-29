#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"

void ShadowLinkMgr::useItem(ShadowLinkItem item)
{
    ShadowLinkEntry* opponent = mOpponent;
    if (!opponent) return;
    opponent->useItem(item);
}
