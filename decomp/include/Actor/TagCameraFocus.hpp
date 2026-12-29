#pragma once

#include "Actor/Actor.hpp"
#include "Camera/CameraParam.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CameraFocusEvent;
class Event;
struct S_TagCameraFocus_418;
class TagCameraFocus;

// 0x4 bytes, as far as is known
struct S_TagCameraFocus_418
{
    u8 unk0[0x4];
};

// Shows another actor with the camera when its first flag goes on or the second one off, such as a door that opens.
// 0x468 bytes
class TagCameraFocus : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(TagCameraFocus, Actor);
    TagCameraFocus(ActorParam* param); // 00298B90
    ~TagCameraFocus(); // 00298C70
    virtual void calc(); // 00298394 v1C
    virtual void onEventCalc(Event* event); // 00297E28 v28
    virtual bool isInRange(); // 00298224 v34
    void initialize(); // 002982F4

    bool mIsInitialized; // 40C
    bool mIsRequested; // 40D
    bool mIsStartFlagTurnedOn; // 40E
    bool mIsEndFlagTurnedOff; // 40F
    bool mIsDone; // 410
    bool mIsEventStarting; // 411
    u8 unk412[0x2];
    CameraFocusEvent* mEvent; // 414
    s32 mFramesLeft; // 418
    s32 mOpenDelay; // 41C
    CameraParam mCameraParam; // 420
    s32 mTargetId; // 44C
    bool mHasTarget; // 450
    s8 mWasStartFlagOn; // 451
    s8 mWasEndFlagOn; // 452
    u8 unk453[0x1];
    s32 mTargetPlacementId; // 454
    sead::Vector3f mTargetOffset; // 458
    s32 mLightFocusId; // 464
};

extern s32 cActorId_TagCameraFocus;
