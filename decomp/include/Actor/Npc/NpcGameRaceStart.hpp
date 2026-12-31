#pragma once

#include "Actor/Npc/NpcGameRace.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// Starts the Hyrule Hotfoot race: level 0 the easy one, 1 the hard one, 2 against the own record.
// 0x99c bytes
class NpcGameRaceStart : public NpcGameRace
{
public:
    NpcGameRaceStart(ActorParam* param) : NpcGameRace(param) {}
    SEAD_RTTI_OVERRIDE(NpcGameRaceStart, NpcGameRace);
    ~NpcGameRaceStart(); // 0030F99C
    virtual bool updateTalkAction(s32 action); // 0030F808 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 0030F86C v58
    virtual void onSpeakStart(); // 00610D44 v64

};
