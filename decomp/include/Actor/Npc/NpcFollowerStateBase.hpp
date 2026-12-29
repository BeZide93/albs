#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcFollower;
class NpcFollowerStateBase;
struct S_C_006CA10C_960;
struct S_C_006CA10C_96C;
struct S_C_006CA10C_978;
struct S_C_006CA10C_97C;
struct S_C_006CA10C_980;

// 0x4 bytes, as far as is known
struct S_C_006CA10C_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CA10C_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x68 bytes, as far as is known
struct S_C_006CA10C_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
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
    f32 unk50; // 50
    f32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
};

// 0x68 bytes, as far as is known
struct S_C_006CA10C_980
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
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
};

// 0x68 bytes, as far as is known
struct S_C_006CA10C_97C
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
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
};

// The same template as NpcStateBase, made for NpcFollower: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcFollowerStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcFollowerStateBase, NpcBase);
    NpcFollowerStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0060FEFC
    ~NpcFollowerStateBase(); // 00186614
    virtual bool preCalc(); // 0060F1BC v18
    virtual void onSpeakStart(); // 0060FCBC v64
    virtual void onSpeakEnd(); // 0060FC20 v68
    virtual void onTalkJoin(); // 0060FC58 v70
    virtual void onTalkEnd(); // 0060F368 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0060F8F4 v8C
    virtual void startSagePose(s32 a1); // 0060F62C v9C
    virtual void endSagePose(); // 0060FB94 vA0
    void changeState(s32 state, u8 talkPhase); // 0060F278

    StateMachine<NpcFollower> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcFollowerStateBase::~NpcFollowerStateBase()
{

}
