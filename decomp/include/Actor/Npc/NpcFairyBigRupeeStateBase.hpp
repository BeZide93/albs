#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcFairyBigRupee;
class NpcFairyBigRupeeStateBase;
struct S_C_006CBA90_960;
struct S_C_006CBA90_96C;
struct S_C_006CBA90_978;
struct S_C_006CBA90_97C;
struct S_C_006CBA90_980;

// 0x4 bytes, as far as is known
struct S_C_006CBA90_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CBA90_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x38 bytes, as far as is known
struct S_C_006CBA90_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_C_006CBA90_980
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    u8 unk20[0x8];
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_C_006CBA90_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
};

// The same template as NpcStateBase, made for NpcFairyBigRupee: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcFairyBigRupeeStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcFairyBigRupeeStateBase, NpcBase);
    NpcFairyBigRupeeStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00625040
    ~NpcFairyBigRupeeStateBase(); // 00186728
    virtual bool preCalc(); // 00624350 v18
    virtual void onSpeakStart(); // 00624E04 v64
    virtual void onSpeakEnd(); // 00624D68 v68
    virtual void onTalkJoin(); // 00624DA0 v70
    virtual void onTalkEnd(); // 006244FC v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 00624A3C v8C
    virtual void startSagePose(s32 a1); // 006247C0 v9C
    virtual void endSagePose(); // 00624CDC vA0
    void changeState(s32 state, u8 talkPhase); // 0062440C
    void exitHide(s32 next); // 006248AC

    StateMachine<NpcFairyBigRupee> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcFairyBigRupeeStateBase::~NpcFairyBigRupeeStateBase()
{

}
