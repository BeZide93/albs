#pragma once

#include "Actor/Item/GetItem.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Event;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateMove;
class PlayerWallInfo;
struct S_0028F218;
struct S_00347FE8;
struct S_00361A20_39C;
struct S_00361A20_39C_0;
struct S_00361A20_3A0;
struct S_005465D0;
struct S_005466E8;
struct S_0054C9F0_14;

// 0x10 bytes, as far as is known
struct S_00347FE8
{
    u8 unk0[0x2];
    s16 unk2; // 2
    u8 unk4[0x4];
    u8 unk8; // 8
    u8 unk9; // 9
    u8 unkA[0x2];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_00361A20_39C_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_0028F218* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0054C9F0_14
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00361A20_39C
{
    S_00361A20_39C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00361A20_3A0
{
    S_00361A20_39C_0* unk0; // 0
};

// After three frames without a wall the painting has to come out.
// 0x48 bytes, as far as is known
class PlayerWallInfo
{
public:
    PlayerWallInfo() : mActorId(0) { reset(); }
    void reset(); // 001E45E0
    bool getMove(sead::Vector3f* outMove, sead::Vector3f* position); // 001E44C4

    bool mIsFlipped; // 0
    bool mIsLeavingForbidden; // 1
    bool mHasWall; // 2
    u8 mFramesWithoutWall; // 3
    f32 mScale; // 4
    sead::Vector3f mNormal; // 8
    s32 mActorId; // 14
    u8 unk18[0x30];
};

// 0x4 bytes, as far as is known
struct S_005466E8
{
    f32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_005465D0
{
    s32 unk0; // 0
};

// Link standing, walking and jumping; from here the A button and the items lead to the other states.
// 0x8c bytes, as far as is known
class PlayerStateMove : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateMove, PlayerState);
    PlayerStateMove(PlayerStateArg* arg); // 0034AF60
    ~PlayerStateMove(); // 0034AFB4
    virtual void enter(PlayerStateChange* change); // 00347FE8 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 00349214 v14
    virtual void onEventCalc(Event* event); // 0034914C v18
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 0055365C v24
    f32 updateWalk(f32 rate); // 002D5ADC
    bool updateAction(); // 00348558
    void startLedgeJump(); // 00349190
    PlayerStateId checkCut(s32* outAngle, s32 angle); // 005466E8
    bool hasFloorAhead(s32* angle, f32 distance, f32 depth); // 005468EC
    bool canDoAction(PlayerActionKind kind); // 00553720

    u8 unk64[0xc];
    bool mHasLanded; // 70
    bool mIsFallingFast; // 71
    u8 unk72[0x2];
    bool mIsGetDemoWanted; // 74
    u8 unk75[0x3];
    GetItem mGetItem; // 78
    s32 mGiverId; // 7C
    s32 mJumpAngle; // 80
    s32 unk84; // 84
    f32 mStartHeight; // 88
};

extern s32 sStickAngleOffset;
