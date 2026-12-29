#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojTrapFloatDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShape;
class ContactInfo;
class MojTrapFloat;
class RailMover;
struct S_001C62B4;
struct S_001C62B4_2C;
struct S_0065BE00;
struct S_MojTrapFloat_414;
class Shadow;

// 0x30 bytes, as far as is known
struct S_001C62B4
{
    u8 unk0[0x2c];
    S_001C62B4_2C* unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_MojTrapFloat_414
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0065BE00
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x2 bytes, as far as is known
struct S_001C62B4_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// Spinning trap that floats along a rail; ice stops it for a while.
// 0x4d8 bytes
class MojTrapFloat : public Actor
{
public:
    enum State {
        cState_Move = 0,
        cState_Stop = 1,
        cState_Recover = 2,
    };

    SEAD_RTTI_OVERRIDE(MojTrapFloat, Actor);
    MojTrapFloat(ActorParam* param); // 001C6690
    ~MojTrapFloat(); // 001C6CA4
    virtual void calc(); // 001C6500 v1C
    virtual void postCalc(s32 result); // 001C608C v20
    bool onHit(ContactInfo* contact); // 001C62B4
    void enterMove(); // 001C6350
    void updatePosition(); // 001C6354
    void executeMove(); // 001C65DC
    void enterStop(); // 0014FC70
    void executeStop(); // 001C6664
    void enterRecover(); // 001C64C4
    void executeRecover(); // 001C60D0
    void exitRecover(s32 next); // 001C643C

    ActorModel* mModel; // 40C
    Shadow* mShadow; // 410
    StateMachine<MojTrapFloat> mStateMachine; // 414
    RailMover* mRailMover; // 438
    Collider mCollider; // 43C
    CollisionShape* mShape; // 4A0
    sead::Vector3f mShakeOffset; // 4A4
    Timer mRecoverTimer; // 4B0
    s32 mShakePhase; // 4BC
    f32 mShakeRate; // 4C0
    s16 mHitCooldown; // 4C4
    u8 unk4C6[0x2];
    MojTrapFloatDelegate mHitDelegate; // 4C8
};
