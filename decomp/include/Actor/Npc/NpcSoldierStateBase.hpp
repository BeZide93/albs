#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcSoldier;
class NpcSoldierStateBase;
struct S_C_006C9DB8_960;
struct S_C_006C9DB8_96C;
struct S_C_006C9DB8_978;
struct S_C_006C9DB8_97C;
struct S_C_006C9DB8_980;

// 0x20 bytes, as far as is known
struct S_C_006C9DB8_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x48 bytes, as far as is known
struct S_C_006C9DB8_978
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
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// 0x40 bytes, as far as is known
struct S_C_006C9DB8_97C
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
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_C_006C9DB8_960
{
    u8 unk0[0x4];
};

// 0x48 bytes, as far as is known
struct S_C_006C9DB8_980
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
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
};

// The same template as NpcStateBase, made for NpcSoldier: a state machine that speaking and events switch.
// 0x988 bytes, as far as is known
class NpcSoldierStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcSoldierStateBase, NpcBase);
    NpcSoldierStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0060D1E8
    ~NpcSoldierStateBase(); // 001865F0
    virtual bool preCalc(); // 0060C4C0 v18
    virtual void onSpeakStart(); // 0060CFB8 v64
    virtual void onSpeakEnd(); // 0060CF1C v68
    virtual void onTalkJoin(); // 0060CF54 v70
    virtual void onTalkEnd(); // 0060C66C v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0060CBF0 v8C
    virtual void startSagePose(s32 a1); // 0060C9C8 v9C
    virtual void endSagePose(); // 0060CE90 vA0
    void changeState(s32 state, u8 talkPhase); // 0060C57C

    StateMachine<NpcSoldier> mStateMachine; // 960
    s32 mFirstState; // 984
};

inline NpcSoldierStateBase::~NpcSoldierStateBase()
{

}
