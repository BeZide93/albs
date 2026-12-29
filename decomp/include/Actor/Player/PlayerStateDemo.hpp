#pragma once

#include "Actor/Player/DemoAnimEnd.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerModelJointCallback.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/Player/RailWalkStep.hpp"
#include "Actor/Player/WarpFloorFade.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Event;
class PlayerModel;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateDemo;
class Rail;
class RailPoint;
struct S_002D7168;
struct S_005469FC_28;
struct S_C_006DD720_A0;
namespace sead { class Color4u8; }

// 0x28 bytes, as far as is known
struct S_002D7168
{
    u16 unk0; // 0
    s16 unk2; // 2
    u8 unk4[0x4];
    s16 unk8; // 8
    u8 unkA; // A
    u8 unkB; // B
    u8 unkC; // C
    s8 unkD; // D
    u8 unkE[0x2];
    PlayerModel* unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_C_006DD720_A0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_005469FC_28
{
    RailPoint* unk0; // 0
};

// What the player does without the stick: single animations, walks along rails, warps, rides on the witch's broom and the like (states 0x7E to 0x90).
// 0x130 bytes, as far as is known
class PlayerStateDemo : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateDemo, PlayerState);
    PlayerStateDemo(PlayerStateArg* arg); // 002DA3A4
    ~PlayerStateDemo(); // 002DA4B8
    virtual void enter(PlayerStateChange* change); // 002D7168 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 002D8484 v14
    virtual void onEventCalc(Event* event); // 002D815C v18
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 00546CC0 v24
    void calcPositionBelowHand(sead::Vector3f* outPosition, sead::Vector3f* handPosition); // 002D8408
    f32 calcRailLength(Rail* rail); // 005469FC

    u8 unk64[0xc];
    Rail* mRail; // 70
    bool mIsRailReversed; // 74
    bool mIsStageChangeWanted; // 75
    bool mMovesToTarget; // 76
    bool mHasLanded; // 77
    RailWalkStep mRailStep; // 78
    u8 unk79[0x3];
    s32 mRailFrame; // 7C
    sead::Vector3f mRailStart; // 80
    f32 mRailLength; // 8C
    s32 mActorId; // 90
    sead::Vector3f mTargetPosition; // 94
    s32 mTimer; // A0
    f32 mAnimSpeed; // A4
    sead::Vector3f mWarpOffset; // A8
    s32 mStartAngle; // B4
    WarpFloorFade mFade; // B8
    bool mWarpsInStage; // F8
    bool mIsSageWarp; // F9
    bool mIsLongFade; // FA
    bool mIsWarpFloorWaitWanted; // FB
    bool mIsWarpHoleWaitWanted; // FC
    DemoAnimEnd mAnimEnd; // FD
    PlayerAnimId mNextAnim; // FE
    sead::Vector3f mBroomPosition; // 100
    SpringVector3f mPositionSpring; // 10C
    PlayerAnimId mResultAnim; // 124
    u8 unk126[0x2];
    s32 mArrivalTimer; // 128
    bool mHasArrived; // 12C
    u8 unk12D[0x3];
};

void clampAngle(s32* angle, s32 min, s32 max); // 0051D37C
void initAngle(s32* angle); // 0051D3E0
void lerpColor(sead::Color4u8* out, sead::Color4u8* start, sead::Color4u8* end, f32 rate); // 0051D3EC
