#pragma once

#include "Actor/Npc/NpcMountaineerStateBase.hpp"
#include "Actor/Npc/ThrownRockState.hpp"
#include "Camera/CameraParam.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class NpcAnimEntry;
class NpcModelInfo;
class NpcMountaineer;
class NpcParam;
struct S_NpcMountaineer_9E4;
struct S_NpcMountaineer_9E8;
class Shadow;

// 0x4 bytes, as far as is known
struct S_NpcMountaineer_9E4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcMountaineer_9E8
{
    u8 unk0[0x4];
};

// Rosso, who carries a rock, strikes a pose with it and throws it away.
// 0x9f4 bytes
class NpcMountaineer : public NpcMountaineerStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Sample = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcMountaineer, NpcMountaineerStateBase);
    NpcMountaineer(ActorParam* param); // 00284F18
    ~NpcMountaineer(); // 00285664
    virtual bool preCalc(); // 00283D08 v18
    virtual void postCalc(s32 result); // 004BC9C8 v20
    virtual void onEventCalc(Event* event); // 00284D64 v28
    virtual bool updateTalkAction(s32 action); // 00284460 v54
    virtual bool playAnimByName(const sead::SafeString& name); // 0028482C v5C
    virtual void onSpeakStart(); // 00284EF8 v64
    virtual void updateNpc(); // 00283D34 v90
    virtual void playAnim(u8 anim, s32 blendFrames); // 00284B24 vAC
    void updateRocks(); // 00283DD8
    bool updateAction(); // 00284528
    void advanceRockState(); // 00284D7C
    bool updateWait(bool looksAtPlayer); // 00620C18
    void enterWait(); // 00620F6C
    void executeWait(); // 00621514
    void enterWalk(); // 0062100C
    void executeWalk(); // 00621524
    void enterEvent(); // 00621194
    void executeEvent(); // 00620898
    void enterEventEnd(); // 006213A8
    void executeEventEnd(); // 00620EB4
    void exitEventEnd(s32 next); // 006213A4
    void enterHide(); // 00620F20
    void executeHide(); // 00621510
    void exitHide(s32 next); // 00620EF8
    void enterSample(); // 00284B20
    void executeSample(); // 00283D30

    Shadow* mLeftRockShadow; // 98C
    Shadow* mRightRockShadow; // 990
    sead::Vector3f mRockPosition; // 994
    sead::Vector3f mRockVelocity; // 9A0
    s32 mCameraRequestId; // 9AC
    CameraParam mCameraParam; // 9B0
    s32 mLeftHandJoint; // 9DC
    s32 mRightHandJoint; // 9E0
    s32 mActionFrames; // 9E4
    s32 mRockFrames; // 9E8
    u8 mAction; // 9EC
    u8 mActionStep; // 9ED
    u8 mKind; // 9EE
    bool mIsRockThrown; // 9EF
    ThrownRockState mRockState; // 9F0
    bool mIsInStaffroll; // 9F1
    u8 unk9F2[0x2];
};

extern s32 sMountaineerRockAngleX;
extern s32 sMountaineerRockAngleY;
extern s32 sMountaineerRockAngleZ;
extern s32 sMountaineerThrowAngle;
extern s32 sMountaineerTurnSpeed;
extern s32 sMountaineerRockFlyAngle;
extern sead::SafeString sNpcMountaineerLeftHandJointNames[1];
extern sead::SafeString sNpcMountaineerRightHandJointNames[1];
extern NpcAnimEntry sNpcMountaineerAnimTable[11];
extern NpcModelInfo sNpcMountaineerModelInfo;
extern sead::SafeString sNpcMountaineerExtraAnimNames[4];
extern sead::Vector3f sMountaineerRockOffset;
extern sead::Vector3f sMountaineerRockShadowScale;
extern sead::Vector3f sMountaineerRightRockOffset;
extern sead::Vector3f sMountaineerLeftRockOffset;
extern sead::Vector3f sMountaineerHandRockShadowScale;
extern NpcParam sNpcMountaineerParam;
