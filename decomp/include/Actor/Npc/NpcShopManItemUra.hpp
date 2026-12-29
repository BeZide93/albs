#pragma once

#include "Actor/Npc/NpcShopManItemCommon.hpp"
#include "Actor/ShopKind.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9d8 bytes
class NpcShopManItemUra : public NpcShopManItemCommon
{
public:
    NpcShopManItemUra(ActorParam* param, ShopKind shopKind) : NpcShopManItemCommon(param, shopKind) {}
    SEAD_RTTI_OVERRIDE(NpcShopManItemUra, NpcShopManItemCommon);
    ~NpcShopManItemUra(); // 0033A0F8

};
