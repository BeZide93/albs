#pragma once

#include "Actor/Npc/NpcShopManItemCommon.hpp"
#include "Actor/ShopKind.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9d8 bytes
class NpcShopManStallkeeper : public NpcShopManItemCommon
{
public:
    NpcShopManStallkeeper(ActorParam* param, ShopKind shopKind) : NpcShopManItemCommon(param, shopKind) {}
    SEAD_RTTI_OVERRIDE(NpcShopManStallkeeper, NpcShopManItemCommon);
    ~NpcShopManStallkeeper(); // 0039BF54

};
