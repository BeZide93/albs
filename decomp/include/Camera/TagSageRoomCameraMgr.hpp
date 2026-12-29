#pragma once

#include "Actor/Actor.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class CameraEvent;
class Event;
struct S_004BFC24;
struct S_TagSageRoomCameraMgr_420;
struct S_TagSageRoomCameraMgr_4BC;
struct S_TagSageRoomCameraMgr_4E0;
struct S_TagSageRoomCameraMgr_4E0_0;
class TagSageRoomCameraMgr;

// 0x38 bytes, as far as is known
struct S_TagSageRoomCameraMgr_4E0_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x258 bytes, as far as is known
struct S_TagSageRoomCameraMgr_4BC
{
    u8 unk0[0x258];
};

// 0x4 bytes, as far as is known
struct S_TagSageRoomCameraMgr_420
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004BFC24
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_TagSageRoomCameraMgr_4E0
{
    S_TagSageRoomCameraMgr_4E0_0* unk0; // 0
};

// The camera in the room of the sages: from the player's arrival by the rescued sage to the Triforce of Courage.
// 0x4e4 bytes
class TagSageRoomCameraMgr : public Actor
{
public:
    enum State {
        cState_AppearPlayer = 0,
        cState_AppearSage = 1,
        cState_AppearTriForceBrave = 2,
        cState_AppearWarpHole = 3,
        cState_PlayerFree = 4,
        cState_PlayerExit = 5,
        cState_AppearTriForce = 6,
        cState_RiseEndTriForce = 7,
        cState_RiseSagesPlaceStep = 8,
        cState_GetTriForce = 9,
        cState_GetEndTriForce = 10,
    };

    SEAD_RTTI_OVERRIDE(TagSageRoomCameraMgr, Actor);
    TagSageRoomCameraMgr(ActorParam* param); // 00391618
    ~TagSageRoomCameraMgr(); // 00391CAC
    virtual void calc(); // 003914D4 v1C
    virtual void onEventCalc(Event* event); // 00390404 v28
    virtual bool isInRange(); // 00390B68 v34
    void executeAppearPlayer(); // 00390400
    void enterAppearPlayer(); // 00390B70
    void enterAppearSage(); // 00390888
    void executeAppearSage(); // 00390338
    void enterAppearTriForceBrave(); // 003914C0
    void executeAppearTriForceBrave(); // 003911E4
    void enterAppearWarpHole(); // 00390E98
    void executeAppearWarpHole(); // 003907DC
    void enterPlayerFree(); // 0039098C
    void executePlayerFree(); // 00390340
    void enterPlayerExit(); // 0039088C
    void executePlayerExit(); // 0039033C
    void enterAppearTriForce(); // 00390E74
    void executeAppearTriForce(); // 003904CC
    void enterRiseEndTriForce(); // 003911F8
    void executeRiseEndTriForce(); // 00390B64
    void enterRiseSagesPlaceStep(); // 003912B4
    void executeRiseSagesPlaceStep(); // 00391078
    void enterGetTriForce(); // 003909C8
    void executeGetTriForce(); // 0039038C
    void enterGetEndTriForce(); // 00390F6C
    void executeGetEndTriForce(); // 003907F4
    bool advance(); // 00391558
    void followRise(sead::Vector3f* move); // 00390098

    CameraRequest mRequest; // 40C
    CameraRequest mEndRequest; // 414
    bool mIsStarted; // 41C
    bool mHasArrived; // 41D
    bool mIsEventCameraRequested; // 41E
    u8 unk41F[0x1];
    StateMachine<TagSageRoomCameraMgr> mStateMachine; // 420
    sead::Vector3f mTarget; // 444
    sead::Vector3f mAt; // 450
    CameraParam mParam; // 45C
    CameraParam mResumeParam; // 488
    s32 mFrames; // 4B4
    s32 mTurnFrames; // 4B8
    s32 mRiseFrames; // 4BC
    s32 mFollowFrames; // 4C0
    s32 mFollowTurnFrames; // 4C4
    s32 mFollowTurnAngle; // 4C8
    s32 mReleaseFrames; // 4CC
    u8 unk4D0[0x4];
    s32 mSageId; // 4D4
    s32 mTriForceId; // 4D8
    s32 mWarpId; // 4DC
    CameraEvent* mCameraEvent; // 4E0
};

extern f32 data_00708BC0;
