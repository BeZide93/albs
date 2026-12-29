#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchSunlightDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class MojSwitchSunlight;
struct S_00338098_2C;
struct S_MojSwitchSunlight_414;

// 0x4 bytes, as far as is known
struct S_MojSwitchSunlight_414
{
    u8 unk0[0x4];
};

// 0x2 bytes, as far as is known
struct S_00338098_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// Lights up when its flag is on. A sword only bounces off it.
// 0x454 bytes
class MojSwitchSunlight : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_SwitchOn = 1,
        cState_Shine = 2,
    };

    SEAD_RTTI_OVERRIDE(MojSwitchSunlight, Actor);
    MojSwitchSunlight(ActorParam* param); // 003382D4
    ~MojSwitchSunlight(); // 003389C8
    virtual void calc(); // 003381DC v1C
    bool onHit(ContactInfo* contact); // 00338098
    void enterWait(); // 003380FC
    void executeWait(); // 003382A8
    void enterSwitchOn(); // 003381D8
    void executeSwitchOn(); // 00338100
    void enterShine(); // 003381D4
    void executeShine(); // 00338094

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    StateMachine<MojSwitchSunlight> mStateMachine; // 414
    CollisionBody* mCollisionBody; // 438
    CollisionShape* mShape; // 43C
    s16 mRecoilTimer; // 440
    u8 unk442[0x2];
    MojSwitchSunlightDelegate mHitDelegate; // 444
};
