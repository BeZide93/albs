#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojLoruleBarrierPhase.hpp"
#include "Event/CameraEvent.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class Event;
class MojLoruleBarrier;
struct S_00307CDC_2D0;
struct S_00307F2C_450;
struct S_00307F2C_450_14;
struct S_00307F2C_564;
struct S_00307FF8_564;
struct S_00308048_448;
struct S_00308110_564;
struct S_MojLoruleBarrier_40C;

// 0x18 bytes, as far as is known
struct S_00307F2C_450
{
    u8 unk0[0x14];
    S_00307F2C_450_14* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00307FF8_564
{
    u8 unk0[0x4];
};

// 0x24 bytes, as far as is known
struct S_00308048_448
{
    u8 unk0[0x20];
    s32* unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_00308110_564
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojLoruleBarrier_40C
{
    u8 unk0[0x4];
};

// 0x1cc bytes, as far as is known
struct S_00307CDC_2D0
{
    u8 unk0[0x1c8];
    s32 unk1C8; // 1C8
};

// 0x20 bytes, as far as is known
struct S_00307F2C_450_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x4 bytes, as far as is known
struct S_00307F2C_564
{
    u8 unk0[0x4];
};

// The barrier around Lorule Castle. It breaks in a scene of its own when its flag is on.
// 0x568 bytes
class MojLoruleBarrier : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_OnStart = 1,
        cState_OnBreak = 2,
        cState_WaitOpen = 3,
    };

    SEAD_RTTI_OVERRIDE(MojLoruleBarrier, Actor);
    MojLoruleBarrier(ActorParam* param); // 003083F0
    ~MojLoruleBarrier(); // 00308B08
    virtual void calc(); // 003082A0 v1C
    virtual void onEventCalc(Event* event); // 003081E4 v28
    virtual bool isInRange(); // 00308298 v34
    void updateAnim(); // 00307E68
    void enterWait(); // 0030810C
    void executeWait(); // 00308378
    void createAnimators(); // 00307CDC
    void startBreakAnim(); // 00308048
    void enterOnStart(); // 003081B0
    void executeOnStart(); // 00307FF8
    void enterOnBreak(); // 00308198
    void executeOnBreak(); // 00307F2C
    void enterWaitOpen(); // 003081B4
    void executeWaitOpen(); // 00308110

    StateMachine<MojLoruleBarrier> mStateMachine; // 40C
    CollisionShape* mBodyShape; // 430
    CollisionBody* mCollisionBody; // 434
    sead::Vector2f mTextureOffsets[2]; // 438
    ActorModel* mModel; // 448
    Animator* mWaitAnimator; // 44C
    Animator* mBreakAnimator; // 450
    u8 unk454[0x4];
    CameraEvent mEvent; // 458
    MojLoruleBarrierPhase mPhase; // 560
    u8 unk561[0x3];
    s32 mFrames; // 564
};

extern sead::Vector3f sMojLoruleBarrierModelOffset;
