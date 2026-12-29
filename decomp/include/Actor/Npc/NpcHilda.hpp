#pragma once

#include "Actor/Npc/NpcHildaStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// Hilda. args[3]: 0 or 2 with her staff in her hand, 1 without it.
// 0x98c bytes
class NpcHilda : public NpcHildaStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcHilda, NpcHildaStateBase);
    NpcHilda(ActorParam* param); // 004D9DF8
    ~NpcHilda(); // 004DA284
    virtual void updateNpc(); // 004D9D6C v90
    bool updateWait(bool looksAtPlayer); // 00632C84
    void enterWait(); // 00632FD8
    void executeWait(); // 00633580
    void enterWalk(); // 00633078
    void executeWalk(); // 00633590
    void enterEvent(); // 00633200
    void executeEvent(); // 00632904
    void enterEventEnd(); // 00633414
    void executeEventEnd(); // 00632F20
    void exitEventEnd(s32 next); // 00633410
    void enterHide(); // 00632F8C
    void executeHide(); // 0063357C
    void exitHide(s32 next); // 00632F64

};
