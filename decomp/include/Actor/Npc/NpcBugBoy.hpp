#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// Takes the bee or the golden bee out of the bottle when Link has sold it.
// 0x98c bytes
class NpcBugBoy : public NpcStandard
{
public:
    NpcBugBoy(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcBugBoy, NpcStandard);
    ~NpcBugBoy(); // 0050D4B8
    virtual bool updateTalkAction(s32 action); // 0050D480 v54

};
