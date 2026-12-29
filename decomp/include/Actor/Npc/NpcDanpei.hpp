#pragma once

#include "Actor/Npc/NpcDanpeiStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;
class NpcParam;

// Danpei (Dampe), the gravekeeper of Hyrule.
// 0x994 bytes
class NpcDanpei : public NpcDanpeiStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_FearEnemy = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcDanpei, NpcDanpeiStateBase);
    NpcDanpei(ActorParam* param); // 0050D6C0
    ~NpcDanpei(); // 0050DC18
    virtual void onSpeakStart(); // 00637F48 v64
    virtual void onTalkEnd(); // 0063750C v74
    virtual void updateNpc(); // 0050D4C4 v90
    virtual s32 getHomeAngle(); // 0050D6AC vA8
    bool updateWait(bool looksAtPlayer); // 006376C4
    void enterWait(); // 00637A18
    void executeWait(); // 00637FCC
    void enterWalk(); // 00637AB8
    void executeWalk(); // 00637FDC
    void enterEvent(); // 00637C40
    void executeEvent(); // 0063725C
    void enterEventEnd(); // 00637E54
    void executeEventEnd(); // 00637960
    void exitEventEnd(s32 next); // 00637E50
    void enterHide(); // 006379CC
    void executeHide(); // 00637FC8
    void exitHide(s32 next); // 006379A4
    void enterFearEnemy(); // 0050D698
    void executeFearEnemy(); // 0050D544
    void updateFear(); // 0050D548

    s32 mHomeAngle; // 98C
    u16 mFearCheckTimer; // 990
    u8 mKind; // 992
    u8 unk993[0x1];
};

extern NpcAnimEntry sNpcDanpeiAnimTable[8];
extern NpcParam sNpcDanpeiParam;
