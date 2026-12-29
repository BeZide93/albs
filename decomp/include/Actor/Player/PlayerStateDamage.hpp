#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Spring.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Event;
class PlayerKnockDown;
class PlayerModel;
class PlayerMover;
class PlayerObject;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateDamage;
struct S_0028BFC0;
struct S_002D13A4_4;
struct S_002D13A4_8;
struct S_002D1678_24;
struct S_002D1678_44;
struct S_002D1678_4C;
struct S_00363A0C;
struct S_C_006E4984_90;
struct S_C_006E4984_F0;
class SoundMgr;

// 0xc bytes, as far as is known
struct S_0028BFC0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Throws Link to the floor, forward or backward, and brings them to rest there.
// 0x20 bytes, as far as is known
class PlayerKnockDown
{
public:
    void start(bool isFromBehind, f32 speed); // 002D13A4
    bool update(); // 002D1418
    void initialize(PlayerObject* player, PlayerMover* mover); // 002D1678
    void finish(); // 002D16C0

    PlayerObject* mPlayer; // 0
    PlayerMover* mMover; // 4
    PlayerModel* mModel; // 8
    sead::Vector3f* mPosition; // C
    sead::Vector3f* mVelocity; // 10
    s32* mAngle; // 14
    bool mHasLanded; // 18
    bool mIsFromBehind; // 19
    u8 unk1A[0x2];
    f32 mTurnRate; // 1C
};

// 0xb0 bytes, as far as is known
struct S_002D13A4_8
{
    u8 unk0[0xac];
    s32 unkAC; // AC
};

// 0x3dc bytes, as far as is known
struct S_002D1678_24
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
};

// 0x8 bytes, as far as is known
struct S_002D1678_4C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x1c bytes, as far as is known
struct S_00363A0C
{
    u16 unk0; // 0
    s16 unk2; // 2
    u8 unk4; // 4
    u8 unk5[0x3];
    s32 unk8; // 8
    f32 unkC; // C
    u8 unk10; // 10
    u8 unk11; // 11
    u8 unk12; // 12
    u8 unk13[0x1];
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_C_006E4984_F0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006E4984_90
{
    u8 unk0[0x4];
};

// 0x340 bytes, as far as is known
struct S_002D13A4_4
{
    u8 unk0[0x168];
    u8 unk168; // 168
    u8 unk169[0x1bb];
    u8 unk324; // 324
    u8 unk325[0x3];
    s32 unk328; // 328
    u8 unk32C[0x10];
    u8 unk33C; // 33C
    u8 unk33D[0x3];
};

// 0x8 bytes, as far as is known
struct S_002D1678_44
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

// Everything that is done to Link: knocked back, burnt, frozen, swallowed, falling into holes, lava and water.
// 0x100 bytes, as far as is known
class PlayerStateDamage : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateDamage, PlayerState);
    PlayerStateDamage(PlayerStateArg* arg); // 00365C84
    ~PlayerStateDamage(); // 00365D2C
    virtual void enter(PlayerStateChange* change); // 00363A0C v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 00364A34 v14
    virtual void onEventCalc(Event* event); // 00364888 v18
    virtual void onModelUpdate(); // 003647C4 v1C
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 00556FA4 v24
    void requestStageChange(); // 00364864
    void setGrabMatrix(sead::Matrix34f* matrix); // 00364954
    void setLikeLikeMatrix(sead::Matrix34f* matrix, bool struggles); // 00364980

    u8 unk64[0xc];
    PlayerKnockDown mKnockDown; // 70
    s32 mBounceFrames; // 90
    bool mIsBlinkOff; // 94
    bool mWasShieldDamage; // 95
    bool mCanFlutter; // 96
    u8 unk97; // 97
    bool mIsHarmless; // 98
    bool mIsLavaJumpLow; // 99
    bool mIsReturnWanted; // 9A
    bool mIsFromTornade; // 9B
    u8 unk9C[0x4];
    s32 mPullingActorId; // A0
    sead::Matrix34f mGrabMatrix; // A4
    bool mIsStageChangeWanted; // D4
    bool mIsStageChanging; // D5
    bool mHasGrabMatrix; // D6
    bool mHasLikeLikeMatrix; // D7
    sead::Vector3f mBounceVelocity; // D8
    s32 mStruggleFrames; // E4
    f32 mStartHeight; // E8
    s32 mLikeLikeDamage; // EC
    s32 mLavaFrames; // F0
    f32 mCameraOffset; // F4
    Spring mCameraSpring; // F8
};

void func_004EB77C(SoundMgr* a0); // 004EB77C
void func_004EB8A8(SoundMgr* a0); // 004EB8A8
