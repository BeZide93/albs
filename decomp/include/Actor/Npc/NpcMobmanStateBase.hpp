#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcMobman;
class NpcMobmanStateBase;
struct S_C_006CD414_960;
struct S_C_006CD414_96C;
struct S_C_006CD414_978;
struct S_C_006CD414_97C;
struct S_C_006CD414_980;

// 0x4 bytes, as far as is known
struct S_C_006CD414_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CD414_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_C_006CD414_978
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
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CD414_980
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CD414_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// The same template as NpcStateBase, made for NpcMobman: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcMobmanStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcMobmanStateBase, NpcBase);
    NpcMobmanStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0063AD50
    ~NpcMobmanStateBase(); // 0018683C
    virtual bool preCalc(); // 0063A010 v18
    virtual void onSpeakStart(); // 0063AB10 v64
    virtual void onSpeakEnd(); // 0063AA74 v68
    virtual void onTalkJoin(); // 0063AAAC v70
    virtual void onTalkEnd(); // 0063A1BC v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0063A748 v8C
    virtual void startSagePose(s32 a1); // 0063A480 v9C
    virtual void endSagePose(); // 0063A9E8 vA0
    void changeState(s32 state, u8 talkPhase); // 0063A0CC

    StateMachine<NpcMobman> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcMobmanStateBase::~NpcMobmanStateBase()
{

}
