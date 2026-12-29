#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcWoodGirl;
class NpcWoodGirlStateBase;
struct S_C_006CA698_960;
struct S_C_006CA698_96C;
struct S_C_006CA698_978;
struct S_C_006CA698_97C;
struct S_C_006CA698_980;

// 0x4 bytes, as far as is known
struct S_C_006CA698_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CA698_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_C_006CA698_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CA698_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CA698_980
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
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// The same template as NpcStateBase, made for NpcWoodGirl: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcWoodGirlStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcWoodGirlStateBase, NpcBase);
    NpcWoodGirlStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 006149EC
    ~NpcWoodGirlStateBase(); // 00186650
    virtual bool preCalc(); // 00613C98 v18
    virtual void onSpeakStart(); // 006147AC v64
    virtual void onSpeakEnd(); // 00614710 v68
    virtual void onTalkJoin(); // 00614748 v70
    virtual void onTalkEnd(); // 00613E58 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 006143E4 v8C
    virtual void startSagePose(s32 a1); // 0061411C v9C
    virtual void endSagePose(); // 00614684 vA0
    void changeState(s32 state, u8 talkPhase); // 00613D54

    StateMachine<NpcWoodGirl> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcWoodGirlStateBase::~NpcWoodGirlStateBase()
{

}
