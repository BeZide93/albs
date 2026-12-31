#pragma once

#include "Event/CameraEvent.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class CameraParam;

// Shows a place away from the player for a while; the camera can follow it while it moves. The player may stand still meanwhile.
// 0x11c bytes
class CameraFocusEvent : public CameraEvent
{
public:
    SEAD_RTTI_OVERRIDE(CameraFocusEvent, CameraEvent);
    CameraFocusEvent(const sead::SafeString& name, s32 actorId, s8 priority, bool endsOnClear); // 002FCBCC
    ~CameraFocusEvent(); // 002FCC04
    virtual void suspend(); // 002FCB1C v14
    virtual void resume(); // 002FCBAC v18
    virtual bool calc(); // 002FCB6C v1C
    virtual void cancel(); // 002FCB3C v24
    virtual bool isActorActive(ActorBase* actor); // 005495EC v2C
    virtual bool requestWithCamera(sead::Vector3f* target, CameraParam* param, bool canInterrupt); // 002FCAC0 v34
    virtual bool requestWithoutCamera(bool canInterrupt); // 002FCAD0 v38
    void stopPlayer(); // 002FCAD4
    void releasePlayer(); // 002FCAF8

    s32 mActiveActorId; // 108
    sead::Vector3f mTarget; // 10C
    bool mIsTargetMoving; // 118
    bool mStopsPlayer; // 119
    u8 unk11A[0x2];
};
