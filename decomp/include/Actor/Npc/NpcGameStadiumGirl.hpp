#pragma once

#include "Actor/Npc/NpcGameStadiumBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x98c bytes
class NpcGameStadiumGirl : public NpcGameStadiumBase
{
public:
    NpcGameStadiumGirl(ActorParam* param, s32 firstState, s8 runAnim) : NpcGameStadiumBase(param, firstState, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcGameStadiumGirl, NpcGameStadiumBase);
    ~NpcGameStadiumGirl(); // 0035DD78

};
