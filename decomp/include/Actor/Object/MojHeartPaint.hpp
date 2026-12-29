#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojHeartPaintDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class MojHeartPaint;
struct S_0023F9EC__2C;
struct S_MojHeartPaint_40C;
struct S_MojHeartPaint_418;
struct S_MojHeartPaint_418_0;
struct S_MojHeartPaint_424;
struct S_MojHeartPaint_42C;

// 0x4 bytes, as far as is known
struct S_MojHeartPaint_40C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_MojHeartPaint_418_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2 bytes, as far as is known
struct S_0023F9EC__2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// 0x8 bytes, as far as is known
struct S_MojHeartPaint_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojHeartPaint_418
{
    S_MojHeartPaint_418_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojHeartPaint_424
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// A heart painted on a wall, which only a player in the wall can take.
// 0x44c bytes
class MojHeartPaint : public Actor
{
public:
    enum State {
        cState_Appear = 0,
        cState_Disappear = 1,
    };

    SEAD_RTTI_OVERRIDE(MojHeartPaint, Actor);
    MojHeartPaint(ActorParam* param); // 0023FAD4
    ~MojHeartPaint(); // 002400F4
    virtual void calc(); // 0023F828 v1C
    void executeAppear(); // 0023F824
    void updateModel(); // 0023F8D8
    void enterAppear(); // 0023F9E4
    void enterDisappear(); // 0023F9E8
    void executeDisappear(); // 0023F9E0
    bool onHit(ContactInfo* contact); // 0023F9EC

    StateMachine<MojHeartPaint> mStateMachine; // 40C
    ActorModel* mModel; // 430
    CollisionShape* mShape; // 434
    Animator* mMaterialAnimator; // 438
    MojHeartPaintDelegate mHitDelegate; // 43C
};
