#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcPriestGirl;
class NpcPriestGirlStateBase;
struct S_C_006CAF78_960;
struct S_C_006CAF78_96C;
struct S_C_006CAF78_978;
struct S_C_006CAF78_97C;
struct S_C_006CAF78_980;

// 0x4 bytes, as far as is known
struct S_C_006CAF78_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CAF78_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x28 bytes, as far as is known
struct S_C_006CAF78_978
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
struct S_C_006CAF78_980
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
struct S_C_006CAF78_97C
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

// The same template as NpcStateBase, made for NpcPriestGirl: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcPriestGirlStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcPriestGirlStateBase, NpcBase);
    NpcPriestGirlStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0061BE94
    ~NpcPriestGirlStateBase(); // 001866B0
    virtual bool preCalc(); // 0061B154 v18
    virtual void onSpeakStart(); // 0061BC54 v64
    virtual void onSpeakEnd(); // 0061BBB8 v68
    virtual void onTalkJoin(); // 0061BBF0 v70
    virtual void onTalkEnd(); // 0061B300 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0061B88C v8C
    virtual void startSagePose(s32 a1); // 0061B5C4 v9C
    virtual void endSagePose(); // 0061BB2C vA0
    void changeState(s32 state, u8 talkPhase); // 0061B210

    StateMachine<NpcPriestGirl> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 mKind; // 989
    u8 unk98A[0x2];
};

inline NpcPriestGirlStateBase::~NpcPriestGirlStateBase()
{

}
