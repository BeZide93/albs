#pragma once

#include "Actor/Object/PullSwitchBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class MojSwitchPull;
struct S_MojSwitchPull_4C0;
struct S_MojSwitchPull_4E8;
class Shadow;

// 0x1c bytes, as far as is known
struct S_MojSwitchPull_4E8
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_MojSwitchPull_4C0
{
    u8 unk0[0x4];
};

// 0x4f4 bytes
class MojSwitchPull : public PullSwitchBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_Reverse = 2,
        cState_End = 3,
    };

    SEAD_RTTI_OVERRIDE(MojSwitchPull, PullSwitchBase);
    MojSwitchPull(ActorParam* param); // 00241554
    ~MojSwitchPull(); // 00241CA0
    virtual void calc(); // 00241300 v1C
    virtual bool onPullEnd(); // 002410F4 v60
    void enterWait(); // 00240FD8
    void updateModel(); // 0024100C
    void createBodies(); // 00241164
    void executeWait(); // 00241520
    void enterMove(); // 00240F7C
    void executeMove(); // 00241400
    void enterReverse(); // 002412FC
    void executeReverse(); // 00240F40
    void executeEnd(); // 002413FC

    ActorModel* mModel; // 4B0
    Animator* mAnimator; // 4B4
    Shadow* mShadow; // 4B8
    Shadow* mHandleShadow; // 4BC
    StateMachine<MojSwitchPull> mStateMachine; // 4C0
    CollisionBody* mBaseBody; // 4E4
    CollisionBody* mHandleBody; // 4E8
    CollisionShape* mBaseShape; // 4EC
    bool mIsEndSoundPlayed; // 4F0
    u8 unk4F1[0x3];
};
