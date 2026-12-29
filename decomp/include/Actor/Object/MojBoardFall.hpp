#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojBoardFallDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CameraEvent;
class Collider;
class CollisionBody;
class CollisionShape;
class Event;
class MojBoardFall;
struct S_001BE498;
struct S_MojBoardFall_40C;
struct S_MojBoardFall_44C;

// 0x4 bytes, as far as is known
struct S_MojBoardFall_40C
{
    u8 unk0[0x4];
};

// 0x62 bytes, as far as is known
struct S_MojBoardFall_44C
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x20 bytes, as far as is known
struct S_001BE498
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// Board that falls over when the player walks behind it as a painting, and stays down.
// 0x46c bytes
class MojBoardFall : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_FallDown = 1,
        cState_FallDownStay = 2,
    };

    SEAD_RTTI_OVERRIDE(MojBoardFall, Actor);
    MojBoardFall(ActorParam* param); // 001BE498
    ~MojBoardFall(); // 001BED08
    virtual void calc(); // 001BE3C8 v1C
    virtual void onEventCalc(Event* event); // 001BE128 v28
    virtual bool isInRange(); // 001BE2A4 v34
    bool onContact(); // 001BDD6C
    void enterWait(); // 001BDEEC
    void registerCollisionBody(); // 001BDEF0
    void executeWait(); // 001BE440
    void enterFallDown(); // 001BE004
    void executeFallDown(); // 001BDD88
    void enterFallDownStay(); // 001BE2A8
    void executeFallDownStay(); // 001BE000
    void updateAttackShape(); // 001BE1E8

    StateMachine<MojBoardFall> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mAnimator; // 434
    CameraEvent* mCameraEvent; // 438
    CollisionShape* mBodyShape; // 43C
    CollisionShape* mContactShape; // 440
    CollisionBody* mCollisionBody; // 444
    CollisionShape* mAttackShape; // 448
    Collider* mAttackCollider; // 44C
    s32 mAngularVelocity; // 450
    s32 mAngleX; // 454
    MojBoardFallDelegate mOwnContactDelegate; // 458
    bool mIsCameraRequested; // 468
    u8 unk469[0x3];
};

extern f32 data_00708C9C;
extern u8 data_00708CA4[];
extern s32 data_00708CAC;
extern s32 sMojBoardFallAcceleration;
extern s32 sMojBoardFallMaxSpeed;
