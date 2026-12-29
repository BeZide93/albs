#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class MojFanBase;
struct S_C_006C67AC_40C;
struct S_C_006C67AC_43C;

// 0x4 bytes, as far as is known
struct S_C_006C67AC_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C67AC_43C
{
    u8 unk0[0x4];
};

// Fan that a flag turns on or off after a delay.
// 0x450 bytes
class MojFanBase : public Actor
{
public:
    enum State {
        cState_Off = 0,
        cState_ToOn = 1,
        cState_On = 2,
        cState_ToOff = 3,
    };

    SEAD_RTTI_OVERRIDE(MojFanBase, Actor);
    MojFanBase(ActorParam* param); // 00137F88
    ~MojFanBase(); // 001510A0
    virtual void calc(); // 00137E14 v1C
    void enterOff(); // 00137CE4
    void executeOff(); // 00137EB0
    void enterToOn(); // 00137CE8
    void executeToOn(); // 00137F54
    void enterOn(); // 00137CE0
    void executeOn(); // 00137D78
    void enterToOff(); // 00137D30
    void executeToOff(); // 00137CAC

    StateMachine<MojFanBase> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mAnimator; // 434
    CollisionBody* mCollisionBody; // 438
    Timer mDelayTimer; // 43C
    bool mIsFlagInverted; // 448
    u8 unk449[0x3];
    f32 unk44C; // 44C
};

inline MojFanBase::~MojFanBase()
{

}

extern s32 cActorId_MojFanS;
extern s32 cActorId_MojFanL;
extern s32 cActorId_MojOutFanS;
extern s32 cActorId_MojOutFanL;
