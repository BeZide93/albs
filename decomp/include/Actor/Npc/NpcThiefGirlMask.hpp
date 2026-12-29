#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// 0x98c bytes
class NpcThiefGirlMask : public NpcStandard
{
public:
    NpcThiefGirlMask(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcThiefGirlMask, NpcStandard);
    ~NpcThiefGirlMask(); // 003142C8

};
