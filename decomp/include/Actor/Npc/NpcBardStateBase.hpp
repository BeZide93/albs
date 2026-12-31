#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcBardBase;
class NpcBardStateBase;
struct S_C_006C9ED4_960;
struct S_C_006C9ED4_96C;
struct S_C_006C9ED4_978;
struct S_C_006C9ED4_97C;
struct S_C_006C9ED4_980;

// 0x4 bytes, as far as is known
struct S_C_006C9ED4_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006C9ED4_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x48 bytes, as far as is known
struct S_C_006C9ED4_978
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
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// 0x48 bytes, as far as is known
struct S_C_006C9ED4_97C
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
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// 0x48 bytes, as far as is known
struct S_C_006C9ED4_980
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
};

// The same template as NpcStateBase, made for NpcBardBase: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcBardStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcBardStateBase, NpcBase);
    NpcBardStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0060E270
    ~NpcBardStateBase(); // 001865FC
    virtual bool preCalc(); // 0060D33C v18
    virtual void onSpeakStart(); // 0060E030 v64
    virtual void onSpeakEnd(); // 0060DF94 v68
    virtual void onTalkJoin(); // 0060DFCC v70
    virtual void onTalkEnd(); // 0060D4E8 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0060DA74 v8C
    virtual void startSagePose(s32 a1); // 0060D7AC v9C
    virtual void endSagePose(); // 0060DD14 vA0
    void changeState(s32 state, u8 talkPhase); // 0060D3F8

    StateMachine<NpcBardBase> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcBardStateBase::~NpcBardStateBase()
{

}
