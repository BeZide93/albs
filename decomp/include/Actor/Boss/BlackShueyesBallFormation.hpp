#pragma once

#include "Actor/Boss/BlackShueyesFormationState.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class BlackShueyesBallFormation;
class EnemyBlackShueyes;
struct S_0036DF60_64;
struct S_0036DF60__A88;
struct S_0036E93C_;
struct S_0036E9B8_;
struct S_0036E9E0_;
struct S_0036EA04_;
struct S_0036EAB4_;

// How three balls are arranged around the boss: in a ring, in a row in front of it, or as a triangle around the player.
// 0x70 bytes, as far as is known
class BlackShueyesBallFormation
{
public:
    BlackShueyesBallFormation(EnemyBlackShueyes* boss, bool isMain); // 0036F48C
    void changeState(BlackShueyesFormationState state, EnemyBlackShueyes* boss); // 0036E490
    void calcBallPosition(sead::Vector3f* outPosition, s32 ball); // 0036DEC8
    void startLineUp(EnemyBlackShueyes* boss); // 0036F2A0
    void enterRing(EnemyBlackShueyes* boss); // 0036E9B8
    void executeRing(EnemyBlackShueyes* boss); // 0036DF60
    void enterStop(EnemyBlackShueyes* boss); // 0036E91C
    void executeStop(EnemyBlackShueyes* boss); // 0036F488
    void enterAppear(EnemyBlackShueyes* boss); // 0036EA04
    void executeAppear(EnemyBlackShueyes* boss); // 0036E2F4
    void enterReappear(EnemyBlackShueyes* boss); // 0036EAB4
    void executeReappear(EnemyBlackShueyes* boss); // 0036E560
    void enterReturnToBoss(EnemyBlackShueyes* boss); // 0036F3F4
    void executeReturnToBoss(EnemyBlackShueyes* boss); // 0036E93C
    void enterTriangleAttackStart(EnemyBlackShueyes* boss); // 0036F070
    void executeTriangleAttackStart(EnemyBlackShueyes* boss); // 0036E824
    void enterTriangleAttack(EnemyBlackShueyes* boss); // 0036E9E0
    void executeTriangleAttack(EnemyBlackShueyes* boss); // 0036E0EC
    void enterTriangleAttackReturn(EnemyBlackShueyes* boss); // 0036F038
    void executeTriangleAttackReturn(EnemyBlackShueyes* boss); // 0036E740
    void enterTriangleAttackEnd(EnemyBlackShueyes* boss); // 0036F408
    void executeTriangleAttackEnd(EnemyBlackShueyes* boss); // 0036EA58
    void enterLineUp(EnemyBlackShueyes* boss); // 00328E1C
    void executeLineUp(EnemyBlackShueyes* boss); // 0036ED40
    void enterLine(EnemyBlackShueyes* boss); // 0036F3DC
    void executeLine(EnemyBlackShueyes* boss); // 0036E920
    void enterBackToRing(EnemyBlackShueyes* boss); // 0036F42C
    void executeBackToRing(EnemyBlackShueyes* boss); // 0036EB28
    void exitTriangleAttack(BlackShueyesFormationState nextState, EnemyBlackShueyes* boss); // 0032BFEC
    f32 getRingRadius(EnemyBlackShueyes* boss); // 0036EAF8

    BlackShueyesFormationState mState; // 0
    u8 unk1[0x3];
    sead::Vector3f mCenter; // 4
    sead::Vector3f mTarget; // 10
    sead::Vector3f mLinePositions[3]; // 1C
    s32 mStartTurnSpeed; // 40
    s32 mAngle; // 44
    s32 mAngleStep; // 48
    s32 mTargetAngle; // 4C
    s32 mSavedAngle; // 50
    s32 mTurnSpeed; // 54
    s32 mTargetTurnSpeed; // 58
    f32 mRadius; // 5C
    f32 mTargetRadius; // 60
    s32 mTimer; // 64
    bool mTurnsToTarget; // 68
    bool mTurnsForTriangle; // 69
    bool mIsMain; // 6A
    bool mIsActive; // 6B
    bool mIsDone; // 6C
    bool mIsCanceled; // 6D
    bool mAlignsWithMain; // 6E
    u8 unk6F[0x1];
};

// 0x4 bytes, as far as is known
struct S_0036DF60_64
{
    u8 unk0[0x4];
};

// 0x3dc bytes, as far as is known
struct S_0036E93C_
{
    u8 unk0[0x3d0];
    f32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    f32 unk3D8; // 3D8
};

// 0x3dc bytes, as far as is known
struct S_0036E9B8_
{
    u8 unk0[0x3d0];
    s32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    s32 unk3D8; // 3D8
};

// 0xa4c bytes, as far as is known
struct S_0036E9E0_
{
    u8 unk0[0x970];
    s32 unk970; // 970
    u8 unk974[0xd4];
    s32 unkA48; // A48
};

// 0x3dc bytes, as far as is known
struct S_0036EA04_
{
    u8 unk0[0x3d0];
    f32 unk3D0; // 3D0
    f32 unk3D4; // 3D4
    f32 unk3D8; // 3D8
};

// 0x3dc bytes, as far as is known
struct S_0036EAB4_
{
    u8 unk0[0x3d0];
    f32 unk3D0; // 3D0
    f32 unk3D4; // 3D4
    f32 unk3D8; // 3D8
};

// 0x78 bytes, as far as is known
struct S_0036DF60__A88
{
    u8 unk0[0x74];
    f32 unk74; // 74
};
