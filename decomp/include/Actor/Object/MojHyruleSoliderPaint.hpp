#pragma once

#include "Actor/Actor.hpp"
#include "Collision/CollisionBody.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class MojHyruleSoliderPaint;
struct S_MojHyruleSoliderPaint_40C;
struct S_MojHyruleSoliderPaint_418;
struct S_MojHyruleSoliderPaint_418_0;
struct S_MojHyruleSoliderPaint_424;
struct S_MojHyruleSoliderPaint_42C;

// 0x4 bytes, as far as is known
struct S_MojHyruleSoliderPaint_40C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_MojHyruleSoliderPaint_418_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_MojHyruleSoliderPaint_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojHyruleSoliderPaint_418
{
    S_MojHyruleSoliderPaint_418_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojHyruleSoliderPaint_424
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x488 bytes
class MojHyruleSoliderPaint : public Actor
{
public:
    enum State {
        cState_Appear = 0,
        cState_Disappear = 1,
    };

    SEAD_RTTI_OVERRIDE(MojHyruleSoliderPaint, Actor);
    MojHyruleSoliderPaint(ActorParam* param); // 0039B7C0
    ~MojHyruleSoliderPaint(); // 0039BF14
    virtual void calc(); // 0039B600 v1C
    void executeAppear(); // 0039B5E0
    void enterAppear(); // 0039B5E8
    void updateShape(); // 0039B6F8
    void enterDisappear(); // 0039B5F4
    void executeDisappear(); // 0039B5E4

    StateMachine<MojHyruleSoliderPaint> mStateMachine; // 40C
    ActorModel* mModel; // 430
    CollisionBody mCollisionBody; // 434
    CollisionShape* mShape; // 47C
    Animator* mAnimator; // 480
    s32 mLastFrame; // 484
};
