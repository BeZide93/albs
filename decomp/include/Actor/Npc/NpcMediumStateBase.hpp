#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcMedium;
class NpcMediumStateBase;
struct S_C_006CD2F8_960;
struct S_C_006CD2F8_96C;
struct S_C_006CD2F8_978;
struct S_C_006CD2F8_97C;
struct S_C_006CD2F8_980;

// 0x4 bytes, as far as is known
struct S_C_006CD2F8_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CD2F8_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x28 bytes, as far as is known
struct S_C_006CD2F8_978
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
};

// 0x28 bytes, as far as is known
struct S_C_006CD2F8_980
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
};

// 0x28 bytes, as far as is known
struct S_C_006CD2F8_97C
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
};

// The same template as NpcStateBase, made for NpcMedium: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcMediumStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcMediumStateBase, NpcBase);
    NpcMediumStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00639EBC
    ~NpcMediumStateBase(); // 00186830
    virtual bool preCalc(); // 0063917C v18
    virtual void onSpeakStart(); // 00639C7C v64
    virtual void onSpeakEnd(); // 00639BE0 v68
    virtual void onTalkJoin(); // 00639C18 v70
    virtual void onTalkEnd(); // 00639328 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 006398B4 v8C
    virtual void startSagePose(s32 a1); // 006395EC v9C
    virtual void endSagePose(); // 00639B54 vA0
    void changeState(s32 state, u8 talkPhase); // 00639238

    StateMachine<NpcMedium> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcMediumStateBase::~NpcMediumStateBase()
{

}
