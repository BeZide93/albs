#pragma once

#include "Actor/AreaLoad.hpp"
#include "Actor/Object/AreaWarpHoleDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/WarpHoleBase.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraRequest.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class AreaChangeDelegate;
class AreaWarpHole;
class CameraEvent;
class CollisionShape;
class Event;
struct S_AreaWarpHole_41C;
struct S_AreaWarpHole_440;

// 0x4 bytes, as far as is known
struct S_AreaWarpHole_41C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_AreaWarpHole_440
{
    u8 unk0[0x4];
};

// The warp hole that opens when its flag is on. Without a stage it leads back to the file selection.
// 0x484 bytes
class AreaWarpHole : public WarpHoleBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_Show = 1,
        cState_Hold = 2,
        cState_Near = 3,
        cState_Wait = 4,
    };

    SEAD_RTTI_OVERRIDE(AreaWarpHole, WarpHoleBase);
    AreaWarpHole(ActorParam* param); // 0019BE30
    ~AreaWarpHole(); // 0019C2FC
    virtual void calc(); // 0019BAF0 v1C
    virtual void onEventCalc(Event* event); // 0019B8B8 v28
    virtual void onPlayerLand(); // 0019B758 v4C
    virtual void onPlayerGo(); // 0019BC64 v50
    void enterHide(); // 0019B7D0
    void startArrivalCamera(); // 0019B9C4
    bool onContact(); // 0019BBC8
    void executeHide(); // 0019BCE8
    void enterShow(); // 0019B888
    void executeShow(); // 0019BDAC
    void enterHold(); // 0019B7D4
    void executeHold(); // 0019BD14
    void enterNear(); // 0019B848
    void executeNear(); // 0019BD80
    void enterWait(); // 0019B8B4
    void executeWait(); // 0019BE00

    AreaChangeDelegate* mChangeDelegate; // 40C
    CollisionShape* mShape; // 410
    f32 mShapeRadius; // 414
    CameraEvent* mCameraEvent; // 418
    StateMachine<AreaWarpHole> mStateMachine; // 41C
    Timer mTimer; // 440
    bool mIsEventRequested; // 44C
    bool mIsWarpRequested; // 44D
    bool mIsWarping; // 44E
    bool mIsEventEnded; // 44F
    xlink::HandleELink mLandEffect; // 450
    StageLocation mLocation; // 458
    AreaWarpHoleDelegate mOwnContactDelegate; // 464
    CameraRequest mCameraRequest; // 474
    s32 mCameraFrames; // 47C
    u16 mCameraReturnFrames; // 480
    u8 unk482[0x2];
};

extern f32 data_00709114;
extern s32 data_00709124;
