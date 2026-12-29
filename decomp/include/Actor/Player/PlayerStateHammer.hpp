#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerHammer;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateHammer;
struct S_005534AC;

// 0xc bytes, as far as is known
struct S_005534AC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Swings the hammer; when it reaches the ground a shock wave starts there.
// 0x178 bytes, as far as is known
class PlayerStateHammer : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateHammer, PlayerState);
    PlayerStateHammer(PlayerStateArg* arg); // 00347950
    ~PlayerStateHammer(); // 00347B40
    virtual void enter(PlayerStateChange* change); // 00346B24 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 00346E10 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 005534AC v24
    bool startRecoil(sead::Vector3f* position, f32 speed); // 00346C4C
    bool isWallAhead(f32 distance); // 00546494

    u8 unk64[0xc];
    PlayerHammer* mHammer; // 70
    CollisionShapeSphere mShape; // 74
    u8 unkD0[0x30];
    u16 unk100; // 100
    u8 unk102[0x32];
    f32 mAnimRate; // 134
    f32 mPrevAnimRate; // 138
    bool mIsColliderOn; // 13C
    bool mIsButtonReleased; // 13D
    bool mIsSwinging; // 13E
    bool mHasRecoiled; // 13F
    bool mIsBodyCheckOn; // 140
    u8 unk141[0x3];
    s32 mRecoilTimer; // 144
    s32 mHitFrames; // 148
    sead::Vector3f mStartPosition; // 14C
    sead::Vector3f mHammerScale; // 158
    sead::Vector3f mCurrentScale; // 164
    s32 mHitJoint; // 170
    f32 mStartY; // 174
};

extern s32 data_006A3390;
extern s32 data_006A3394;
extern u8 data_006F4D7C[];
