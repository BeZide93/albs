#pragma once

#include "Actor/Npc/NpcTreasureHunter.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x98c bytes
class NpcTreasureHunterDark : public NpcTreasureHunter
{
public:
    NpcTreasureHunterDark(ActorParam* param) : NpcTreasureHunter(param) {}
    SEAD_RTTI_OVERRIDE(NpcTreasureHunterDark, NpcTreasureHunter);
    ~NpcTreasureHunterDark(); // 0039C614

};
