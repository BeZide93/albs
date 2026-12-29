#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/PullSwitchBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class Event;
class MojSwitchWater;
struct S_0027FF60;
struct S_MojSwitchWater_4BC;
struct S_MojSwitchWater_4E0;
struct S_MojSwitchWater_4E4;
struct S_MojSwitchWater_4EC;
class WaitEvent;

// 0x4 bytes, as far as is known
struct S_MojSwitchWater_4BC
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_MojSwitchWater_4E0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_MojSwitchWater_4E4
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_MojSwitchWater_4EC
{
    u8 unk0[0x4];
};

// 0x34 bytes, as far as is known
struct S_0027FF60
{
    u8 unk0[0x2e];
    u16 unk2E; // 2E
    u8 unk30[0x2];
    u16 unk32; // 32
};

// Lever with two handles that raises or lowers the water by one of three levels: the right one raises it, the left one lowers it.
// 0x518 bytes
class MojSwitchWater : public PullSwitchBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_PullingWait = 1,
        cState_Move = 2,
        cState_Reset = 3,
        cState_Event = 4,
    };

    SEAD_RTTI_OVERRIDE(MojSwitchWater, PullSwitchBase);
    MojSwitchWater(ActorParam* param); // 0027FF60
    ~MojSwitchWater(); // 00280618
    virtual void calc(); // 0027FBE4 v1C
    virtual void onEventCalc(Event* event); // 0027FA98 v28
    virtual bool isAtStart(); // 0027FB74 v58
    virtual bool onPullEnd(); // 0027F610 v60
    virtual bool canPull(); // 0027F434 v64
    void updateWaterLevel(); // 0027F1E0
    void enterWait(); // 0027F470
    void initLevelAnim(); // 0027F4D8
    void updateModel(); // 0027F56C
    void createCollisionBodies(); // 0027F674
    void stopLevelAnim(); // 0027FB10
    void executeWait(); // 0027FF28
    void enterPullingWait(); // 0027FB04
    void executePullingWait(); // 0027F7F8
    void enterMove(); // 0027F46C
    void executeMove(); // 0027FE60
    void enterReset(); // 0027F4D4
    void executeReset(); // 0027F14C
    void enterEvent(); // 0027F488
    void executeEvent(); // 0027EEC8

    ActorModel* mModel; // 4B0
    Animator* mAnimator; // 4B4
    Animator* mLevelAnimator; // 4B8
    StateMachine<MojSwitchWater> mStateMachine; // 4BC
    CollisionBody* mBody; // 4E0
    CollisionBody* mHandleBody; // 4E4
    CollisionShape* mBodyShape; // 4E8
    s32 mWaterLevel; // 4EC
    s32 mShownWaterLevel; // 4F0
    u8 unk4F4; // 4F4
    bool mIsAtLimit; // 4F5
    bool mIsRaising; // 4F6
    u8 unk4F7[0x1];
    Timer mLevelTimer; // 4F8
    s32 mRightHandleJoint; // 504
    s32 mLeftHandleJoint; // 508
    f32 mHandleRestZ; // 50C
    bool mIsEventRequested; // 510
    u8 unk511[0x3];
    WaitEvent* mWaitEvent; // 514
};
