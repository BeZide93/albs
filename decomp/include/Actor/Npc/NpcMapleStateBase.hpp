#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcMaple;
class NpcMapleStateBase;
struct S_C_006CCD6C_960;
struct S_C_006CCD6C_96C;
struct S_C_006CCD6C_978;
struct S_C_006CCD6C_97C;
struct S_C_006CCD6C_980;

// 0x4 bytes, as far as is known
struct S_C_006CCD6C_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CCD6C_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x68 bytes, as far as is known
struct S_C_006CCD6C_978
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
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
};

// 0x68 bytes, as far as is known
struct S_C_006CCD6C_97C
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
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
};

// 0x68 bytes, as far as is known
struct S_C_006CCD6C_980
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
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
};

// The same template as NpcStateBase, made for NpcMaple: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcMapleStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcMapleStateBase, NpcBase);
    NpcMapleStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 006354D0
    ~NpcMapleStateBase(); // 001867F4
    virtual bool preCalc(); // 00634778 v18
    virtual void onSpeakStart(); // 00635290 v64
    virtual void onSpeakEnd(); // 006351F0 v68
    virtual void onTalkJoin(); // 0063522C v70
    virtual void onTalkEnd(); // 00634924 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 00634EB0 v8C
    virtual void startSagePose(s32 a1); // 00634BE8 v9C
    virtual void endSagePose(); // 00635150 vA0
    void changeState(s32 state, u8 talkPhase); // 00634834
    void startSpeaking(); // 00635180

    StateMachine<NpcMaple> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcMapleStateBase::~NpcMapleStateBase()
{

}
