#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcGameRace;
class NpcGameRaceStateBase;
struct S_C_006CA228_960;
struct S_C_006CA228_96C;
struct S_C_006CA228_978;
struct S_C_006CA228_97C;
struct S_C_006CA228_980;

// 0x4 bytes, as far as is known
struct S_C_006CA228_960
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_C_006CA228_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x28];
};

// 0x20 bytes, as far as is known
struct S_C_006CA228_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_C_006CA228_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CA228_980
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// The same template as NpcStateBase, made for NpcGameRace: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcGameRaceStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcGameRaceStateBase, NpcBase);
    NpcGameRaceStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00610F88
    ~NpcGameRaceStateBase(); // 00186620
    virtual bool preCalc(); // 00610050 v18
    virtual void onSpeakStart(); // 00610D48 v64
    virtual void onSpeakEnd(); // 00610CA8 v68
    virtual void onTalkJoin(); // 00610CE0 v70
    virtual void onTalkEnd(); // 006101FC v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 00610788 v8C
    virtual void startSagePose(s32 a1); // 006104C0 v9C
    virtual void endSagePose(); // 00610A28 vA0
    void changeState(s32 state, u8 talkPhase); // 0061010C

    StateMachine<NpcGameRace> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcGameRaceStateBase::~NpcGameRaceStateBase()
{

}
