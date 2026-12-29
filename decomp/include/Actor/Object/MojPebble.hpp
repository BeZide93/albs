#pragma once

#include "Actor/Actor.hpp"
#include "Collision/CollisionBody.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class MojPebble;
struct S_MojPebble_414;
struct S_MojPebble_420;
struct S_MojPebble_420_0;
struct S_MojPebble_42C;
struct S_MojPebble_434;

// 0x4 bytes, as far as is known
struct S_MojPebble_414
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_MojPebble_420_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_MojPebble_434
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojPebble_420
{
    S_MojPebble_420_0* unk0; // 0
    const char* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojPebble_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// A pebble that lies on the ground as an obstacle; its material has a light animation.
// 0x484 bytes
class MojPebble : public Actor
{
public:
    enum State {
        cState_Wait = 0,
    };

    SEAD_RTTI_OVERRIDE(MojPebble, Actor);
    MojPebble(ActorParam* param); // 0050B78C
    ~MojPebble(); // 0050BC74
    virtual void calc(); // 0050B6E4 v1C
    void enterWait(); // 0050B604
    void playAnim(s32 anim, f32 frame, f32 speed); // 0050B61C
    void executeWait(); // 0050B788

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    StateMachine<MojPebble> mStateMachine; // 414
    CollisionShape* mShape; // 438
    CollisionBody mBody; // 43C
};

extern sead::SafeString sMojPebbleLightMaterialAnimNames[1];
