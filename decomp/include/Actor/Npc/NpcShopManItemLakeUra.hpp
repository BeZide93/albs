#pragma once

#include "Actor/Npc/NpcShopManItemCommon.hpp"
#include "Actor/ShopKind.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9d8 bytes
class NpcShopManItemLakeUra : public NpcShopManItemCommon
{
public:
    NpcShopManItemLakeUra(ActorParam* param, ShopKind shopKind) : NpcShopManItemCommon(param, shopKind) {}
    SEAD_RTTI_OVERRIDE(NpcShopManItemLakeUra, NpcShopManItemCommon);
    ~NpcShopManItemLakeUra(); // 0039BF48

};
