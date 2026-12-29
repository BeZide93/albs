#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcGameStadiumBase;
class NpcGameStadiumStateBase;
struct S_C_006CC138_960;
struct S_C_006CC138_96C;
struct S_C_006CC138_978;
struct S_C_006CC138_97C;
struct S_C_006CC138_980;

// 0x4 bytes, as far as is known
struct S_C_006CC138_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CC138_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_C_006CC138_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CC138_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CC138_980
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// The same template as NpcStateBase, made for the people of the Octoball Derby (NpcGameStadium, NpcGameStadiumGirl): a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcGameStadiumStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcGameStadiumStateBase, NpcBase);
    NpcGameStadiumStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0062AC00
    ~NpcGameStadiumStateBase(); // 00186770
    virtual bool preCalc(); // 00629CC8 v18
    virtual void onSpeakStart(); // 0062A9C0 v64
    virtual void onSpeakEnd(); // 0062A924 v68
    virtual void onTalkJoin(); // 0062A95C v70
    virtual void onTalkEnd(); // 00629E78 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0062A404 v8C
    virtual void startSagePose(s32 a1); // 0062A13C v9C
    virtual void endSagePose(); // 0062A6A4 vA0
    void changeState(s32 state, u8 talkPhase); // 00629D84

    StateMachine<NpcGameStadiumBase> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcGameStadiumStateBase::~NpcGameStadiumStateBase()
{

}
