#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class ObjMoriblinShield;
struct S_ObjMoriblinShield_40C;

// 0x4 bytes, as far as is known
struct S_ObjMoriblinShield_40C
{
    u8 unk0[0x4];
};

// The shield that Link pulls off a Moriblin or a big soldier with the hookshot: it hangs on the hook, then falls and is gone.
// 0x47c bytes
class ObjMoriblinShield : public Actor
{
public:
    enum State {
        cState_Hook = 0,
        cState_Drop = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjMoriblinShield, Actor);
    ObjMoriblinShield(ActorParam* param); // 0033DF60
    ~ObjMoriblinShield(); // 0033E544
    virtual void calc(); // 0033DC60 v1C
    void enterHook(); // 0033DC48
    void executeHook(); // 0033DDF0
    void enterDrop(); // 0033DB6C
    void executeDrop(); // 0033DCD8

    StateMachine<ObjMoriblinShield> mStateMachine; // 40C
    ActorModel* mModel; // 430
    s32 mHookShotId; // 434
    sead::Matrix34f mBaseMatrix; // 438
    s32 mTumbleX; // 468
    s32 mTumbleZ; // 46C
    s32 mTumbleSpeedX; // 470
    s32 mTumbleSpeedY; // 474
    s32 mTumbleSpeedZ; // 478
};
