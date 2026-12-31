#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcSahasrahla;
class NpcSahasrahlaStateBase;
struct S_C_006CB094_960;
struct S_C_006CB094_96C;
struct S_C_006CB094_978;
struct S_C_006CB094_97C;
struct S_C_006CB094_980;

// 0x4 bytes, as far as is known
struct S_C_006CB094_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CB094_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x38 bytes, as far as is known
struct S_C_006CB094_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_C_006CB094_980
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_C_006CB094_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    s32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
};

// The same template as NpcStateBase, made for NpcSahasrahla: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcSahasrahlaStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcSahasrahlaStateBase, NpcBase);
    NpcSahasrahlaStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0061CDF8
    ~NpcSahasrahlaStateBase(); // 001866BC
    virtual bool preCalc(); // 0061BFE8 v18
    virtual void onSpeakStart(); // 0061CBB8 v64
    virtual void onSpeakEnd(); // 0061CB1C v68
    virtual void onTalkJoin(); // 0061CB54 v70
    virtual void onTalkEnd(); // 0061C194 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0061C7F0 v8C
    virtual void startSagePose(s32 a1); // 0061C528 v9C
    virtual void endSagePose(); // 0061CA90 vA0
    void changeState(s32 state, u8 talkPhase); // 0061C0A4

    StateMachine<NpcSahasrahla> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcSahasrahlaStateBase::~NpcSahasrahlaStateBase()
{

}
