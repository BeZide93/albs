#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcMountaineer;
class NpcMountaineerStateBase;
struct S_C_006CB620_960;
struct S_C_006CB620_96C;
struct S_C_006CB620_978;
struct S_C_006CB620_97C;
struct S_C_006CB620_980;

// 0x4 bytes, as far as is known
struct S_C_006CB620_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CB620_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_C_006CB620_978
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
struct S_C_006CB620_980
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

// 0x30 bytes, as far as is known
struct S_C_006CB620_97C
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

// The same template as NpcStateBase, made for NpcMountaineer: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcMountaineerStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcMountaineerStateBase, NpcBase);
    NpcMountaineerStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 006216DC
    ~NpcMountaineerStateBase(); // 001866F8
    virtual bool preCalc(); // 0062099C v18
    virtual void onSpeakStart(); // 0062149C v64
    virtual void onSpeakEnd(); // 00621400 v68
    virtual void onTalkJoin(); // 00621438 v70
    virtual void onTalkEnd(); // 00620B48 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 006210D4 v8C
    virtual void startSagePose(s32 a1); // 00620E0C v9C
    virtual void endSagePose(); // 00621374 vA0
    void changeState(s32 state, u8 talkPhase); // 00620A58

    StateMachine<NpcMountaineer> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcMountaineerStateBase::~NpcMountaineerStateBase()
{

}
