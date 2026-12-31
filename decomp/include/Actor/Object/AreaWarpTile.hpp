#pragma once

#include "Actor/Actor.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Object/AreaWarpTileDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class AreaChangeDelegate;
class AreaWarpTile;
class CollisionShape;
class Event;
struct S_AreaWarpTile_420;

// 0x4 bytes, as far as is known
struct S_AreaWarpTile_420
{
    u8 unk0[0x4];
};

// A warp tile: takes the player to another stage, or lets them arrive from there. It works once the player has stood off it.
// 0x470 bytes
class AreaWarpTile : public Actor
{
public:
    enum State {
        cState_WaitEntrance = 0,
        cState_Entrance = 1,
        cState_Exit = 2,
    };

    SEAD_RTTI_OVERRIDE(AreaWarpTile, Actor);
    AreaWarpTile(ActorParam* param); // 0019C724
    ~AreaWarpTile(); // 0019CDB8
    virtual void calc(); // 0019C608 v1C
    virtual void onEventCalc(Event* event); // 0019C53C v28
    void executeWaitEntrance(); // 0019C4B0
    void enterWaitEntrance(); // 0019C584
    bool onPlayerContact(); // 0019C67C
    void enterEntrance(); // 0019C424
    void executeEntrance(); // 0019C35C
    void enterExit(); // 0019C3E4
    void executeExit(); // 0019C720
    void playGoEvent(); // 0019C330

    AreaChangeDelegate* mChangeDelegate; // 40C
    ActorModel* mModel; // 410
    Animator* mAnimator; // 414
    CollisionShape* mShape; // 418
    f32 mHalfHeight; // 41C
    StateMachine<AreaWarpTile> mStateMachine; // 420
    Timer mTimer; // 444
    bool mIsArmed; // 450
    bool mIsWarpWanted; // 451
    bool mIsWarping; // 452
    u8 unk453[0x1];
    StageLocation mDestination; // 454
    AreaWarpTileDelegate mPlayerContactDelegate; // 460
};
