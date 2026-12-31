#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassIceBlockContactDelegate.hpp"
#include "Actor/Object/MassIceBlockState.hpp"
#include "Actor/Object/MassIceBlockTouchDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MassBlock;
class MassIceBlock;
class MassIceBlockUnit;
struct S_001BC450_480;
struct S_001BC450_60C;
struct S_001BC72C_;
struct S_001BC72C_8C;

// 0x4 bytes, as far as is known
struct S_001BC450_60C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001BC72C_
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001BC72C_8C
{
    u8 unk0[0x8];
    f32 unk8; // 8
};

// One of the blocks that a MassIceBlock looks after.
// 0xd8 bytes, as far as is known
class MassIceBlockUnit
{
public:
    MassIceBlockUnit(); // 001BC86C
    void onTouch(s32* actorId, bool isTouching); // 001BC72C

    MassIceBlockState mState; // 0
    u8 unk1[0x3];
    s32 mAngle; // 4
    ActorModel* mModel; // 8
    CollisionShape* mShape; // C
    Collider mCollider; // 10
    CollisionBody mBody; // 74
    MassIceBlockTouchDelegate mTouchDelegate; // BC
    s32 unkCC; // CC
    u8 unkD0[0x4];
    bool mIsRegistered; // D4
    u8 unkD5[0x3];
};

// 0x4 bytes, as far as is known
struct S_001BC450_480
{
    MassBlock* unk0; // 0
};

// Ice blocks that lie on the ground. Only one that is lifted, broken or melted becomes an ObjIceBlock.
// 0x63c bytes
class MassIceBlock : public MassBase
{
public:
    MassIceBlock();
    SEAD_RTTI_OVERRIDE(MassIceBlock, MassBase);
    ~MassIceBlock(); // 001BCC28
    virtual void calc(); // 001BC8C8 v1C
    virtual s32 getAction(ActionInfo* info); // 0052A514 v4C
    virtual s32 startAction(ActionInfo* info); // 001BC274 v50
    bool onHit(ContactInfo* contact); // 001BC434
    void createUnits(); // 001BC450

    f32 mShapeOffsetY; // 61C
    sead::Buffer<MassIceBlockUnit> mUnits; // 620
    HitInfo* mHitInfo; // 628
    MassIceBlockContactDelegate mHitDelegate; // 62C
};

extern s32 cActorId_ObjIceBlock;
