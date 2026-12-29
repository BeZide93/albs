#pragma once

#include "Actor/Npc/NpcThiefKind.hpp"
#include "Actor/Npc/NpcThiefStateBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;
class NpcParam;
class Rail;

// A thief of Lorule. One of them runs off along one of three rails when the player comes close.
// 0x9cc bytes
class NpcThief : public NpcThiefStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_EscapeWait = 5,
        cState_GoRail = 6,
        cState_Escape = 7,
        cState_EscapeSurprise = 8,
        cState_EscapeHide = 9,
    };

    SEAD_RTTI_OVERRIDE(NpcThief, NpcThiefStateBase);
    NpcThief(ActorParam* param); // 004DD410
    ~NpcThief(); // 004DDB54
    virtual bool updateTalkAction(s32 action); // 004DCAF4 v54
    virtual void updateNpc(); // 004DCCE0 v90
    bool updateWait(bool looksAtPlayer); // 006358B4
    void enterWait(); // 00635C08
    void executeWait(); // 006361B0
    void enterWalk(); // 00635CA8
    void executeWalk(); // 006361C0
    void enterEvent(); // 00635E30
    void executeEvent(); // 00635520
    void enterEventEnd(); // 00636044
    void executeEventEnd(); // 00635B50
    void exitEventEnd(s32 next); // 00636040
    void enterHide(); // 00635BBC
    void executeHide(); // 006361AC
    void exitHide(s32 next); // 00635B94
    void enterEscapeWait(); // 004DD380
    void executeEscapeWait(); // 004DCE20
    void enterGoRail(); // 004DD038
    void executeGoRail(); // 006356E0
    void enterEscape(); // 004DCFDC
    void executeEscape(); // 004DCC50
    void enterEscapeSurprise(); // 004DD3D4
    void executeEscapeSurprise(); // 004DD2D4
    void exitEscapeSurprise(s32 next); // 004DD3B8
    void enterEscapeHide(); // 004DD304
    void executeEscapeHide(); // 004DCD98
    bool isFarFromCamera(sead::Vector3f* position, bool isNearer); // 004DD20C

    Rail* mEscapeRail; // 98C
    f32 unk990; // 990
    f32 unk994; // 994
    f32 unk998; // 998
    sead::Vector3f mStepBackPosition; // 99C
    s32 unk9A8; // 9A8
    s32 unk9AC; // 9AC
    f32 unk9B0; // 9B0
    f32 unk9B4; // 9B4
    u16 unk9B8; // 9B8
    u16 mHideFrames; // 9BA
    NpcThiefKind mKind; // 9BC
    u8 unk9BD; // 9BD
    u8 unk9BE; // 9BE
    u8 unk9BF; // 9BF
    u8 unk9C0; // 9C0
    u8 mEscapeRailPoint; // 9C1
    bool mHasStartedEscape; // 9C2
    bool mIsChaseOn; // 9C3
    s16 mEscapeRails[3]; // 9C4
    u8 unk9CA[0x2];
};

extern NpcAnimEntry sNpcThiefAnimTable[11];
extern NpcParam sNpcThiefParam;
