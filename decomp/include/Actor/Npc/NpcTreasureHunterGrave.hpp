#pragma once

#include "Actor/Npc/NpcTreasureHunter.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x98c bytes
class NpcTreasureHunterGrave : public NpcTreasureHunter
{
public:
    NpcTreasureHunterGrave(ActorParam* param) : NpcTreasureHunter(param) {}
    SEAD_RTTI_OVERRIDE(NpcTreasureHunterGrave, NpcTreasureHunter);
    ~NpcTreasureHunterGrave(); // 003A55D0

};
