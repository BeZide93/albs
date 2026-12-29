#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojCurtainDelegate.hpp"
#include "Collision/CollisionBody.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class FadeStepper;
class MojCurtain;
struct S_MojCurtain_40C;

// 0x4 bytes, as far as is known
struct S_MojCurtain_40C
{
    u8 unk0[0x4];
};

// Goes from one value to another; its progress runs from 0 to 1.
// 0x1c bytes, as far as is known
class FadeStepper
{
public:
    f32 mStart; // 0
    f32 mEnd; // 4
    f32 mStep; // 8
    f32 mProgress; // C
    f32 mValue; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

// Curtain that a sword cuts and fire burns; it stays gone.
// 0x4a4 bytes
class MojCurtain : public Actor
{
public:
    enum State {
        cState_Appear = 0,
        cState_Erase = 1,
        cState_CutCurtain = 2,
        cState_Burning = 3,
    };

    SEAD_RTTI_OVERRIDE(MojCurtain, Actor);
    MojCurtain(ActorParam* param); // 0013696C
    ~MojCurtain(); // 00137288
    virtual void calc(); // 0013646C v1C
    void executeAppear(); // 001363D0
    void updateModel(); // 001364F0
    void enterAppear(); // 00136718
    void enterErase(); // 00136624
    void executeErase(); // 001363BC
    void enterCutCurtain(); // 001367EC
    void executeCutCurtain(); // 00136678
    void enterBurning(); // 0013671C
    void executeBurning(); // 00136400
    bool onHit(ContactInfo* contact); // 001368FC

    StateMachine<MojCurtain> mStateMachine; // 40C
    ActorModel* mModel; // 430
    CollisionBody mCollisionBody; // 434
    CollisionShape* mHitShape; // 47C
    CollisionShape* mBodyShape; // 480
    Animator* mAnimator; // 484
    Animator* mMaterialAnimator; // 488
    MojCurtainDelegate mHitDelegate; // 48C
    f32 mAlpha; // 49C
    FadeStepper* mFade; // 4A0
};

extern sead::SafeString sMojCurtainAnimNames[3];
extern sead::SafeString sMojCurtainMaterialAnimNames[2];
