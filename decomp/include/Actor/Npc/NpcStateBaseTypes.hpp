#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcStandard;
class NpcStateBase;
struct S_C_006CBF00_960;
struct S_C_006CBF00_96C;
struct S_C_006CBF00_978;
struct S_C_006CBF00_97C;
struct S_C_006CBF00_980;

// 0x4 bytes, as far as is known
struct S_C_006CBF00_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CBF00_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x28 bytes, as far as is known
struct S_C_006CBF00_978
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
};

// 0x28 bytes, as far as is known
struct S_C_006CBF00_980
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
};

// 0x28 bytes, as far as is known
struct S_C_006CBF00_97C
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
};

// A character with a state machine; speaking and events switch its state.
// 0x98c bytes, as far as is known
class NpcStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcStateBase, NpcBase);
    NpcStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00628CE0
    ~NpcStateBase(); // 00186758
    virtual bool preCalc(); // 00627D9C v18
    virtual void onSpeakStart(); // 00628AA0 v64
    virtual void onSpeakEnd(); // 00628A04 v68
    virtual void onTalkJoin(); // 00628A3C v70
    virtual void onTalkEnd(); // 00627F58 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 006284E4 v8C
    virtual void startSagePose(s32 a1); // 0062821C v9C
    virtual void endSagePose(); // 00628784 vA0
    void changeState(s32 state, u8 talkPhase); // 00627E58

    StateMachine<NpcStandard> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcStateBase::~NpcStateBase()
{

}
