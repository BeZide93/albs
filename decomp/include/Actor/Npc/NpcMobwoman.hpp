#pragma once

#include "Actor/Npc/NpcMobwomanStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// An ordinary woman, the same model for many places.
// 0x98c bytes
class NpcMobwoman : public NpcMobwomanStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcMobwoman, NpcMobwomanStateBase);
    NpcMobwoman(ActorParam* param); // 00186188
    ~NpcMobwoman(); // 00186568
    virtual void updateNpc(); // 00186108 v90
    bool updateWait(bool looksAtPlayer); // 00613080
    void enterWait(); // 006133D4
    void executeWait(); // 0061397C
    void enterWalk(); // 00613474
    void executeWalk(); // 0061398C
    void enterEvent(); // 006135FC
    void executeEvent(); // 00612D00
    void enterEventEnd(); // 00613810
    void executeEventEnd(); // 0061331C
    void exitEventEnd(s32 next); // 0061380C
    void enterHide(); // 00613388
    void executeHide(); // 00613978
    void exitHide(s32 next); // 00613360

};
