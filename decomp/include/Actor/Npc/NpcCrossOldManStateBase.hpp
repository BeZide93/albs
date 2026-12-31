#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcCrossOldMan;
class NpcCrossOldManStateBase;
struct S_C_006CB2CC_960;
struct S_C_006CB2CC_96C;
struct S_C_006CB2CC_978;
struct S_C_006CB2CC_97C;
struct S_C_006CB2CC_980;

// 0x4 bytes, as far as is known
struct S_C_006CB2CC_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CB2CC_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_C_006CB2CC_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CB2CC_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CB2CC_980
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// The same template as NpcStateBase, made for NpcCrossOldMan: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcCrossOldManStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcCrossOldManStateBase, NpcBase);
    NpcCrossOldManStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0061EB20
    ~NpcCrossOldManStateBase(); // 001866D4
    virtual bool preCalc(); // 0061DDE0 v18
    virtual void onSpeakStart(); // 0061E8E0 v64
    virtual void onSpeakEnd(); // 0061E844 v68
    virtual void onTalkJoin(); // 0061E87C v70
    virtual void onTalkEnd(); // 0061DF8C v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0061E518 v8C
    virtual void startSagePose(s32 a1); // 0061E250 v9C
    virtual void endSagePose(); // 0061E7B8 vA0
    void changeState(s32 state, u8 talkPhase); // 0061DE9C

    StateMachine<NpcCrossOldMan> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 mRegisterStep; // 989
    u8 unk98A[0x2];
};

inline NpcCrossOldManStateBase::~NpcCrossOldManStateBase()
{

}
