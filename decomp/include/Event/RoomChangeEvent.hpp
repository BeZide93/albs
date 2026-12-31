#pragma once

#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Event/Event.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorBase;
class RoomExit;

// While the player goes into another room: moves the camera there and wakes the actors of that room.
// 0x84 bytes
class RoomChangeEvent : public Event
{
public:
    SEAD_RTTI_OVERRIDE(RoomChangeEvent, Event);
    RoomChangeEvent(); // 002FDFE8
    ~RoomChangeEvent(); // 002FE07C
    virtual void start(); // 002FDCEC v10
    virtual bool calc(); // 002FDE84 v1C
    virtual void end(); // 002FDBC4 v20
    virtual void cancel(); // 002FDE24 v24
    virtual void abort(); // 002FDFDC v28
    virtual bool isActorActive(ActorBase* actor); // 00549BD0 v2C
    void calcCamera(); // 002FD2CC
    bool requestByMenu(); // 002FD59C
    bool requestFloor(RoomExit* exit, bool showsOldRooms); // 002FD5E4
    bool requestNext(RoomExit* exit, sead::Vector3f* direction, bool isSameStage); // 002FD784
    bool requestFloorScaled(RoomExit* exit); // 002FDB40
    bool finish(bool isForced); // 002FD11C

    CameraRequest mCameraRequest; // 30
    sead::Vector3f mCameraAt; // 38
    CameraParam mCameraParam; // 44
    s32 mRoom; // 70
    s32 mPrevRoom; // 74
    s32 mFrame; // 78
    RoomChangeKind mKind; // 7C
    bool mIsEnding; // 7D
    bool mReleasesCamera; // 7E
    bool mHasUraTextures; // 7F
    bool mIsPlayerScaled; // 80
    u8 unk81[0x3];
};
