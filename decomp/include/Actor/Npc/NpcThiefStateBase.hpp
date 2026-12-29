#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcThief;
class NpcThiefStateBase;
struct S_C_006CCE88_960;
struct S_C_006CCE88_96C;
struct S_C_006CCE88_978;
struct S_C_006CCE88_97C;
struct S_C_006CCE88_980;

// 0x4 bytes, as far as is known
struct S_C_006CCE88_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CCE88_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x50 bytes, as far as is known
struct S_C_006CCE88_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
};

// 0x50 bytes, as far as is known
struct S_C_006CCE88_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
};

// 0x50 bytes, as far as is known
struct S_C_006CCE88_980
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

// The same template as NpcStateBase, made for NpcThief: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcThiefStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcThiefStateBase, NpcBase);
    NpcThiefStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00636378
    ~NpcThiefStateBase(); // 00186800
    virtual bool preCalc(); // 00635624 v18
    virtual void onSpeakStart(); // 00636138 v64
    virtual void onSpeakEnd(); // 0063609C v68
    virtual void onTalkJoin(); // 006360D4 v70
    virtual void onTalkEnd(); // 006357E4 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 00635D70 v8C
    virtual void startSagePose(s32 a1); // 00635AA8 v9C
    virtual void endSagePose(); // 00636010 vA0
    void changeState(s32 state, u8 talkPhase); // 006356F4

    StateMachine<NpcThief> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcThiefStateBase::~NpcThiefStateBase()
{

}
