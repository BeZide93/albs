#pragma once

#include "Actor/Item/BottleContent.hpp"
#include "Event/CatchInsectEventActionDelegate.hpp"
#include "Event/CatchInsectEventBranchDelegate.hpp"
#include "Event/MessageEvent.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CatchInsectEvent;
struct S_0037D1DC;

// 0x4 bytes, as far as is known
struct S_0037D1DC
{
    s32 unk0; // 0
};

// Asks what to do with something that the player caught in the net: into a bottle, or let it go.
// 0x2f8 bytes
class CatchInsectEvent : public MessageEvent
{
public:
    SEAD_RTTI_OVERRIDE(CatchInsectEvent, MessageEvent);
    CatchInsectEvent(); // 002FCFC8
    ~CatchInsectEvent(); // 002BE9FC
    virtual void start(); // 002309F8 v10
    bool onFlowEvent(s32 kind); // 002FCDE0
    s32 evaluateBranch(s32 branchNum, s32 branch); // 002FCF0C

    BottleContent mContent; // 2CC
    s32 mItemId; // 2D0
    u8 unk2D4; // 2D4
    u8 unk2D5; // 2D5
    u8 unk2D6[0x2];
    CatchInsectEventBranchDelegate mBranchDelegate; // 2D8
    CatchInsectEventActionDelegate mActionDelegate; // 2E8
};
