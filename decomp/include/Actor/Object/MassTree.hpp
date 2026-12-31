#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MassTree;
class MassTreeUnit;
struct S_004C66D8;
struct S_004E0490;
struct S_004E0490_;
struct S_00548068_;
struct S_00548068_430;
struct S_MassTree_620_8;
struct S_MassTree_620_C;

// 0xc bytes, as far as is known
struct S_004C66D8
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_004E0490
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x38 bytes, as far as is known
class MassTreeUnit
{
public:
    MassTreeUnit(); // 004D74E0
    bool onHit(ContactInfo* contact); // 004D74C4

    u8 mState; // 0
    u8 unk1[0x3];
    ActorModel* mModel; // 4
    CollisionShape* mShape; // 8
    HitInfo* mHitInfo; // C
    CollisionBody* mTrunkBody; // 10
    CollisionBody* mCrownBody; // 14
    CollisionBody* mCrownBody2; // 18
    ContactDelegate mHitDelegate; // 1C
    u8 unk2C[0x4];
    s32 mDropAreaId; // 30
    s16 mCheckTimer; // 34
    u8 unk36[0x2];
};

// 0x22 bytes, as far as is known
struct S_MassTree_620_C
{
    u8 unk0[0x21];
    u8 unk21; // 21
};

// 0x4 bytes, as far as is known
struct S_004E0490_
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00548068_
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0x30 bytes, as far as is known
struct S_MassTree_620_8
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x64 bytes, as far as is known
struct S_00548068_430
{
    u8 unk0[0x58];
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
};

// All trees of one kind. In the fights against Shadow Links there are apple trees that drop their apples when they are struck.
// 0x63c bytes
class MassTree : public MassBase
{
public:
    SEAD_RTTI_OVERRIDE(MassTree, MassBase);
    MassTree(ActorParam* param); // 004D7BB8
    ~MassTree(); // 004D7DE4
    virtual void calc(); // 004D7538 v1C
    void spawnApples(); // 004D6AA8
    void createTrees(); // 004D6E6C
    ActorModel* getModel(); // 004D74A8
    void requestDrop(); // 004D6A94

    s32 mTreeNum; // 61C
    MassTreeUnit* mTrees; // 620
    f32 mShapeOffsetY; // 624
    sead::Random mRandom; // 628
    bool mAreApplesDropped; // 638
    bool mIsAppleTree; // 639
    bool mIsCrossBattle; // 63A
    bool mIsDropRequested; // 63B
};

void spawnTreeApple(sead::Vector3f* position, s32* parentId, s16 treeIndex, s16 joint, bool isGreen); // 004E0490
void dropApplesByHit(); // 004E0CA4
void dropApplesByDash(); // 004E0CC8

extern s32 cActorId_MassTreeApple;
