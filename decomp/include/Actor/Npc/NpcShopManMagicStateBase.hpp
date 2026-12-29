#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcShopManMagicBase;
class NpcShopManMagicStateBase;
struct S_C_006CC48C_960;
struct S_C_006CC48C_96C;
struct S_C_006CC48C_978;
struct S_C_006CC48C_97C;
struct S_C_006CC48C_980;

// 0x20 bytes, as far as is known
struct S_C_006CC48C_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_C_006CC48C_978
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

// 0x4 bytes, as far as is known
struct S_C_006CC48C_960
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_C_006CC48C_97C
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
struct S_C_006CC48C_980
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

// The same template as NpcStateBase, made for NpcShopManMagic and NpcShopManMagicUra: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcShopManMagicStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcShopManMagicStateBase, NpcBase);
    NpcShopManMagicStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0062DBE8
    ~NpcShopManMagicStateBase(); // 00186794
    virtual bool preCalc(); // 0062CEA8 v18
    virtual void onSpeakStart(); // 0062D9A8 v64
    virtual void onSpeakEnd(); // 0062D90C v68
    virtual void onTalkJoin(); // 0062D944 v70
    virtual void onTalkEnd(); // 0062D054 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0062D5E0 v8C
    virtual void startSagePose(s32 a1); // 0062D318 v9C
    virtual void endSagePose(); // 0062D880 vA0
    void changeState(s32 state, u8 talkPhase); // 0062CF64

    StateMachine<NpcShopManMagicBase> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcShopManMagicStateBase::~NpcShopManMagicStateBase()
{

}
