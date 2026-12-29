#pragma once

#include "Actor/Npc/NpcShopManMagicCommon.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9ec bytes
class NpcShopManMagic : public NpcShopManMagicCommon
{
public:
    SEAD_RTTI_OVERRIDE(NpcShopManMagic, NpcShopManMagicCommon);
    NpcShopManMagic(ActorParam* param); // 002CBB94
    ~NpcShopManMagic(); // 002CBCD8

};
