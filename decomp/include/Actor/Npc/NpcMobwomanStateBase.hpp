#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcMobwoman;
class NpcMobwomanStateBase;
struct S_C_006CA57C_960;
struct S_C_006CA57C_96C;
struct S_C_006CA57C_978;
struct S_C_006CA57C_97C;
struct S_C_006CA57C_980;

// 0x4 bytes, as far as is known
struct S_C_006CA57C_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CA57C_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x28 bytes, as far as is known
struct S_C_006CA57C_978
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
struct S_C_006CA57C_980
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
struct S_C_006CA57C_97C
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

// The same template as NpcStateBase, made for NpcMobwoman: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcMobwomanStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcMobwomanStateBase, NpcBase);
    NpcMobwomanStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00613B44
    ~NpcMobwomanStateBase(); // 00186644
    virtual bool preCalc(); // 00612E04 v18
    virtual void onSpeakStart(); // 00613904 v64
    virtual void onSpeakEnd(); // 00613868 v68
    virtual void onTalkJoin(); // 006138A0 v70
    virtual void onTalkEnd(); // 00612FB0 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0061353C v8C
    virtual void startSagePose(s32 a1); // 00613274 v9C
    virtual void endSagePose(); // 006137DC vA0
    void changeState(s32 state, u8 talkPhase); // 00612EC0

    StateMachine<NpcMobwoman> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcMobwomanStateBase::~NpcMobwomanStateBase()
{

}
