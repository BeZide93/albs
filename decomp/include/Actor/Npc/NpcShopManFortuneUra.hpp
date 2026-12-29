#pragma once

#include "Actor/Npc/NpcFortuneBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// The fortune teller of Lorule.
// 0xa2c bytes
class NpcShopManFortuneUra : public NpcFortuneBase
{
public:
    NpcShopManFortuneUra(ActorParam* param) : NpcFortuneBase(param) {}
    SEAD_RTTI_OVERRIDE(NpcShopManFortuneUra, NpcFortuneBase);
    ~NpcShopManFortuneUra(); // 003891D4

};
