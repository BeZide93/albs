#pragma once

#include "Actor/Object/HammerStopContactDelegate.hpp"
#include "Actor/Object/HammerStopState.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Collision/HitKind.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HammerStop;
class HitAttr;
class HitInfo;
class MassBlock;
class MassHammerStop;
struct S_0027C13C_480;
struct S_0027C13C_60C;

// What the strongest attack of this frame has done to a body.
// 0x48 bytes, as far as is known
class HitInfo
{
public:
    HitInfo(); // 0034CAA0
    void clear(); // 0034CA24
    bool add(HitAttr* attr, ContactInfo* contact); // 0034C8F0
    HitInfo* reset(); // 0034CA20

    s32 mKindMask; // 0
    s32 mAttackerId; // 4
    sead::Vector3f mDirection; // 8
    sead::Vector3f mPosition; // 14
    u8 mLayer; // 20
    HitKind mKind; // 21
    u8 unk22; // 22
    u8 mElement; // 23
    sead::Vector3f mAttackDirection; // 24
    u16 mDamage; // 30
    u16 unk32; // 32
    f32 unk34; // 34
    s32 mSwordBits; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
};

// One of the posts of a MassHammerStop, which a hammer knocks into the ground.
// 0x28 bytes, as far as is known
class HammerStop
{
public:
    HammerStop(); // 0027BF34
    bool onContact(ContactInfo* contact); // 0027BF18

    HammerStopState mState; // 0
    u8 unk1[0x3];
    ActorModel* mModel; // 4
    CollisionShape* mShape; // 8
    HitInfo* mHitInfo; // C
    CollisionBody* mCollisionBody; // 10
    HammerStopContactDelegate mContactDelegate; // 14
    f32 mDepth; // 24
};

// 0x4 bytes, as far as is known
struct S_0027C13C_60C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0027C13C_480
{
    MassBlock* unk0; // 0
};

// 0x62c bytes
class MassHammerStop : public MassBase
{
public:
    MassHammerStop();
    SEAD_RTTI_OVERRIDE(MassHammerStop, MassBase);
    ~MassHammerStop(); // 0027C8F8
    virtual void calc(); // 0027C590 v1C
    bool isPlayerFacing(sead::Vector3f* position); // 0027BF7C
    void restoreStops(); // 0027C13C
    void createStops(); // 0027C2BC

    f32 mShapeOffsetY; // 61C
    f32 mTiltBackRate; // 620
    s32 mStopNum; // 624
    HammerStop* mStops; // 628
};
