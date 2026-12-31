#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcGameKokko;
class NpcGameKokkoStateBase;
struct S_C_006CA8D0_960;
struct S_C_006CA8D0_96C;
struct S_C_006CA8D0_978;
struct S_C_006CA8D0_97C;
struct S_C_006CA8D0_980;

// 0x4 bytes, as far as is known
struct S_C_006CA8D0_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CA8D0_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x28 bytes, as far as is known
struct S_C_006CA8D0_978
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
struct S_C_006CA8D0_980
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
struct S_C_006CA8D0_97C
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

// The same template as NpcStateBase, made for NpcGameKokko: a state machine that speaking and events switch.
// 0x988 bytes, as far as is known
class NpcGameKokkoStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcGameKokkoStateBase, NpcBase);
    NpcGameKokkoStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00616714
    ~NpcGameKokkoStateBase(); // 00186668
    virtual bool preCalc(); // 006159D4 v18
    virtual void onSpeakStart(); // 006164D4 v64
    virtual void onSpeakEnd(); // 00616438 v68
    virtual void onTalkJoin(); // 00616470 v70
    virtual void onTalkEnd(); // 00615B80 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0061610C v8C
    virtual void startSagePose(s32 a1); // 00615E44 v9C
    virtual void endSagePose(); // 006163AC vA0
    void changeState(s32 state, u8 talkPhase); // 00615A90

    StateMachine<NpcGameKokko> mStateMachine; // 960
    s32 mFirstState; // 984
};

inline NpcGameKokkoStateBase::~NpcGameKokkoStateBase()
{

}
