#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcFairyBig;
class NpcFairyBigStateBase;
struct S_C_006C9FF0_960;
struct S_C_006C9FF0_96C;
struct S_C_006C9FF0_978;
struct S_C_006C9FF0_97C;
struct S_C_006C9FF0_980;

// 0x4 bytes, as far as is known
struct S_C_006C9FF0_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006C9FF0_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x38 bytes, as far as is known
struct S_C_006C9FF0_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x8];
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_C_006C9FF0_980
{
    f32 unk0; // 0
    f32 unk4; // 4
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
};

// 0x38 bytes, as far as is known
struct S_C_006C9FF0_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x8];
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
};

// The same template as NpcStateBase, made for NpcFairyBig: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcFairyBigStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcFairyBigStateBase, NpcBase);
    NpcFairyBigStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0060F068
    ~NpcFairyBigStateBase(); // 00186608
    virtual bool preCalc(); // 0060E3C4 v18
    virtual void onSpeakStart(); // 0060EE28 v64
    virtual void onSpeakEnd(); // 0060ED8C v68
    virtual void onTalkJoin(); // 0060EDC4 v70
    virtual void onTalkEnd(); // 0060E570 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0060EAB8 v8C
    virtual void startSagePose(s32 a1); // 0060E834 v9C
    virtual void endSagePose(); // 0060ED58 vA0
    void changeState(s32 state, u8 talkPhase); // 0060E480

    StateMachine<NpcFairyBig> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcFairyBigStateBase::~NpcFairyBigStateBase()
{

}
