#pragma once

#include "Actor/Npc/NpcGameTreasureStateBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Event/NpcGameTreasureEmptyEvent.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Event;

// Owner of the game in which treasure chests are opened. Puts the chests at the points of the room's first rail and shuffles what is in them.
// 0x9fc bytes
class NpcGameTreasureBase : public NpcGameTreasureStateBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcGameTreasureBase, NpcGameTreasureStateBase);
    NpcGameTreasureBase(ActorParam* param); // 003734F8
    ~NpcGameTreasureBase(); // 00373A60
    virtual void init(); // 0037307C v14
    virtual void onRoomLeave(s32 kind, s32 roomParity); // 00372FD8 v24
    virtual void onEventCalc(Event* event); // 00373394 v28
    virtual bool updateTalkAction(s32 action); // 00372FFC v54
    virtual void updateNpc(); // 00373228 v90
    virtual void createItems(); // 00373318 vB0
    virtual void updateItems(); // 00373320 vB4
    virtual void startGame(); // 0037331C vB8
    virtual bool startEndTalk(); // 0037344C vBC
    void returnToStart(); // 004C170C
    bool updateWait(bool looksAtPlayer); // 0062C09C
    void executeEvent(); // 0062BD1C
    void executeEventEnd(); // 0062C338
    void exitHide(s32 next); // 0062C37C
    void enterHide(); // 0062C3A4
    void enterWait(); // 0062C3F0
    void enterWalk(); // 0062C490
    void enterEvent(); // 0062C618
    void exitEventEnd(s32 next); // 0062C828
    void enterEventEnd(); // 0062C82C
    void executeHide(); // 0062CB88
    void executeWait(); // 0062CB8C
    void executeWalk(); // 0062CB9C
    void executeIdle(); // 003734F4
    void enterWaitCounting(); // 00373468
    void executeWaitCounting(); // 00373364
    void executeCountFinish(); // 00373328
    void executeEmptyEvent(); // 00373324
    void enterFinishEvent(); // 00373464
    void executeFinishEvent(); // 0037332C
    void exitFinishEvent(s32 next); // 00373454

    StateMachine<NpcGameTreasureBase> mGameStateMachine; // 98C
    sead::PtrArrayImpl mItems; // 9B0
    NpcGameTreasureEmptyEvent mEvent; // 9BC
    Timer mCountTimer; // 9F0
};
