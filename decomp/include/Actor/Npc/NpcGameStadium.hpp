#pragma once

#include "Actor/Npc/NpcGameStadiumBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x98c bytes
class NpcGameStadium : public NpcGameStadiumBase
{
public:
    NpcGameStadium(ActorParam* param, s32 firstState, s8 runAnim) : NpcGameStadiumBase(param, firstState, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcGameStadium, NpcGameStadiumBase);
    ~NpcGameStadium(); // 00283B94

};
