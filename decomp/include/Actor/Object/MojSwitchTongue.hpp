#pragma once

#include "Actor/Object/PullSwitchBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShapeOrientedBox;
class MojSwitchTongue;
struct S_MojSwitchTongue_4B8;
struct S_MojSwitchTongue_4E0;

// 0x1c bytes, as far as is known
struct S_MojSwitchTongue_4E0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_MojSwitchTongue_4B8
{
    u8 unk0[0x4];
};

// A switch in the shape of a tongue that the player pulls out.
// 0x4ec bytes
class MojSwitchTongue : public PullSwitchBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_Reverse = 2,
        cState_End = 3,
    };

    SEAD_RTTI_OVERRIDE(MojSwitchTongue, PullSwitchBase);
    MojSwitchTongue(ActorParam* param); // 002CA184
    ~MojSwitchTongue(); // 002CA8D8
    virtual void calc(); // 002C9F30 v1C
    virtual bool onPullEnd(); // 002C9D2C v60
    virtual bool canPull(); // 002C9BF0 v64
    void enterWait(); // 002C9C60
    void updateModel(); // 002C9C78
    void createCollisionBodies(); // 002C9DA0
    void executeWait(); // 002CA134
    void enterMove(); // 002C9C04
    void executeMove(); // 002CA010
    void enterReverse(); // 002C9F2C
    void executeReverse(); // 002C9BB0
    void executeEnd(); // 002CA00C

    ActorModel* mModel; // 4B0
    Animator* mAnimator; // 4B4
    StateMachine<MojSwitchTongue> mStateMachine; // 4B8
    CollisionBody* mCollisionBody; // 4DC
    CollisionBody* mHandleBody; // 4E0
    CollisionShapeOrientedBox* mShape; // 4E4
    bool mIsLocked; // 4E8
    bool mHasPlayedEnd; // 4E9
    u8 unk4EA[0x2];
};
