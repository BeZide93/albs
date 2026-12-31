#pragma once

#include "Actor/Actor.hpp"
#include "Collision/CollisionBody.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShapeOrientedBox;
class MojSoliderPaint;
struct S_MojSoliderPaint_40C;
struct S_MojSoliderPaint_48C;

// 0x4 bytes, as far as is known
struct S_MojSoliderPaint_48C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojSoliderPaint_40C
{
    u8 unk0[0x4];
};

// A painting of a soldier who comes out of it when the player stands near.
// 0x490 bytes
class MojSoliderPaint : public Actor
{
public:
    enum State {
        cState_Appear = 0,
        cState_Disappear = 1,
        cState_ChangeAppear = 2,
        cState_ChangeAppearWait = 3,
        cState_Erase = 4,
    };

    SEAD_RTTI_OVERRIDE(MojSoliderPaint, Actor);
    MojSoliderPaint(ActorParam* param); // 002C8598
    ~MojSoliderPaint(); // 002C8C10
    virtual void calc(); // 002C8514 v1C
    void executeAppear(); // 002C816C
    void summonEnemy(); // 002C81E8
    void enterAppear(); // 002C82E8
    void updateModel(); // 002C8348
    void updateShape(); // 002C83FC
    void enterDisappear(); // 002C833C
    void executeDisappear(); // 002C82A0
    void enterChangeAppear(); // 002C84EC
    void executeChangeAppear(); // 002C82F4
    void enterChangeAppearWait(); // 002C8500
    void executeChangeAppearWait(); // 002C84C4
    void enterErase(); // 002C82DC
    void executeErase(); // 002C8168

    StateMachine<MojSoliderPaint> mStateMachine; // 40C
    ActorModel* mModel; // 430
    CollisionBody mCollisionBody; // 434
    CollisionShapeOrientedBox* mShape; // 47C
    Animator* mAnimator; // 480
    s32 mLastFrame; // 484
    f32 mModelScale; // 488
    s32 mTimer; // 48C
};
