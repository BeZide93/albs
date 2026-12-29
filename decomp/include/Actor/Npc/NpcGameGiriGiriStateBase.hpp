#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcGameGiriGiriBase;
class NpcGameGiriGiriStateBase;
struct S_C_006CC254_960;
struct S_C_006CC254_96C;
struct S_C_006CC254_978;
struct S_C_006CC254_97C;
struct S_C_006CC254_980;

// 0x4 bytes, as far as is known
struct S_C_006CC254_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CC254_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_C_006CC254_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CC254_980
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CC254_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// The same template as NpcStateBase, made for NpcGameGiriGiri and NpcGameGiriGiriUra: a state machine that speaking and events switch.
// 0x988 bytes, as far as is known
class NpcGameGiriGiriStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcGameGiriGiriStateBase, NpcBase);
    NpcGameGiriGiriStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0062BCCC
    ~NpcGameGiriGiriStateBase(); // 0018677C
    virtual bool preCalc(); // 0062AD54 v18
    virtual void onSpeakStart(); // 0062BA8C v64
    virtual void onSpeakEnd(); // 0062B9F0 v68
    virtual void onTalkJoin(); // 0062BA28 v70
    virtual void onTalkEnd(); // 0062AF44 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0062B4D0 v8C
    virtual void startSagePose(s32 a1); // 0062B208 v9C
    virtual void endSagePose(); // 0062B770 vA0
    void changeState(s32 state, u8 talkPhase); // 0062AE54

    StateMachine<NpcGameGiriGiriBase> mStateMachine; // 960
    s32 mFirstState; // 984
};

inline NpcGameGiriGiriStateBase::~NpcGameGiriGiriStateBase()
{

}
