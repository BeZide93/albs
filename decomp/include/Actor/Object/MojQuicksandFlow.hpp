#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class MojQuicksand_;
struct S_MojQuicksand__418;

// 0x4 bytes, as far as is known
struct S_MojQuicksand__418
{
    u8 unk0[0x4];
};

// The quicksand that falls or flows (MojQuicksandFall, MojQuicksandFlow, MojQuicksandF3W); hidden until its flag is on.
// 0x450 bytes
class MojQuicksand_ : public Actor
{
public:
    enum State {
        cState_Hide = 0,
        cState_Appear = 1,
        cState_Wait = 2,
    };

    SEAD_RTTI_OVERRIDE(MojQuicksand_, Actor);
    MojQuicksand_(ActorParam* param); // 0035BE50
    ~MojQuicksand_(); // 0035C6B0
    virtual void calc(); // 0035BD94 v1C
    virtual void postCalc(s32 result); // 0035BB74 v20
    virtual bool isInRange(); // 0035BD4C v34
    void updateModel(); // 0035BCBC
    void enterHide(); // 0035BB94
    void executeHide(); // 0035BE0C
    void enterAppear(); // 0035BC48
    void executeAppear(); // 0035BAFC
    void enterWait(); // 0035BBC4
    void executeWait(); // 0035BE4C

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    Animator* mWaitAnimator; // 414
    StateMachine<MojQuicksand_> mStateMachine; // 418
    Timer mTimer; // 43C
    bool mIsShown; // 448
    u8 unk449[0x3];
    CollisionBody* mCollisionBody; // 44C
};
