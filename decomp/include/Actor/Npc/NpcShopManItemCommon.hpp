#pragma once

#include "Actor/Npc/NpcShopManItemBase.hpp"
#include "Actor/ShopKind.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class Event;

// What the item shops of both worlds and the stall have in common: how each of their goods is sold.
// 0x9d8 bytes, as far as is known
class NpcShopManItemCommon : public NpcShopManItemBase
{
public:
    NpcShopManItemCommon(ActorParam* param, ShopKind shopKind) : NpcShopManItemBase(param, shopKind) {}
    SEAD_RTTI_OVERRIDE(NpcShopManItemCommon, NpcShopManItemBase);
    virtual void onEventCalc(Event* event); // 00374974 v28
    virtual bool updateTalkAction(s32 action); // 003746A4 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 00374814 v58
    virtual void updateNpc(); // 006539CC v90

};
