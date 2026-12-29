#include "Net/ShadowLinkRewardRank.hpp"

#include "Types.hpp"

// 0 to 3, for rewards from 400, 700 and 999 rupees on.
s32 getShadowLinkRewardRank(s32 reward)
{
    return reward >= 0x3E7 ? 3 : (reward >= 0x2BC ? 2 : (reward >= 0x190 ? 1 : 0));
}
