#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcShopManKinSta;
class NpcShopManKinStaStateBase;
struct S_C_006CBBAC_960;
struct S_C_006CBBAC_96C;
struct S_C_006CBBAC_978;
struct S_C_006CBBAC_97C;
struct S_C_006CBBAC_980;

// 0x4 bytes, as far as is known
struct S_C_006CBBAC_960
{
    u8 unk0[0x4];
};

// 0x1b8 bytes, as far as is known
struct S_C_006CBBAC_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x1a8];
    sead::SafeString unk1B0; // 1B0
};

// 0x70 bytes, as far as is known
struct S_C_006CBBAC_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    f32 unk50; // 50
    s32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
};

// 0x8 bytes, as far as is known
struct S_C_006CBBAC_980
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x70 bytes, as far as is known
struct S_C_006CBBAC_97C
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
    s32 unk30; // 30
    s32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    s32 unk58; // 58
    f32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
};

// The same template as NpcStateBase, made for NpcShopManKinSta: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcShopManKinStaStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcShopManKinStaStateBase, NpcBase);
    NpcShopManKinStaStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00625EEC
    ~NpcShopManKinStaStateBase(); // 00186734
    virtual bool preCalc(); // 00625194 v18
    virtual void onSpeakStart(); // 00625CAC v64
    virtual void onSpeakEnd(); // 00625C0C v68
    virtual void onTalkJoin(); // 00625C44 v70
    virtual void onTalkEnd(); // 00625340 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 006258CC v8C
    virtual void startSagePose(s32 a1); // 00625604 v9C
    virtual void endSagePose(); // 00625B6C vA0
    void changeState(s32 state, u8 talkPhase); // 00625250
    void startSpeaking(); // 00625B9C

    StateMachine<NpcShopManKinSta> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcShopManKinStaStateBase::~NpcShopManKinStaStateBase()
{

}
