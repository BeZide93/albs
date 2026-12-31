#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcShopManItemStateBase;
struct S_0062E30C_0;
struct S_0062E534_0;
struct S_0062E534_774;
struct S_0062E534_774_0;
struct S_0062E748_0;
struct S_C_006CC5A8_960;
struct S_C_006CC5A8_96C;
struct S_C_006CC5A8_978;
struct S_C_006CC5A8_97C;
struct S_C_006CC5A8_980;

// 0x20 bytes, as far as is known
struct S_C_006CC5A8_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_C_006CC5A8_978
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

// 0xb0 bytes, as far as is known
struct S_0062E30C_0
{
    u8 unk0[0x98];
    s32 unk98; // 98
    u8 unk9C[0x10];
    s32 unkAC; // AC
};

// 0xb0 bytes, as far as is known
struct S_0062E534_0
{
    u8 unk0[0x98];
    s32 unk98; // 98
    u8 unk9C[0x10];
    s32 unkAC; // AC
};

// 0x24 bytes, as far as is known
struct S_0062E534_774_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0xb0 bytes, as far as is known
struct S_0062E748_0
{
    u8 unk0[0x98];
    s32 unk98; // 98
    u8 unk9C[0xc];
    s32 unkA8; // A8
    s32 unkAC; // AC
};

// 0x4 bytes, as far as is known
struct S_C_006CC5A8_960
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_C_006CC5A8_97C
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
struct S_C_006CC5A8_980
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

// 0x4 bytes, as far as is known
struct S_0062E534_774
{
    S_0062E534_774_0* unk0; // 0
};

// The same template as NpcStateBase, made for the shopkeepers from NpcShopManItem to NpcShopManStallkeeper: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcShopManItemStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcShopManItemStateBase, NpcBase);
    NpcShopManItemStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0062EA7C
    ~NpcShopManItemStateBase(); // 001867A0
    virtual bool preCalc(); // 0062DD3C v18
    virtual void onSpeakStart(); // 0062E83C v64
    virtual void onSpeakEnd(); // 0062E7A0 v68
    virtual void onTalkJoin(); // 0062E7D8 v70
    virtual void onTalkEnd(); // 0062DEE8 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0062E474 v8C
    virtual void startSagePose(s32 a1); // 0062E1AC v9C
    virtual void endSagePose(); // 0062E714 vA0
    void changeState(s32 state, u8 talkPhase); // 0062DDF8
    void initStates(); // 00374AC4

    StateMachine<NpcShopManItemStateBase> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcShopManItemStateBase::~NpcShopManItemStateBase()
{

}
