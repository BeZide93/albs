#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcGuardMan;
class NpcGuardManStateBase;
struct S_C_006CA344_960;
struct S_C_006CA344_96C;
struct S_C_006CA344_978;
struct S_C_006CA344_97C;
struct S_C_006CA344_980;

// 0x4 bytes, as far as is known
struct S_C_006CA344_960
{
    u8 unk0[0x4];
};

// 0x50 bytes, as far as is known
struct S_C_006CA344_978
{
    f32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x48];
};

// 0x20 bytes, as far as is known
struct S_C_006CA344_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x50 bytes, as far as is known
struct S_C_006CA344_97C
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
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
};

// 0x50 bytes, as far as is known
struct S_C_006CA344_980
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
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
};

// The same template as NpcStateBase, made for NpcGuardMan: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcGuardManStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcGuardManStateBase, NpcBase);
    NpcGuardManStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00611E1C
    ~NpcGuardManStateBase(); // 0018662C
    virtual bool preCalc(); // 006110DC v18
    virtual void onSpeakStart(); // 00611BDC v64
    virtual void onSpeakEnd(); // 00611B40 v68
    virtual void onTalkJoin(); // 00611B78 v70
    virtual void onTalkEnd(); // 00611288 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 00611814 v8C
    virtual void startSagePose(s32 a1); // 0061154C v9C
    virtual void endSagePose(); // 00611AB4 vA0
    void changeState(s32 state, u8 talkPhase); // 00611198

    StateMachine<NpcGuardMan> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcGuardManStateBase::~NpcGuardManStateBase()
{

}
