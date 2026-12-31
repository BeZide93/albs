#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcInpa;
class NpcInpaStateBase;
struct S_C_006CCA18_960;
struct S_C_006CCA18_96C;
struct S_C_006CCA18_978;
struct S_C_006CCA18_97C;
struct S_C_006CCA18_980;

// 0x4 bytes, as far as is known
struct S_C_006CCA18_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CCA18_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x28 bytes, as far as is known
struct S_C_006CCA18_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

// 0x28 bytes, as far as is known
struct S_C_006CCA18_980
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

// 0x28 bytes, as far as is known
struct S_C_006CCA18_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

// The same template as NpcStateBase, made for NpcInpa: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcInpaStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcInpaStateBase, NpcBase);
    NpcInpaStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 006328B4
    ~NpcInpaStateBase(); // 001867D0
    virtual bool preCalc(); // 00631B74 v18
    virtual void onSpeakStart(); // 00632674 v64
    virtual void onSpeakEnd(); // 006325D8 v68
    virtual void onTalkJoin(); // 00632610 v70
    virtual void onTalkEnd(); // 00631D20 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 006322AC v8C
    virtual void startSagePose(s32 a1); // 00631FE4 v9C
    virtual void endSagePose(); // 0063254C vA0
    void changeState(s32 state, u8 talkPhase); // 00631C30

    StateMachine<NpcInpa> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 mKind; // 989
    u8 unk98A[0x2];
};

inline NpcInpaStateBase::~NpcInpaStateBase()
{

}
