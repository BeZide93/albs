#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSunlightContactDelegate.hpp"
#include "Collision/Collider.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class MojSunlight;
struct S_MojSunlight_40C;

// 0x4 bytes, as far as is known
struct S_MojSunlight_40C
{
    u8 unk0[0x4];
};

// A patch of sunlight that hurts the ghost EnemyGhini.
// 0x4b0 bytes
class MojSunlight : public Actor
{
public:
    enum State {
        cState_Hide = 0,
        cState_Wait = 1,
        cState_ToLong = 2,
        cState_Long = 3,
    };

    SEAD_RTTI_OVERRIDE(MojSunlight, Actor);
    MojSunlight(ActorParam* param); // 00175B08
    ~MojSunlight(); // 001762E8
    virtual void calc(); // 0017592C v1C
    void enterHide(); // 001756AC
    bool filterContact(ContactInfo* contact); // 00175A14
    void executeHide(); // 00175AAC
    void enterWait(); // 001756BC
    void executeWait(); // 00175ADC
    void enterToLong(); // 001758FC
    void executeToLong(); // 00175694
    void enterLong(); // 001756EC
    void executeLong(); // 00175AD8
    void updateMeshes(u8 kind, bool isLong); // 0017571C

    StateMachine<MojSunlight> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mAnimator; // 434
    CollisionShape* mShape; // 438
    MojSunlightContactDelegate mContactFilter; // 43C
    Collider mCollider; // 44C
};
