#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerStateArg;
class PlayerStateChange;
class PlayerStateTornade;
class PlayerTornadeRod;
struct S_00366694;
struct S_005573B8;
struct S_C_006E4A14_150;

// 0xa bytes, as far as is known
struct S_00366694
{
    u8 unk0[0x2];
    s16 unk2; // 2
    u8 unk4[0x4];
    u8 unk8; // 8
    u8 unk9[0x1];
};

// 0x4 bytes, as far as is known
struct S_C_006E4A14_150
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_005573B8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// The player rises with the tornado rod, floats, is blown along by fans and lands.
// 0x15c bytes, as far as is known
class PlayerStateTornade : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateTornade, PlayerState);
    PlayerStateTornade(PlayerStateArg* arg); // 00366FC8
    ~PlayerStateTornade(); // 00367148
    virtual void enter(PlayerStateChange* change); // 00366694 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 003668D0 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 005573B8 v24

    u8 unk64[0xc];
    CollisionShapeSphere unk70; // 70
    Collider mCollider; // CC
    sead::Vector3f mTornadePosition; // 130
    bool mIsCameraFixed; // 13C
    bool mIsFallKept; // 13D
    bool mHasLanded; // 13E
    bool mIsFallingFast; // 13F
    sead::Vector3f mCameraPosition; // 140
    f32 mStartHeight; // 14C
    s32 mNoWindTimer; // 150
    f32 mPrevHeight; // 154
    PlayerTornadeRod* mRod; // 158
};
