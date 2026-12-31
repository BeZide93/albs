#pragma once

#include "Actor/Npc/NpcTreasureHunter.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x98c bytes
class NpcTreasureHunterLight : public NpcTreasureHunter
{
public:
    NpcTreasureHunterLight(ActorParam* param) : NpcTreasureHunter(param) {}
    SEAD_RTTI_OVERRIDE(NpcTreasureHunterLight, NpcTreasureHunter);
    ~NpcTreasureHunterLight(); // 003A55DC

};
