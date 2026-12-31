#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// 0x98c bytes
class NpcDressWoman : public NpcStandard
{
public:
    NpcDressWoman(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcDressWoman, NpcStandard);
    ~NpcDressWoman(); // 00243EB8
    virtual bool updateTalkAction(s32 action); // 00243E8C v54

};
