#pragma once

#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Event/ActorEventTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Event that can move the camera to a place while it runs, and gives it back at the end.
// 0x108 bytes
class CameraEvent : public ActorEvent
{
public:
    SEAD_RTTI_OVERRIDE(CameraEvent, ActorEvent);
    CameraEvent(const sead::SafeString& name, s32 actorId, s8 priority, bool endsOnClear); // 001663BC
    ~CameraEvent(); // 00166460
    virtual void start(); // 00166150 v10
    virtual bool calc(); // 0016625C v1C
    virtual void end(); // 001660D0 v20
    virtual void cancel(); // 00166188 v24
    virtual void abort(); // 002E1B68 v28
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual bool requestWithCamera(sead::Vector3f* target, CameraParam* param, bool canInterrupt); // 00165E7C v34
    virtual bool requestWithoutCamera(bool canInterrupt); // 00165F3C v38
    virtual void setCamera(sead::Vector3f* target, CameraParam* param, sead::Vector3f* limit); // 00165D88 v3C
    bool requestEnd(u16 frames); // 00165E28
    bool releaseCamera(); // 00165FB8
    void moveCamera(); // 00166010

    u8 unk4C[0x60];
    CameraRequest mCameraRequest; // AC
    sead::Vector3f mCameraTarget; // B4
    CameraParam mCameraParam; // C0
    u16 mBlendFrames; // EC
    u8 unkEE[0x2];
    f32 mTargetOffsetX; // F0
    f32 mTargetOffsetZ; // F4
    bool mIsEndRequested; // F8
    bool mIsCameraReleasePending; // F9
    bool mIsCameraMovePending; // FA
    bool mMovesCameraOnStart; // FB
    sead::Vector3f mCameraLimit; // FC
};

inline CameraEvent::~CameraEvent()
{
}
