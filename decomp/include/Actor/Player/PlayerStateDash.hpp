#pragma once

#include "Actor/Player/PlayerStateDashDelegate.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ContactInfo;
class Event;
class PlayerPart;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateDash;
struct S_00546730;
struct S_0054C970_10;
struct S_0054C970_14;
struct S_005531F8_;
struct S_C_006DD6F0_16C;

// 0x120 bytes, as far as is known
struct S_0054C970_14
{
    s32 unk0; // 0
    u8 unk4[0x108];
    s32 unk10C; // 10C
    u8 unk110[0x8];
    f32 unk118; // 118
    f32 unk11C; // 11C
};

// 0x4 bytes, as far as is known
struct S_C_006DD6F0_16C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00546730
{
    sead::SafeString* unk0; // 0
    sead::SafeString* unk4; // 4
    f32 unk8; // 8
};

// 0x694 bytes, as far as is known
struct S_0054C970_10
{
    u8 unk0[0x694];
};

// 0x4 bytes, as far as is known
struct S_005531F8_
{
    s32 unk0; // 0
};

// The run with the Pegasus Boots: start, run, brake, and the rebound from what stops it.
// 0x180 bytes, as far as is known
class PlayerStateDash : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateDash, PlayerState);
    PlayerStateDash(PlayerStateArg* arg); // 002D6F2C
    ~PlayerStateDash(); // 002D710C
    virtual void enter(PlayerStateChange* change); // 002D5D40 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 002D6348 v14
    virtual void onEventCalc(Event* event); // 002D6014 v18
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 00546730 v24
    bool checkBounceContact(); // 002D6048
    bool onHit(ContactInfo* contact); // 002D62BC

    u8 unk64[0xc];
    PlayerPart* mSword; // 70
    s32 mHitJoint; // 74
    f32 mGroundHeight; // 78
    f32 mBounceVelocity; // 7C
    f32 mBounceHeight; // 80
    CollisionShapeCylinder mHitShape; // 84
    Collider mHitCollider; // F0
    xlink::HandleELink mEffect; // 154
    PlayerStateDashDelegate mHitDelegate; // 15C
    s32 mStuckFrames; // 16C
    sead::Vector3f mPrevPosition; // 170
    bool mIsBrakeSoundOn; // 17C
    u8 unk17D[0x3];
};
