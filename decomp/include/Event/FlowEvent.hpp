#pragma once

#include "Event/CameraEvent.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class CameraParam;
class FlowEvent;
class FlowPlayer;
struct S_00165D84;
struct S_00165D84__;
struct S_C_006D3AD0_108;
struct S_C_006D3AD0_13C;

// 0xc bytes, as far as is known
struct S_00165D84
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00165D84__
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x40 bytes, as far as is known
struct S_C_006D3AD0_13C
{
    u8 unk0; // 0
    u8 unk1[0x3e];
    u8 unk3F; // 3F
};

// 0x4 bytes, as far as is known
struct S_C_006D3AD0_108
{
    u8 unk0[0x4];
};

// An event that plays a flowchart and ends with it.
// 0x184 bytes, as far as is known
class FlowEvent : public CameraEvent
{
public:
    enum State {
        cState_Normal = 0,
        cState_CameraMove = 1,
        cState_Wait = 2,
        cState_Pop = 3,
    };

    SEAD_RTTI_OVERRIDE(FlowEvent, CameraEvent);
    FlowEvent(const sead::SafeString& name, s32 actorId, s8 priority, bool endsOnClear); // 00230DD0
    ~FlowEvent(); // 002312F4
    virtual void start(); // 00230A08 v10
    virtual void suspend(); // 002309C4 v14
    virtual void resume(); // 00230D18 v18
    virtual bool calc(); // 00230ADC v1C
    virtual void end(); // 00230958 v20
    virtual void cancel(); // 00230AAC v24
    virtual void abort(); // 00230D94 v28
    virtual bool requestWithCamera(sead::Vector3f* target, CameraParam* param, bool canInterrupt); // 00165E78 v34
    virtual bool requestWithoutCamera(bool canInterrupt); // 00165F38 v38
    virtual void setCamera(sead::Vector3f* target, CameraParam* param, sead::Vector3f* limit); // 00165D84 v3C
    virtual FlowPlayer* getFlowPlayer() = 0; // v40
    virtual void startAreaChange(); // 002307D8 v44
    void executeNormal(); // 002307DC
    void executeCameraMove(); // 002307E0
    void executeWait(); // 00230D78
    void executePop(); // 00230D40

    StateMachine<FlowEvent> mStateMachine; // 108
    s32 mWaitFrames; // 12C
    bool mIsStateDone; // 130
    bool mBlocksMenu; // 131
    u8 unk132[0x2];
    s32 mCameraActorId; // 134
    sead::FixedSafeString<64> mStartLabel; // 138
};

bool isCameraBlendEnd(); // 00165F84
