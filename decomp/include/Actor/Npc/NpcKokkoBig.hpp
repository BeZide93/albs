#pragma once

#include "Actor/Npc/NpcKokkoBigStateBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class NpcKokkoBig;
struct S_NpcKokkoBig_98C;
struct S_NpcKokkoBig_990;

// 0x4 bytes, as far as is known
struct S_NpcKokkoBig_98C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcKokkoBig_990
{
    u8 unk0[0x4];
};

// The giant cucco for whoever reached the highest score at dodging cuccos: dances and heals the player.
// 0x994 bytes
class NpcKokkoBig : public NpcKokkoBigStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcKokkoBig, NpcKokkoBigStateBase);
    NpcKokkoBig(ActorParam* param); // 00185C54
    ~NpcKokkoBig(); // 0018608C
    virtual void init(); // 00185990 v14
    virtual bool updateTalkAction(s32 action); // 00185820 v54
    virtual bool playAnimByName(const sead::SafeString& name); // 00185A10 v5C
    virtual void onSpeakStart(); // 00185C3C v64
    virtual void updateNpc(); // 004C006C v90
    virtual void playAnim(u8 anim, s32 blendFrames); // 00185B7C vAC
    bool updateWait(bool looksAtPlayer); // 006121EC
    void enterWait(); // 00612540
    void executeWait(); // 00612AE8
    void enterWalk(); // 006125E0
    void executeWalk(); // 00612AF8
    void enterEvent(); // 00612768
    void executeEvent(); // 00611E6C
    void enterEventEnd(); // 0061297C
    void executeEventEnd(); // 00612488
    void exitEventEnd(s32 next); // 00612978
    void enterHide(); // 006124F4
    void executeHide(); // 00612AE4
    void exitHide(s32 next); // 006124CC

    s32 mHealStep; // 98C
    s32 mHealTimer; // 990
};
