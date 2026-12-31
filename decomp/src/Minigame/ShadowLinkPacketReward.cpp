#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkPacket.hpp"
#include "Types.hpp"

s32 ShadowLinkPacket::getReward()
{
    ShadowLinkEntry entry(this);
    return entry.getReward();
}
