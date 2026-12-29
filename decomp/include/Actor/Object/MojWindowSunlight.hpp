#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojWindowSunlightDelegate.hpp"
#include "Collision/Collider.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class MojWindowSunlight;
struct S_003392E4_2C;
struct S_MojWindowSunlight_40C;

// 0x4 bytes, as far as is known
struct S_MojWindowSunlight_40C
{
    u8 unk0[0x4];
};

// 0x2 bytes, as far as is known
struct S_003392E4_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// A closed window that lets in sunlight for good once it is broken by a bomb, fire or a shock wave.
// 0x4d4 bytes
class MojWindowSunlight : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Breaking = 1,
        cState_Broken = 2,
    };

    SEAD_RTTI_OVERRIDE(MojWindowSunlight, Actor);
    MojWindowSunlight(ActorParam* param); // 00339324
    ~MojWindowSunlight(); // 00339B2C
    virtual void calc(); // 0033912C v1C
    void enterWait(); // 00338C78
    void showMeshes(s32 state); // 00338DD0
    bool filterLightContact(ContactInfo* contact); // 0033924C
    bool onHit(ContactInfo* contact); // 003392E4
    void executeWait(); // 00339320
    void enterBreaking(); // 00339034
    void executeBreaking(); // 00338B7C
    void enterBroken(); // 00338D2C
    void executeBroken(); // 00338B78

    StateMachine<MojWindowSunlight> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mAnimator; // 434
    CollisionShape* mWindowShape; // 438
    CollisionShape* mLightShape; // 43C
    MojWindowSunlightDelegate mHitDelegate; // 440
    MojWindowSunlightDelegate mLightDelegate; // 450
    Collider mLightCollider; // 460
    Timer mFadeTimer; // 4C4
    bool mLightsFloorBelow; // 4D0
    u8 unk4D1[0x3];
};
