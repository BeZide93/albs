#pragma once

#include "Actor/Npc/NpcGhostGanonStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class NpcParam;

// 0x994 bytes
class NpcGhostGanon : public NpcGhostGanonStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcGhostGanon, NpcGhostGanonStateBase);
    NpcGhostGanon(ActorParam* a1); // 00243F68
    ~NpcGhostGanon(); // 00244344
    virtual void init(); // 00243EC4 v14
    virtual void updateNpc(); // 00243EDC v90
    bool updateWait(bool looksAtPlayer); // 0061A53C
    void enterWait(); // 0061A890
    void executeWait(); // 0061AE38
    void enterWalk(); // 0061A930
    void executeWalk(); // 0061AE48
    void enterEvent(); // 0061AAB8
    void executeEvent(); // 0061A1BC
    void enterEventEnd(); // 0061ACCC
    void executeEventEnd(); // 0061A7D8
    void exitEventEnd(s32 next); // 0061ACC8
    void enterHide(); // 0061A844
    void executeHide(); // 0061AE34
    void exitHide(s32 next); // 0061A81C

    s32 unk98C; // 98C
    u16 unk990; // 990
    u8 unk992[0x2];
};

extern sead::SafeString sNpcGhostGanonSubModelJointName;
extern NpcParam sNpcGhostGanonParam;
