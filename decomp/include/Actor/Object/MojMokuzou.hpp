#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojMokuzouDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class MojMokuzou;
struct S_MojMokuzou_41C;
struct S_MojMokuzou_428;
struct S_MojMokuzou_428_0;
struct S_MojMokuzou_434;
struct S_MojMokuzou_43C;
class Shadow;

// 0x4 bytes, as far as is known
struct S_MojMokuzou_41C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_MojMokuzou_428_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_MojMokuzou_43C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojMokuzou_428
{
    S_MojMokuzou_428_0* unk0; // 0
    const char* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojMokuzou_434
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x460 bytes
class MojMokuzou : public Actor
{
public:
    enum State {
        cState_Wait = 0,
    };

    SEAD_RTTI_OVERRIDE(MojMokuzou, Actor);
    MojMokuzou(ActorParam* param); // 0013AB5C
    ~MojMokuzou(); // 0013B014
    virtual void calc(); // 0013AA90 v1C
    void enterWait(); // 0013AA38
    bool onHit(ContactInfo* contact); // 0013AA50
    void executeWait(); // 0013AB58

    CollisionBody* mCollisionBody; // 40C
    CollisionShape* mBodyShape; // 410
    ActorModel* mModel; // 414
    Shadow* mShadow; // 418
    StateMachine<MojMokuzou> mStateMachine; // 41C
    s16 mHitCooldown; // 440
    u8 unk442[0xe];
    MojMokuzouDelegate mHitDelegate; // 450
};
