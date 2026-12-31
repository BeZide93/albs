#pragma once

#include "Actor/Npc/NpcShopManItemCommon.hpp"
#include "Actor/ShopKind.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9d8 bytes
class NpcShopManItemLake : public NpcShopManItemCommon
{
public:
    NpcShopManItemLake(ActorParam* param, ShopKind shopKind) : NpcShopManItemCommon(param, shopKind) {}
    SEAD_RTTI_OVERRIDE(NpcShopManItemLake, NpcShopManItemCommon);
    ~NpcShopManItemLake(); // 0035DEF0

};
