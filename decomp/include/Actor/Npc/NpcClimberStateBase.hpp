#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcClimber;
class NpcClimberStateBase;
struct S_C_006C9C9C_960;
struct S_C_006C9C9C_96C;
struct S_C_006C9C9C_978;
struct S_C_006C9C9C_97C;
struct S_C_006C9C9C_980;

// 0x30 bytes, as far as is known
struct S_C_006C9C9C_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x28];
};

// 0x20 bytes, as far as is known
struct S_C_006C9C9C_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x4 bytes, as far as is known
struct S_C_006C9C9C_960
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_C_006C9C9C_97C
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
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006C9C9C_980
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
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// The same template as NpcStateBase, made for NpcClimber: a state machine that speaking and events switch.
// 0x988 bytes, as far as is known
class NpcClimberStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcClimberStateBase, NpcBase);
    NpcClimberStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0060C36C
    ~NpcClimberStateBase(); // 001865E4
    virtual bool preCalc(); // 001E6950 v18
    virtual void onSpeakStart(); // 0060C12C v64
    virtual void onSpeakEnd(); // 0060C090 v68
    virtual void onTalkJoin(); // 0060C0C8 v70
    virtual void onTalkEnd(); // 0060B7D8 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0060BD64 v8C
    virtual void startSagePose(s32 a1); // 0060BA9C v9C
    virtual void endSagePose(); // 0060C004 vA0
    void changeState(s32 state, u8 talkPhase); // 0060B6E8

    StateMachine<NpcClimber> mStateMachine; // 960
    s32 mFirstState; // 984
};

inline NpcClimberStateBase::~NpcClimberStateBase()
{

}
