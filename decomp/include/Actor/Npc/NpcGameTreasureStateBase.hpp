#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcGameTreasureStateBase;
struct S_0062C3F0_0;
struct S_0062C618_0;
struct S_0062C618_774;
struct S_0062C618_774_0;
struct S_0062C82C_0;
struct S_C_006CC370_960;
struct S_C_006CC370_978;
struct S_C_006CC370_97C;
struct S_C_006CC370_980;

// 0x4 bytes, as far as is known
struct S_C_006CC370_960
{
    u8 unk0[0x4];
};

// 0xb0 bytes, as far as is known
struct S_0062C3F0_0
{
    u8 unk0[0x98];
    s32 unk98; // 98
    u8 unk9C[0x10];
    s32 unkAC; // AC
};

// 0xb0 bytes, as far as is known
struct S_0062C618_0
{
    u8 unk0[0x98];
    s32 unk98; // 98
    u8 unk9C[0x10];
    s32 unkAC; // AC
};

// 0x24 bytes, as far as is known
struct S_0062C618_774_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0xb0 bytes, as far as is known
struct S_0062C82C_0
{
    u8 unk0[0x98];
    s32 unk98; // 98
    u8 unk9C[0xc];
    s32 unkA8; // A8
    s32 unkAC; // AC
};

// 0x28 bytes, as far as is known
struct S_C_006CC370_978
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
};

// 0x28 bytes, as far as is known
struct S_C_006CC370_97C
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
};

// 0x28 bytes, as far as is known
struct S_C_006CC370_980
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
};

// 0x4 bytes, as far as is known
struct S_0062C618_774
{
    S_0062C618_774_0* unk0; // 0
};

// The same template as NpcStateBase, made for NpcGameTreasure and NpcGameTreasureUra: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcGameTreasureStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcGameTreasureStateBase, NpcBase);
    NpcGameTreasureStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0062CD54
    ~NpcGameTreasureStateBase(); // 00186788
    virtual bool preCalc(); // 0062BE20 v18
    virtual void onSpeakStart(); // 0062CB14 v64
    virtual void onSpeakEnd(); // 0062CA78 v68
    virtual void onTalkJoin(); // 0062CAB0 v70
    virtual void onTalkEnd(); // 0062BFCC v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0062C558 v8C
    virtual void startSagePose(s32 a1); // 0062C290 v9C
    virtual void endSagePose(); // 0062C7F8 vA0
    void changeState(s32 state, u8 talkPhase); // 0062BEDC

    StateMachine<NpcGameTreasureStateBase> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcGameTreasureStateBase::~NpcGameTreasureStateBase()
{

}
