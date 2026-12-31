#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/WallBreakBaseDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;

// Base of the cracked walls that a bomb opens.
// 0x458 bytes
class WallBreakBase : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(WallBreakBase, Actor);
    WallBreakBase(ActorParam* param, u8 sizeType, bool isSwordShapeInFront, const sead::Vector3f& offset, bool hasCollisionModel, bool isTilted); // 00309850
    ~WallBreakBase(); // 0030A088
    virtual void calc(); // 003097BC v1C
    bool isBlocked(sead::Vector3f* position); // 00308B54
    void initShapes(sead::Vector3f* position, bool isTilted); // 00308C2C
    bool onBombHit(ContactInfo* info); // 0030906C
    bool onSwordHit(ContactInfo* info); // 00309128
    void showBroken(bool isBroken); // 00309548
    void initSwordShape(sead::Vector3f* position, bool isInFront); // 003095F0
    void breakWall(); // 003096D8
    void initState(); // 003094A0

    ActorModel* mModel; // 40C
    CollisionBody* mWallBody; // 410
    CollisionBody* mBrokenBody; // 414
    CollisionShape* mBombShape; // 418
    CollisionShape* mSwordShape; // 41C
    CollisionShape* mBrokenShape; // 420
    sead::Vector3f mCenter; // 424
    s32 mReactCooldown; // 430
    u8 mSizeType; // 434
    bool mIsBroken; // 435
    bool mHasBrokenMesh; // 436
    bool mNeedsBigBomb; // 437
    WallBreakBaseDelegate mSwordDelegate; // 438
    WallBreakBaseDelegate mBombDelegate; // 448
};

inline WallBreakBase::~WallBreakBase()
{

}
