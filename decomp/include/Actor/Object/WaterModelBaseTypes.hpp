#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
struct S_C_006D507C_43C;
struct S_C_006D507C_460;
class WaterModelBase;

// 0x4 bytes, as far as is known
struct S_C_006D507C_43C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D507C_460
{
    u8 unk0[0x4];
};

// Base of the big water models of the dungeons, waterfalls and basins that a flag turns on or off.
// 0x470 bytes
class WaterModelBase : public Actor
{
public:
    enum State {
        cState_Close = 0,
        cState_WaitToOpen = 1,
        cState_ToOpen = 2,
        cState_Open = 3,
        cState_WaitToClose = 4,
        cState_ToClose = 5,
    };

    SEAD_RTTI_OVERRIDE(WaterModelBase, Actor);
    WaterModelBase(ActorParam* param); // 00242ED4
    ~WaterModelBase(); // 00243D60
    virtual void calc(); // 00242B84 v1C
    void executeClose(); // 00241D20
    void enterClose(); // 002424EC
    void updateSplash(); // 00242844
    void enterWaitToOpen(); // 00242AFC
    void executeWaitToOpen(); // 002426F8
    void enterToOpen(); // 002425F4
    void executeToOpen(); // 00241E48
    void enterOpen(); // 002423F4
    void executeOpen(); // 00242C94
    void enterWaitToClose(); // 00242B40
    void executeWaitToClose(); // 00242810
    void enterToClose(); // 002427EC
    void executeToClose(); // 00242328

    ActorModel* mModel; // 40C
    Animator* mFlowAnimator; // 410
    Animator* mFordAnimator; // 414
    Animator* mSwitchAnimator; // 418
    CollisionBody* mClosedBody; // 41C
    CollisionBody* mOpenBody; // 420
    CollisionBody* mFixedBody; // 424
    xlink::HandleELink mSplashEffect; // 428
    sead::Vector3f mSplashPosition; // 430
    StateMachine<WaterModelBase> mStateMachine; // 43C
    Timer mWaitTimer; // 460
    bool mIsFlagInverted; // 46C
    u8 unk46D[0x3];
};

inline WaterModelBase::~WaterModelBase()
{

}
