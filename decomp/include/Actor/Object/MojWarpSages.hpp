#pragma once

#include "Actor/AreaLoad.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojWarpSagesDelegate.hpp"
#include "Actor/Object/WarpHoleBase.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraRequest.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionShape;
class Event;
class MojWarpSages;
struct S_MojWarpSages_414;
struct S_MojWarpSages_438;

// 0x4 bytes, as far as is known
struct S_MojWarpSages_414
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojWarpSages_438
{
    u8 unk0[0x4];
};

// Warp hole that leads out of the sages' room; it opens when its flag is on.
// 0x47c bytes
class MojWarpSages : public WarpHoleBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_Show = 1,
        cState_Hold = 2,
        cState_Wait = 3,
    };

    SEAD_RTTI_OVERRIDE(MojWarpSages, WarpHoleBase);
    MojWarpSages(ActorParam* param); // 001C7538
    ~MojWarpSages(); // 001C7B14
    virtual void calc(); // 001C70E4 v1C
    virtual void onEventCalc(Event* event); // 001C6EB0 v28
    virtual void onPlayerLand(); // 001C6CD0 v4C
    virtual void onPlayerGo(); // 001C722C v50
    void enterHide(); // 001C6DF4
    bool onContact(); // 001C71BC
    void executeHide(); // 001C7300
    void enterShow(); // 001C6E20
    void executeShow(); // 001C74D4
    void enterHold(); // 001C6DF8
    void executeHold(); // 001C73CC
    void enterWait(); // 001C6EAC
    void executeWait(); // 001C7508
    void startArrivalCamera(); // 001C6FA8

    CollisionShape* mShape; // 40C
    f32 mShapeRadius; // 410
    StateMachine<MojWarpSages> mStateMachine; // 414
    Timer mTimer; // 438
    bool mIsSceneAdvanceRequested; // 444
    bool mIsWarpRequested; // 445
    bool mIsWarping; // 446
    bool mHasAdvancedScene; // 447
    xlink::HandleELink mLandEffect; // 448
    StageLocation mLocation; // 450
    MojWarpSagesDelegate mOwnContactDelegate; // 45C
    CameraRequest mCameraRequest; // 46C
    s32 mCameraFrames; // 474
    u8 unk478; // 478
    u8 unk479[0x3];
};

extern s32 sSageRoomCameraMgrActorId;
