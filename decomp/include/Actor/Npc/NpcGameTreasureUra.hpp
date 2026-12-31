#pragma once

#include "Actor/Npc/NpcGameTreasureBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;

// 0xa00 bytes
class NpcGameTreasureUra : public NpcGameTreasureBase
{
public:
    NpcGameTreasureUra(ActorParam* param) : NpcGameTreasureBase(param), mLastItem(8) {}
    SEAD_RTTI_OVERRIDE(NpcGameTreasureUra, NpcGameTreasureBase);
    ~NpcGameTreasureUra(); // 0035DEE4
    virtual void createItems(); // 0035DDF4 vB0
    virtual void updateItems(); // 0035DE9C vB4
    virtual void startGame(); // 0035DE80 vB8
    virtual bool startEndTalk(); // 0035DED8 vBC

    u16 mLastItem; // 9FC
    u8 unk9FE[0x2];
};

extern sead::SafeString sNpcGameTreasureUraEndTalkLabel;
