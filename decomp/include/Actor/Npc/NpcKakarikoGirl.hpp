#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// 0x98c bytes
class NpcKakarikoGirl : public NpcStandard
{
public:
    NpcKakarikoGirl(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcKakarikoGirl, NpcStandard);
    ~NpcKakarikoGirl(); // 002CBB7C
    virtual bool updateTalkAction(s32 action); // 002CBB60 v54
    virtual void onTalkEnd(); // 00627F48 v74

};
