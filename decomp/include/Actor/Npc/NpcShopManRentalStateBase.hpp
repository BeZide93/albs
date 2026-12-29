#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcShopManRental;
class NpcShopManRentalStateBase;
struct S_C_006CBCC8_960;
struct S_C_006CBCC8_96C;
struct S_C_006CBCC8_978;
struct S_C_006CBCC8_97C;
struct S_C_006CBCC8_980;

// 0x4 bytes, as far as is known
struct S_C_006CBCC8_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CBCC8_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x68 bytes, as far as is known
struct S_C_006CBCC8_978
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    s32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
};

// 0x68 bytes, as far as is known
struct S_C_006CBCC8_97C
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
};

// 0x68 bytes, as far as is known
struct S_C_006CBCC8_980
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
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
};

// The same template as NpcStateBase, made for NpcShopManRental: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcShopManRentalStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcShopManRentalStateBase, NpcBase);
    NpcShopManRentalStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00626D94
    ~NpcShopManRentalStateBase(); // 00186740
    virtual bool preCalc(); // 00626040 v18
    virtual void onSpeakStart(); // 00626B54 v64
    virtual void onSpeakEnd(); // 00626AB8 v68
    virtual void onTalkJoin(); // 00626AF0 v70
    virtual void onTalkEnd(); // 006261EC v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 00626778 v8C
    virtual void startSagePose(s32 a1); // 006264B0 v9C
    virtual void endSagePose(); // 00626A18 vA0
    void changeState(s32 state, u8 talkPhase); // 006260FC

    StateMachine<NpcShopManRental> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcShopManRentalStateBase::~NpcShopManRentalStateBase()
{

}
