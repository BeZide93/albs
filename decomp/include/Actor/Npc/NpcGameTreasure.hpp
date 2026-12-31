#pragma once

#include "Actor/Npc/NpcGameTreasureBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9fc bytes
class NpcGameTreasure : public NpcGameTreasureBase
{
public:
    NpcGameTreasure(ActorParam* param) : NpcGameTreasureBase(param) {}
    SEAD_RTTI_OVERRIDE(NpcGameTreasure, NpcGameTreasureBase);
    ~NpcGameTreasure(); // 002CBB54
    virtual void createItems(); // 002CBAB8 vB0
    virtual void startGame(); // 002CBB2C vB8
    virtual bool startEndTalk(); // 002CBB48 vBC

};
