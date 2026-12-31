#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojWindDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class MojWindBase;
struct S_C_006C8FC8_40C;
struct S_C_006C8FC8_4A4;

// 0x4 bytes, as far as is known
struct S_C_006C8FC8_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C8FC8_4A4
{
    u8 unk0[0x4];
};

// A current of air that carries the player and those who follow along its length.
// 0x510 bytes
class MojWindBase : public Actor
{
public:
    enum State {
        cState_Off = 0,
        cState_ToOn = 1,
        cState_On = 2,
        cState_ToOff = 3,
    };

    SEAD_RTTI_OVERRIDE(MojWindBase, Actor);
    MojWindBase(ActorParam* param); // 001779DC
    ~MojWindBase(); // 0017878C
    virtual void calc(); // 001774B4 v1C
    void enterOff(); // 001770DC
    bool onHit(ContactInfo* contact); // 00177178
    bool filterPlayer(ContactInfo* contact); // 00177360
    void executeOff(); // 00177878
    void enterToOn(); // 001770E8
    void executeToOn(); // 00177924
    void enterOn(); // 001770D0
    void executeOn(); // 00177390
    void enterToOff(); // 00177130
    void executeToOff(); // 00176FB0

    StateMachine<MojWindBase> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mAnimator; // 434
    Animator* mCurrentAnimator; // 438
    CollisionShape* mShape; // 43C
    Collider mCollider; // 440
    Timer mDelayTimer; // 4A4
    bool mIsLarge; // 4B0
    bool mIsFlagInverted; // 4B1
    u8 unk4B2[0x2];
    f32 mAlpha; // 4B4
    f32 mLength; // 4B8
    sead::Vector3f mWindVelocity; // 4BC
    bool mIsPlayerInside; // 4C8
    u8 unk4C9[0x3];
    sead::Matrix33f mRotation; // 4CC
    MojWindDelegate mHitDelegate; // 4F0
    MojWindDelegate mPlayerFilter; // 500
};

inline MojWindBase::~MojWindBase()
{

}
