#pragma once

#include "Actor/Npc/NpcKinStaStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;
class NpcParam;

// A lost baby Maiamai that can be talked to.
// 0x98c bytes
class NpcKinSta : public NpcKinStaStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Sample = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcKinSta, NpcKinStaStateBase);
    NpcKinSta(ActorParam* param); // 0050DD68
    ~NpcKinSta(); // 0050E1E4
    virtual void updateNpc(); // 0050DC98 v90
    virtual void initJoints(); // 0050DD1C v94
    bool updateWait(bool looksAtPlayer); // 00638564
    void enterWait(); // 006388B8
    void executeWait(); // 00638E60
    void enterWalk(); // 00638958
    void executeWalk(); // 00638E70
    void enterEvent(); // 00638AE0
    void executeEvent(); // 006381E4
    void enterEventEnd(); // 00638CF4
    void executeEventEnd(); // 00638800
    void exitEventEnd(s32 next); // 00638CF0
    void enterHide(); // 0063886C
    void executeHide(); // 00638E5C
    void exitHide(s32 next); // 00638844
    void enterSample(); // 0050DD18
    void executeSample(); // 0050DC94

};

extern NpcAnimEntry sNpcKinStaAnimTable[4];
extern NpcParam sNpcKinStaParam;
