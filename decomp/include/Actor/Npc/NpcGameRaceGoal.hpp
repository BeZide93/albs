#pragma once

#include "Actor/Npc/NpcGameRace.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// Waits at the goal of the race and tells the time.
// 0x99c bytes
class NpcGameRaceGoal : public NpcGameRace
{
public:
    NpcGameRaceGoal(ActorParam* param) : NpcGameRace(param) {}
    SEAD_RTTI_OVERRIDE(NpcGameRaceGoal, NpcGameRace);
    ~NpcGameRaceGoal(); // 002CBA3C
    virtual bool updateTalkAction(s32 action); // 002CB878 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 002CB9B8 v58

};
