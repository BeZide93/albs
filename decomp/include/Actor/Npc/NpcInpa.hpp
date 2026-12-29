#pragma once

#include "Actor/Npc/NpcInpaStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class NpcParam;

// 0x98c bytes
class NpcInpa : public NpcInpaStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcInpa, NpcInpaStateBase);
    NpcInpa(ActorParam* param); // 004C1E5C
    ~NpcInpa(); // 004C22AC
    virtual void onEventCalc(Event* event); // 004C1E44 v28
    virtual bool updateTalkAction(s32 action); // 004C1DAC v54
    virtual void updateNpc(); // 004C1DC4 v90
    bool updateWait(bool looksAtPlayer); // 00631DF0
    void enterWait(); // 00632144
    void executeWait(); // 006326EC
    void enterWalk(); // 006321E4
    void executeWalk(); // 006326FC
    void enterEvent(); // 0063236C
    void executeEvent(); // 00631A70
    void enterEventEnd(); // 00632580
    void executeEventEnd(); // 0063208C
    void exitEventEnd(s32 next); // 0063257C
    void enterHide(); // 006320F8
    void executeHide(); // 006326E8
    void exitHide(s32 next); // 006320D0

};

extern NpcParam sNpcInpaParam;
