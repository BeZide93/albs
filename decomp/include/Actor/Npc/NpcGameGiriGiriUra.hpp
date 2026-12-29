#pragma once

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9d4 bytes
class NpcGameGiriGiriUra : public NpcGameGiriGiriBase
{
public:
    NpcGameGiriGiriUra(ActorParam* param) : NpcGameGiriGiriBase(param) {}
    SEAD_RTTI_OVERRIDE(NpcGameGiriGiriUra, NpcGameGiriGiriBase);
    ~NpcGameGiriGiriUra(); // 0035D6FC

};
