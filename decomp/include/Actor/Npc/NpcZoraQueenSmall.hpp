#pragma once

#include "Actor/Npc/NpcZoraQueenSmallStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class Event;

// 0x98c bytes
class NpcZoraQueenSmall : public NpcZoraQueenSmallStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Idle = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcZoraQueenSmall, NpcZoraQueenSmallStateBase);
    NpcZoraQueenSmall(ActorParam* param); // 0033A340
    ~NpcZoraQueenSmall(); // 0033A964
    virtual void init(); // 0033A104 v14
    virtual void onEventCalc(Event* event); // 0033A2F8 v28
    virtual bool isInRange(); // 0033A310 v34
    virtual s32 getAction(ActionInfo* info); // 00552334 v4C
    virtual bool updateTalkAction(s32 action); // 004BEAAC v54
    virtual void updateNpc(); // 0033A130 v90
    void enterWait(); // 00629404
    void executeWait(); // 006299AC
    void enterWalk(); // 006294A4
    void executeWalk(); // 006299BC
    void enterEvent(); // 0062962C
    void executeEvent(); // 00628D30
    void enterEventEnd(); // 00629840
    void executeEventEnd(); // 0062934C
    void exitEventEnd(s32 next); // 0062983C
    void enterHide(); // 006293B8
    void executeHide(); // 006299A8
    void exitHide(s32 next); // 00629390
    void enterIdle(); // 0033A2E4
    void executeIdle(); // 0033A33C
    bool updateWait(bool looksAtPlayer); // 006290B0

};
