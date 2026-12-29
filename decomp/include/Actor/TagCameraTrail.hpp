#pragma once

#include "Actor/ActorBase.hpp"
#include "Actor/TagCameraTrailStep.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CameraFocusEvent;
class Event;
class RailMover;

// Moves the camera along a rail, in an event of its own or as the trail that CameraMgr::startTrail begins.
// 0x3a0 bytes
class TagCameraTrail : public ActorBase
{
public:
    SEAD_RTTI_OVERRIDE(TagCameraTrail, ActorBase);
    TagCameraTrail(ActorParam* param); // 002992E0
    ~TagCameraTrail(); // 0029942C
    virtual void calc(); // 002990A4 v1C
    virtual void onEventCalc(Event* event); // 00298E64 v28
    virtual void executeWait(); // 00298DA0 v34
    virtual void executeMove(); // 00298C74 v38
    virtual void executeEnd(); // 00298DF8 v3C
    virtual void executeRiddleWait(); // 00299014 v40

    s32 unk320; // 320
    s32 unk324; // 324
    s32 unk328; // 328
    s32 unk32C; // 32C
    s32 unk330; // 330
    s32 unk334; // 334
    s32 unk338; // 338
    u8 unk33C[0xc];
    u8 unk348; // 348
    u8 unk349; // 349
    bool mIsCameraPending; // 34A
    bool mIsTrail; // 34B
    s32 mEndFrames; // 34C
    RailMover* mRailMover; // 350
    TagCameraTrailStep mStep; // 354
    u8 unk355[0x3];
    CameraFocusEvent* mEvent; // 358
    u8 mCameraParamIndex; // 35C
    bool mIsMovePending; // 35D
    bool mIsReleasePending; // 35E
    bool mIsEventStarting; // 35F
    sead::Vector3f mCameraTarget; // 360
    CameraParam mCameraParam; // 36C
    CameraRequest mCameraRequest; // 398
};
