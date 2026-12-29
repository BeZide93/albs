#pragma once

#include "Actor/Object/MojTombJointCallback.hpp"
#include "Actor/Object/PushPullActor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class MojTombBase;
struct S_C_006C8ED4_4F0;

// 0x4 bytes, as far as is known
struct S_C_006C8ED4_4F0
{
    u8 unk0[0x4];
};

// A gravestone that the player pushes away from the front; a flag remembers that it is open.
// 0x550 bytes
class MojTombBase : public PushPullActor
{
public:
    enum State {
        cState_Close = 0,
        cState_Move = 1,
        cState_Open = 2,
    };

    SEAD_RTTI_OVERRIDE(MojTombBase, PushPullActor);
    MojTombBase(ActorParam* param); // 001768A4
    ~MojTombBase(); // 00176F88
    virtual void calc(); // 00176760 v1C
    virtual s32 getAction(ActionInfo* info); // 005244C0 v4C
    virtual s32 getHoldFrames(); // 0052456C v54
    virtual bool canMove(s32 direction); // 00176664 v58
    virtual bool canMoveTo(sead::Vector3f* position); // 001766B4 v5C
    virtual bool isAtTarget(); // 00524564 v68
    virtual void getMoveDelta(sead::Vector3f* delta); // 005244A8 v70
    virtual sead::Vector3f* getMovePosition(); // 0052449C v78
    virtual sead::Vector3f* getPrevMovePosition(); // 0052455C v7C
    void executeClose(); // 00176314
    void enterClose(); // 00176504
    void enterMove(); // 00176370
    void executeMove(); // 001767D4
    void enterOpen(); // 00176418
    void executeOpen(); // 001768A0

    StateMachine<MojTombBase> mStateMachine; // 4F0
    MojTombJointCallback mJointCallback; // 514
    ActorModel* mModel; // 52C
    Animator* mAnimator; // 530
    sead::Vector3f mTombPosition; // 534
    sead::Vector3f mPrevTombPosition; // 540
    bool mStaysOpen; // 54C
    u8 unk54D[0x3];
};

inline MojTombBase::~MojTombBase()
{

}

extern sead::SafeString sMojTombAnimNames[1];
