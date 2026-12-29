#pragma once

#include "Actor/Npc/NpcHintGhostStateBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class Event;
class NpcHintGhost;
struct S_0030DCCC;
struct S_0034B258_0;
struct S_00547724;
struct S_00547724_0;

// 0x48 bytes, as far as is known
struct S_0034B258_0
{
    u8 unk0[0x44];
    s32 unk44; // 44
};

// 0x20 bytes, as far as is known
struct S_0030DCCC
{
    s32 unk0; // 0
    u8 unk4[0x14];
    s32 unk18; // 18
    u8 unk1C[0x4];
};

// 0x4 bytes, as far as is known
struct S_00547724
{
    S_00547724_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00547724_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// A ghost that only shows while the hint glasses are used and sells a hint for Play Coins.
// 0xba4 bytes
class NpcHintGhost : public NpcHintGhostStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Disappear = 5,
        cState_DisappearWait = 6,
        cState_Appear = 7,
        cState_EventFlagWait = 8,
    };

    SEAD_RTTI_OVERRIDE(NpcHintGhost, NpcHintGhostStateBase);
    NpcHintGhost(ActorParam* param); // 001CBA18
    ~NpcHintGhost(); // 001CC1A4
    virtual void onEventCalc(Event* event); // 001CB860 v28
    virtual s32 getAction(ActionInfo* info); // 0052C728 v4C
    virtual s32 startAction(ActionInfo* info); // 001CB3B4 v50
    virtual bool updateTalkAction(s32 action); // 001CB400 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 001CB5C0 v58
    virtual s32 getTalkPosition(sead::Vector3f* out); // 0052C784 v60
    virtual void onSpeakStart(); // 001CB9C8 v64
    virtual void onTalkEnd(); // 001CB784 v74
    virtual void updateNpc(); // 001CB680 v90
    virtual void initJoints(); // 001CB93C v94
    bool updateWait(bool looksAtPlayer); // 00617980
    void enterWait(); // 00617CD4
    void executeWait(); // 0061827C
    void enterWalk(); // 00617D74
    void executeWalk(); // 0061828C
    void enterEvent(); // 00617EFC
    void executeEvent(); // 00617600
    void enterEventEnd(); // 00618110
    void executeEventEnd(); // 00617C1C
    void exitEventEnd(s32 next); // 0061810C
    void enterHide(); // 00617C88
    void executeHide(); // 00618278
    void exitHide(s32 next); // 00617C60
    void enterDisappear(); // 001CB92C
    void executeDisappear(); // 001CB7F8
    void enterDisappearWait(); // 001CB984
    void executeDisappearWait(); // 001CB894
    void enterAppear(); // 001CB854
    void executeAppear(); // 001CB620
    void enterEventFlagWait(); // 001CB9B4
    void executeEventFlagWait(); // 001CB928
    static bool isTalking(); // 001CB9B8
    void setScaleRate(f32 rate); // 001CB798

    sead::FixedSafeString<256> mMessageFile; // 98C
    sead::FixedSafeString<256> mMessageLabel; // A98
};

extern bool sIsHintGhostTalking;
