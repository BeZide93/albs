#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0x994 bytes
class NpcBlacksmithWife : public NpcStandard
{
public:
    NpcBlacksmithWife();
    SEAD_RTTI_OVERRIDE(NpcBlacksmithWife, NpcStandard);
    ~NpcBlacksmithWife(); // 00339C0C
    virtual bool updateTalkAction(s32 action); // 00339B54 v54
    virtual void onTalkEnd(); // 00339BD8 v74

    xlink::HandleELink mNoticeEffect; // 98C
};
