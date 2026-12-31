#pragma once

#include "Actor/Npc/NpcBardStateBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcBardBase;
class NpcParam;
struct S_C_006C9080_998;

// 0x4 bytes, as far as is known
struct S_C_006C9080_998
{
    u8 unk0[0x4];
};

// The two musicians in the milk bar; the one with the lute leads, and both play a song after the player has talked to them.
// 0x9a4 bytes
class NpcBardBase : public NpcBardStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_PlaySetup = 5,
        cState_PlayAnim = 6,
        cState_PlayBGM = 7,
        cState_EndBGM = 8,
    };

    SEAD_RTTI_OVERRIDE(NpcBardBase, NpcBardStateBase);
    NpcBardBase(ActorParam* param); // 0017AC58
    ~NpcBardBase(); // 0017B278
    virtual s32 onSignal(s32 signal); // 0017AA0C v30
    virtual bool updateTalkAction(s32 action); // 0017A688 v54
    virtual void onSpeakStart(); // 001E6CC0 v64
    virtual void onTalkEnd(); // 0017A760 v74
    virtual void updateNpc(); // 0017A6D8 v90
    virtual void playAnim(u8 anim, s32 blendFrames); // 0017AB90 vAC
    virtual s32 vfB0() { return 0; } // never called: not in the game, vB0
    void signalBoth(s32 signal, bool isForced); // 0017A7AC
    bool updateWait(bool looksAtPlayer); // 0060D5B8
    void enterWait(); // 0060D90C
    void executeWait(); // 0060E0A8
    void enterWalk(); // 0060D9AC
    void executeWalk(); // 0060E0B8
    void enterEvent(); // 0060DB34
    void executeEvent(); // 0060D238
    void enterEventEnd(); // 0060DD48
    void executeEventEnd(); // 0060D854
    void exitEventEnd(s32 next); // 0060DD44
    void enterHide(); // 0060D8C0
    void executeHide(); // 0060E0A4
    void exitHide(s32 next); // 0060D898
    void enterPlaySetup(); // 0017AC48
    void executePlaySetup(); // 0017AAE0
    void enterPlayAnim(); // 0017AC44
    void executePlayAnim(); // 0017AA2C
    void enterPlayBGM(); // 0017AB94
    void executePlayBGM(); // 0017A848
    void enterEndBGM(); // 0017AB84
    void executeEndBGM(); // 0017A6A0

    s32 mSetupFrames; // 98C
    bool mPlaysAfterTalk; // 990
    u8 unk991[0x3];
    s32 mGestureInterval; // 994
    s32 mGestureTimer; // 998
    s32 unk99C; // 99C
    bool mIsSpeaking; // 9A0
    u8 unk9A1[0x3];
};

inline NpcBardBase::~NpcBardBase()
{

}

extern s32 cActorId_NpcBard;
extern s32 cActorId_NpcBardLute;
extern NpcParam sNpcBardParam;
extern NpcParam sNpcBardLuteParam;
