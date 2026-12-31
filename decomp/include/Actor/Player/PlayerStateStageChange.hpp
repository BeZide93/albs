#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Camera/CameraRequest.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Actor;
class AreaChangeScene;
class DynamicMesh;
class Event;
class FissureModel;
class H3dAnimElement;
class H3dAnimation;
class H3dBoneTransform;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateStageChange;
struct S_0013346C_C;
struct S_C_006E8964_98;
struct S_C_006E8964_B0;
struct S_C_006E8964_E8;
class SoundMgr;

// 0x4 bytes, as far as is known
struct S_C_006E8964_E8
{
    u8 unk0[0x4];
};

// 0x34 bytes, as far as is known
struct S_C_006E8964_98
{
    u8 unk0[0x2e];
    u16 unk2E; // 2E
    u16 unk30; // 30
    u16 unk32; // 32
};

// 0x4 bytes, as far as is known
struct S_C_006E8964_B0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0013346C_C
{
    H3dAnimElement* unk0; // 0
};

// The player leaves a stage or comes into one: on foot, falling, swimming, by stairs or through a fissure.
// 0xf8 bytes, as far as is known
class PlayerStateStageChange : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateStageChange, PlayerState);
    PlayerStateStageChange(PlayerStateArg* a1); // 003A9BC8
    ~PlayerStateStageChange(); // 003A9CAC
    virtual void enter(PlayerStateChange* change); // 003A5EA4 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 003A7A14 v14
    virtual void onEventCalc(Event* event); // 003A7730 v18
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 0055E648 v24
    AreaChangeScene* findStairs(s32 kind); // 003A5CFC
    bool walkToTarget(bool keepsAngle, f32 speed); // 003A762C
    bool isEventFinished(); // 003A78A8
    bool climbTo(sead::Vector3f* target, bool canArrive, f32 speedY); // 003A7928

    u8 unk64[0xc];
    sead::Vector3f mTarget; // 70
    sead::Vector3f mStartPosition; // 7C
    u8 unk88; // 88
    bool mIsSwimming; // 89
    u8 unk8A; // 8A
    bool mHasLanded; // 8B
    bool mIsJumping; // 8C
    s8 unk8D; // 8D
    u8 unk8E[0x2];
    FissureModel* mFissureModel; // 90
    s32 unk94; // 94
    Actor* mFissure; // 98
    H3dAnimation** mFissureAnimation; // 9C
    f32 mFissureFrame; // A0
    f32 mPrevFissureFrame; // A4
    f32 mFissureSpeed; // A8
    f32 mFissureFrameNum; // AC
    s32 mFissureLoops; // B0
    bool mIsFissureLooped; // B4
    u8 unkB5[0x3];
    bool mIsFissureChangeRequested; // B8
    bool mIsChangeStarted; // B9
    u8 unkBA; // BA
    bool mShowsFissure; // BB
    s32 mAreaChangeId; // BC
    sead::Vector3f mStairsPoint; // C0
    sead::Vector3f mStairsCenter; // CC
    s32 mStairsAngle; // D8
    s32 mStairsStartAngle; // DC
    bool mIsStairsChangeRequested; // E0
    bool mNeedsEvent; // E1
    bool mHasStairs; // E2
    u8 unkE3[0x1];
    bool mIsWalkingIn; // E4
    u8 unkE5[0x3];
    s32 mFrames; // E8
    bool mHasHeightOffset; // EC
    u8 unkED[0x1];
    u16 mHeightOffset; // EE
    CameraRequest mCameraRequest; // F0
};

void evaluateBone(H3dBoneTransform* out, H3dAnimation* animation, s32 element, f32 frame); // 0013346C
void func_00296090(SoundMgr* a0); // 00296090
void transformTriangles(DynamicMesh* mesh, sead::Matrix34f* matrix); // 00432E58
void func_004EAA8C(SoundMgr* a0, s32 a1); // 004EAA8C
bool isEnemyAttackLobby(); // 005400C4
void evaluateBoneElement(H3dAnimation* animation, H3dBoneTransform* out, s32 element, f32 frame); // 00568068

extern s32 cActorId_AreaChangeScene;
extern s32 sStairsTurnSpeed;
extern bool sIsSlitChangeFlipped;
extern sead::Vector3f sStageChangeWallOffset;
