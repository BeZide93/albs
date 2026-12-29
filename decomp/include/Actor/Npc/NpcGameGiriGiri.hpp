#pragma once

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9d4 bytes
class NpcGameGiriGiri : public NpcGameGiriGiriBase
{
public:
    NpcGameGiriGiri(ActorParam* param) : NpcGameGiriGiriBase(param) {}
    SEAD_RTTI_OVERRIDE(NpcGameGiriGiri, NpcGameGiriGiriBase);
    ~NpcGameGiriGiri(); // 002CB86C

};
