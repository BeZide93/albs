#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/Spring.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ContactInfo;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateSwordDelegate;
class PlayerSword;

// Everything the player does with the sword: cutting, holding it forward, charging, spinning and the great swing after a purple potion.
// 0x1cc bytes, as far as is known
class PlayerStateSword : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateSword, PlayerState);
    PlayerStateSword(PlayerStateArg* arg); // 0032079C
    ~PlayerStateSword(); // 003209BC
    virtual void enter(PlayerStateChange* change); // 0031E54C v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 0031F000 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 0054D130 v24
    void setColliderOn(bool isOn); // 0031E87C
    void updateChargeEffect(); // 0031E8D8
    void updateCutEffect(); // 0031E9A8
    bool onContact(ContactInfo* contact); // 0031EBA0
    bool isWallAhead(f32 distance); // 005467E4
    bool startRecoil(sead::Vector3f* position, bool spins, f32 speed); // 0031EDC4
    bool startCompete(); // 0031EFC4
    bool onPickupItemTouch(); // 0031EFF0

    u8 unk64[0xc];
    PlayerSword* mSword; // 70
    s8 mCut; // 74
    u8 unk75[0x3];
    CollisionShapeCylinder mShape; // 78
    u8 unkE4[0x1c];
    PlayerStateSwordDelegate* unk100; // 100
    u8 unk104[0x1];
    u8 unk105; // 105
    u8 unk106; // 106
    u8 unk107[0xd];
    u16 unk114; // 114
    u8 unk116[0x6];
    s32 unk11C; // 11C
    u8 unk120[0x28];
    f32 mAnimRate; // 148
    f32 mPrevAnimRate; // 14C
    s32 mHitJoint; // 150
    bool mIsColliderOn; // 154
    bool mHasRecoiled; // 155
    bool mCancelsBrace; // 156
    bool mTouchesPickupItem; // 157
    bool mSpinsInRecoil; // 158
    u8 unk159[0x3];
    s32 mHitFrames; // 15C
    s32 mRecoilTimer; // 160
    sead::Vector3f mSwordScale; // 164
    sead::Vector3f mCurrentScale; // 170
    s32 mChargeTimer; // 17C
    sead::Vector3f mRecoilVelocity; // 180
    xlink::HandleELink mCutEffect; // 18C
    xlink::HandleELink mRollCutEffect; // 194
    xlink::HandleELink mChargeEffect; // 19C
    xlink::HandleELink mTerritoryEffect; // 1A4
    ContactDelegate mContactDelegate; // 1AC
    s32 mHitStopTimer; // 1BC
    Spring mRollSize; // 1C0
    f32 mStartY; // 1C8
};
