#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcCommander;
class NpcCommanderStateBase;
struct S_C_006CA7B4_960;
struct S_C_006CA7B4_96C;
struct S_C_006CA7B4_978;
struct S_C_006CA7B4_97C;
struct S_C_006CA7B4_980;

// 0x4 bytes, as far as is known
struct S_C_006CA7B4_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CA7B4_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x28 bytes, as far as is known
struct S_C_006CA7B4_978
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
};

// 0x28 bytes, as far as is known
struct S_C_006CA7B4_97C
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
};

// 0x28 bytes, as far as is known
struct S_C_006CA7B4_980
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
};

// The same template as NpcStateBase, made for NpcCommander: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcCommanderStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcCommanderStateBase, NpcBase);
    NpcCommanderStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00615880
    ~NpcCommanderStateBase(); // 0018665C
    virtual bool preCalc(); // 00614B40 v18
    virtual void onSpeakStart(); // 00615640 v64
    virtual void onSpeakEnd(); // 006155A4 v68
    virtual void onTalkJoin(); // 006155DC v70
    virtual void onTalkEnd(); // 00614CEC v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 00615278 v8C
    virtual void startSagePose(s32 a1); // 00614FB0 v9C
    virtual void endSagePose(); // 00615518 vA0
    void changeState(s32 state, u8 talkPhase); // 00614BFC

    StateMachine<NpcCommander> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcCommanderStateBase::~NpcCommanderStateBase()
{

}
