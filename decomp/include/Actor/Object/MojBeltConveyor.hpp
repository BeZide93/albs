#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojBeltConveyorTouchDelegate.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class CollisionBody;
class CollisionShapeOrientedBox;
class MojBeltConveyor;
struct S_MojBeltConveyor_40C;
struct S_MojBeltConveyor_414;
struct S_MojBeltConveyor_428;
struct S_MojBeltConveyor_454;

// 0x1c bytes, as far as is known
struct S_MojBeltConveyor_454
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_MojBeltConveyor_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojBeltConveyor_414
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_MojBeltConveyor_428
{
    u8 unk0[0x4];
};

// A conveyor belt that carries the player along and changes its direction with a flag.
// 0x480 bytes
class MojBeltConveyor : public Actor
{
public:
    enum State {
        cState_Play = 0,
        cState_Back = 1,
    };

    SEAD_RTTI_OVERRIDE(MojBeltConveyor, Actor);
    MojBeltConveyor(ActorParam* param); // 002C5E88
    ~MojBeltConveyor(); // 002C64D4
    virtual void calc(); // 002C5B68 v1C
    virtual void postCalc(s32 result); // 002C5B04 v20
    void createCollision(); // 002C5740
    void playAnim(s32 anim); // 002C58C8
    void initAnimator(); // 002C59A8
    void enterPlay(); // 002C5B34
    void onTouch(s32* actorId, bool isTouching); // 002C5B3C
    void movePlayer(); // 002C5C3C
    void executePlay(); // 002C5E5C
    void enterBack(); // 002C58C0
    void executeBack(); // 002C5E30
    F3 getMove(); // 005445F8

    sead::PtrArrayImpl mModels; // 40C
    MojBeltConveyorTouchDelegate mTouchDelegate; // 418
    StateMachine<MojBeltConveyor> mStateMachine; // 428
    Animator* mAnimator; // 44C
    CollisionShapeOrientedBox* mShape; // 450
    CollisionBody* mCollisionBody; // 454
    sead::Vector3f mShapePosition; // 458
    s32 mLength; // 464
    s32 mWidth; // 468
    f32 mAngleCos; // 46C
    f32 mAngleSin; // 470
    f32 mSpeed; // 474
    f32 mAnimSpeed; // 478
    bool mIsPlayerOn; // 47C
    bool mIsShapeShifted; // 47D
    bool mIsMoving; // 47E
    u8 unk47F[0x1];
};

extern sead::SafeString sMojBeltConveyorMaterialAnimNames[2];
