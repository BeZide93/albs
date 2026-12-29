#pragma once

#include "Actor/Npc/NpcBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class NpcBlacksmithWifeUra;
class NpcBlacksmithWifeUraStateBase;
struct S_C_006CC6C4_960;
struct S_C_006CC6C4_96C;
struct S_C_006CC6C4_978;
struct S_C_006CC6C4_97C;
struct S_C_006CC6C4_980;

// 0x4 bytes, as far as is known
struct S_C_006CC6C4_960
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_C_006CC6C4_96C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x28 bytes, as far as is known
struct S_C_006CC6C4_978
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
};

// 0x28 bytes, as far as is known
struct S_C_006CC6C4_980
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
};

// 0x28 bytes, as far as is known
struct S_C_006CC6C4_97C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
};

// The same template as NpcStateBase, made for NpcBlacksmithWifeUra: a state machine that speaking and events switch.
// 0x98c bytes, as far as is known
class NpcBlacksmithWifeUraStateBase : public NpcBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcBlacksmithWifeUraStateBase, NpcBase);
    NpcBlacksmithWifeUraStateBase(ActorParam* param, s32 firstState, s8 runAnim, NpcModelInfo* model); // 0062F910
    ~NpcBlacksmithWifeUraStateBase(); // 001867AC
    virtual bool preCalc(); // 0062EBD0 v18
    virtual void onSpeakStart(); // 0062F6D0 v64
    virtual void onSpeakEnd(); // 0062F634 v68
    virtual void onTalkJoin(); // 0062F66C v70
    virtual void onTalkEnd(); // 0062ED7C v74
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 0062F308 v8C
    virtual void startSagePose(s32 a1); // 0062F040 v9C
    virtual void endSagePose(); // 0062F5A8 vA0
    void changeState(s32 state, u8 talkPhase); // 0062EC8C

    StateMachine<NpcBlacksmithWifeUra> mStateMachine; // 960
    s32 mFirstState; // 984
    u8 mTalkPhase; // 988
    u8 unk989[0x3];
};

inline NpcBlacksmithWifeUraStateBase::~NpcBlacksmithWifeUraStateBase()
{

}
