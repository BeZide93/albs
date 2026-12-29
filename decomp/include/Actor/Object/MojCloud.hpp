#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class MojCloud;
struct S_MojCloud_40C;

// 0x4 bytes, as far as is known
struct S_MojCloud_40C
{
    u8 unk0[0x4];
};

// A cloud that clears away once its flag is on.
// 0x440 bytes
class MojCloud : public Actor
{
public:
    enum State {
        cState_Appear = 0,
        cState_Disappear = 1,
    };

    SEAD_RTTI_OVERRIDE(MojCloud, Actor);
    MojCloud(ActorParam* param); // 004D8D50
    ~MojCloud(); // 004D930C
    virtual void calc(); // 004D8C70 v1C
    void executeAppear(); // 004D8B6C
    void enterAppear(); // 004D8C68
    void enterDisappear(); // 004D8C6C
    void executeDisappear(); // 004D8C64

    StateMachine<MojCloud> mStateMachine; // 40C
    ActorModel* mModel; // 430
    s32 unk434; // 434
    Animator* mMaterialAnimator; // 438
    Animator* mAnimator; // 43C
};
