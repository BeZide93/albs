#include "Actor/Npc/NpcShopManGoldenBee.hpp"

#include "Actor/Npc/NpcBase.hpp"
#include "Types.hpp"

bool NpcShopManGoldenBee::updateTalkAction(s32 action)
{
    return true;
}

s32 NpcShopManGoldenBee::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 v2;
    if (branch == 0 && NpcBase::hasEmptyBottle()) {
        v2 = 0;
    } else {
        v2 = 1;
    }
    return v2;
}

NpcShopManGoldenBee::~NpcShopManGoldenBee()
{

}
