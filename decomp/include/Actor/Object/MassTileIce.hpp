#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassTileIceContactDelegate.hpp"
#include "Actor/Object/MassTileIceState.hpp"
#include "Actor/Object/MassTileIceUnit.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class KclResource;
class MassTileIce;
class MassTileIceUnit;
struct S_0016F7D4_;
struct S_0016F7D4__2C;
struct S_0016F814_;
struct S_0016FD34_0;
struct S_004ED9F4;

// 0x30 bytes, as far as is known
struct S_0016F7D4_
{
    u8 unk0[0x2c];
    S_0016F7D4__2C* unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_0016F814_
{
    s32 unk0; // 0
};

// One of the ice tiles that a MassTileIce looks after.
// 0x3c bytes, as far as is known
class MassTileIceUnit
{
public:
    MassTileIceUnit(); // 0016F8C4
    void onTouch(s32* actorId, bool isTouching); // 0016F814
    bool onContact(ContactInfo* contact); // 0016F7D4

    MassTileIceTouchDelegate mTouchDelegate; // 0
    MassTileIceContactDelegate mContactDelegate; // 10
    ActorModel* mModel; // 20
    CollisionBody* mBody; // 24
    Animator* mAnimator; // 28
    CollisionShape* mShape; // 2C
    f32 mHeight; // 30
    MassTileIceState mState; // 34
    u8 mTimer; // 35
    u8 mIndex; // 36
    bool mIsSteppedOn; // 37
    bool mIsMelted; // 38
    bool mIsBroken; // 39
    bool mIsFrozen; // 3A
    bool mHidesBelowPlayer; // 3B
};

// 0x2c bytes, as far as is known
struct S_0016FD34_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x2 bytes, as far as is known
struct S_0016F7D4__2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// 0x5c bytes, as far as is known
struct S_004ED9F4
{
    u8 unk0[0x4];
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    u8 unk10[0x48];
    f32 unk58; // 58
};

// Ice tiles that crack and break when somebody stands on them for a while, melt from fire and grow again.
// 0x628 bytes
class MassTileIce : public MassBase
{
public:
    SEAD_RTTI_OVERRIDE(MassTileIce, MassBase);
    MassTileIce(ActorParam* param); // 0016FD34
    ~MassTileIce(); // 00170300
    virtual void calc(); // 0016FAB0 v1C
    void updateGone(MassTileIceUnit* unit); // 0016F43C
    void updateWhole(MassTileIceUnit* unit); // 0016F56C
    void updateCracked(MassTileIceUnit* unit); // 0016F6A4
    void destroyUnit(MassTileIceUnit* unit, bool isBroken); // 0016F954

    sead::Buffer<MassTileIceUnit> mUnits; // 61C
    f32 mPlayerGroundHeight; // 624
};

KclResource* loadKclResource(const sead::SafeString& path); // 004A8EB4
