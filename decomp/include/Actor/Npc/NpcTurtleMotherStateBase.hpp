#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcTurtleMother;
class NpcTurtleMotherStateBase;
struct S_C_006CB858_960;
struct S_C_006CB858_96C;
struct S_C_006CB858_978;
struct S_C_006CB858_97C;
struct S_C_006CB858_980;

// 0x4 bytes, as far as is known
struct S_C_006CB858_960
{
    u8 unk0[0x4];
};

// 0xbc bytes, as far as is known
struct S_C_006CB858_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0xac];
    sead::SafeString unkB4; // B4
};

// 0x8 bytes, as far as is known
struct S_C_006CB858_980
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x58 bytes, as far as is known
struct S_C_006CB858_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x50];
};

// 0x58 bytes, as far as is known
struct S_C_006CB858_97C
{
    f32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x8];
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
    s32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
};

// The same template as NpcStateBase, made for NpcTurtleMother: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcTurtleMotherStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcTurtleMotherStateBase, NpcBase);
    NpcTurtleMotherStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00623368
    ~NpcTurtleMotherStateBase(); // 00186710
    virtual bool preCalc(); // 006226C4 v18
    virtual void onSpeakStart(); // 00623128 v64
    virtual void onSpeakEnd(); // 0062308C v68
    virtual void onTalkJoin(); // 006230C4 v70
    virtual void onTalkEnd(); // 00622870 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 00622DB8 v8C
    virtual void startSagePose(s32 a1); // 00622B34 v9C
    virtual void endSagePose(); // 00623058 vA0
    void changeState(s32 state, u8 talkPhase); // 00622780

    StateMachine<NpcTurtleMother> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcTurtleMotherStateBase::~NpcTurtleMotherStateBase()
{

}
