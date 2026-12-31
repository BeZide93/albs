#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojRupeePaintDelegate.hpp"
#include "Collision/Collider.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class MojRupeePaint;
struct S_002402C4__2C;
struct S_MojRupeePaint_40C;
struct S_MojRupeePaint_418;
struct S_MojRupeePaint_418_0;
struct S_MojRupeePaint_424;
struct S_MojRupeePaint_42C;

// 0x4 bytes, as far as is known
struct S_MojRupeePaint_40C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_MojRupeePaint_418_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2 bytes, as far as is known
struct S_002402C4__2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// 0x8 bytes, as far as is known
struct S_MojRupeePaint_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojRupeePaint_418
{
    S_MojRupeePaint_418_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojRupeePaint_424
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// A rupee painted on a wall, which only a player in the wall can take.
// 0x4b4 bytes
class MojRupeePaint : public Actor
{
public:
    enum State {
        cState_Appear = 0,
        cState_Disappear = 1,
    };

    SEAD_RTTI_OVERRIDE(MojRupeePaint, Actor);
    MojRupeePaint(ActorParam* param); // 002403C4
    ~MojRupeePaint(); // 00240ACC
    virtual void calc(); // 00240104 v1C
    void executeAppear(); // 00240100
    void updateModel(); // 002401B4
    void enterAppear(); // 002402BC
    void enterDisappear(); // 002402C0
    void executeDisappear(); // 002402B8
    bool onHit(ContactInfo* contact); // 002402C4

    StateMachine<MojRupeePaint> mStateMachine; // 40C
    ActorModel* mModel; // 430
    CollisionShape* mShape; // 434
    Collider mCollider; // 438
    MojRupeePaintDelegate mHitDelegate; // 49C
    u8 mKind; // 4AC
    u8 unk4AD[0x3];
    Animator* mMaterialAnimator; // 4B0
};
