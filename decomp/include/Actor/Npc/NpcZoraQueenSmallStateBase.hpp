#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcZoraQueenSmall;
class NpcZoraQueenSmallStateBase;
struct S_C_006CC01C_960;
struct S_C_006CC01C_96C;
struct S_C_006CC01C_978;
struct S_C_006CC01C_97C;
struct S_C_006CC01C_980;

// 0x4 bytes, as far as is known
struct S_C_006CC01C_960
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_C_006CC01C_978
{
    f32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x28];
};

// 0x20 bytes, as far as is known
struct S_C_006CC01C_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x30 bytes, as far as is known
struct S_C_006CC01C_980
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
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_C_006CC01C_97C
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
    f32 unk28; // 28
    f32 unk2C; // 2C
};

// The same template as NpcStateBase, made for NpcZoraQueenSmall: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcZoraQueenSmallStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcZoraQueenSmallStateBase, NpcBase);
    NpcZoraQueenSmallStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 00629B74
    ~NpcZoraQueenSmallStateBase(); // 00186764
    virtual bool preCalc(); // 00628E34 v18
    virtual void onSpeakStart(); // 00629934 v64
    virtual void onSpeakEnd(); // 00629898 v68
    virtual void onTalkJoin(); // 006298D0 v70
    virtual void onTalkEnd(); // 00628FE0 v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0062956C v8C
    virtual void startSagePose(s32 a1); // 006292A4 v9C
    virtual void endSagePose(); // 0062980C vA0
    void changeState(s32 state, u8 talkPhase); // 00628EF0

    StateMachine<NpcZoraQueenSmall> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    bool mUsesNpcRange; // 989
    u8 mKind; // 98A
    u8 unk98B[0x1];
};

inline NpcZoraQueenSmallStateBase::~NpcZoraQueenSmallStateBase()
{

}
