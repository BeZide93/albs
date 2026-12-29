#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// 0x98c bytes
class NpcMiddleLadyUra : public NpcStandard
{
public:
    NpcMiddleLadyUra(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcMiddleLadyUra, NpcStandard);
    ~NpcMiddleLadyUra(); // 0030FA18

};
