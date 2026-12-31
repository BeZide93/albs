#pragma once

#include "Actor/Npc/NpcShopManItemCommon.hpp"
#include "Actor/ShopKind.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9d8 bytes
class NpcShopManItem : public NpcShopManItemCommon
{
public:
    NpcShopManItem(ActorParam* param, ShopKind shopKind) : NpcShopManItemCommon(param, shopKind) {}
    SEAD_RTTI_OVERRIDE(NpcShopManItem, NpcShopManItemCommon);
    ~NpcShopManItem(); // 00286100

};
