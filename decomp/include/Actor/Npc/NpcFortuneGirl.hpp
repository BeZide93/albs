#pragma once

#include "Actor/Npc/NpcFortuneBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0xa2c bytes
class NpcFortuneGirl : public NpcFortuneBase
{
public:
    NpcFortuneGirl(ActorParam* param) : NpcFortuneBase(param) {}
    SEAD_RTTI_OVERRIDE(NpcFortuneGirl, NpcFortuneBase);
    ~NpcFortuneGirl(); // 002835C4

};
