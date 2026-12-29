#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class MojColiseumAudience;
struct S_MojColiseumAudience_40C;

// 0x4 bytes, as far as is known
struct S_MojColiseumAudience_40C
{
    u8 unk0[0x4];
};

// The audience of an arena; its animation gets faster once all enemies are gone.
// 0x43c bytes
class MojColiseumAudience : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Kill = 1,
    };

    SEAD_RTTI_OVERRIDE(MojColiseumAudience, Actor);
    MojColiseumAudience(ActorParam* param); // 003717C4
    ~MojColiseumAudience(); // 00371D64
    virtual void calc(); // 003715BC v1C
    void enterWait(); // 003715A4
    void executeWait(); // 0037166C
    void enterKill(); // 0037158C
    void executeKill(); // 00371668

    StateMachine<MojColiseumAudience> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mAnimator; // 434
    bool mHasSeenEnemies; // 438
    u8 unk439[0x3];
};
