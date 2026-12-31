#include "Actor/AreaChangeBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/AreaChangeDelegate.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Field/Course.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void AreaChangeBase::onPlayerTouch()
{

}

bool AreaChangeBase::isBlocked()
{
    AreaChangeDelegate* changeDelegate = mChangeDelegate;
    if (changeDelegate) {
        changeDelegate = (AreaChangeDelegate*)changeDelegate->invoke(this);
        CollisionBody* wallBody = mWallBody;
        if (wallBody) wallBody->mIsEnabled = (s32)changeDelegate;
    }
    return (s32)changeDelegate;
}

bool AreaChangeBase::isInRange()
{
    bool v = Actor::isInRange();
    mBody->mIsEnabled = v;
    return v;
}

void AreaChangeBase::calc()
{
    if (mBody->mIsEnabled && mIsEnabled) {
        mShape->mAttribute = 7;
        if (!checkHitInRoom(mShape, NULL, 0x4100, NULL, NULL)) {
            CollisionBody* wallBody = mWallBody;
            if (wallBody && wallBody->mIsEnabled) wallBody->mIsEnabled = false;
        } else {
            onPlayerTouch();
        }
        mShape->mAttribute = mAttribute;
    }
}

AreaChangeBase::AreaChangeBase(ActorParam* param)
    : Actor(param)
{
    s32 b2024;
    s32 b28;
    s32 b24[1];
    mBody = NULL;
    mWallBody = NULL;
    mShape = createShape(0);
    field<u16>(b24, 0x0) = 0x306;
    mAttribute = 0x306;
    mChangeDelegate = NULL;
    mIsEnabled = true;
    CollisionBody* p = new CollisionBody();
    mBody = p;
    field<s32>(p, 0x18) = (s32)mShape;
    b28 = mId;
    mBody->setOwner(&b28);
    mBody->update();
    mBody->mRoom = -0x64;
    mBody->mShape->mAttribute = mAttribute;
    sCollisionMgr->addStaticBody(mBody, 5);
    if (sStageMgr->mLocation.mCourse == cCourse_DungeonHagure) {
        CollisionShape* collisionShape = createShape(1);
        if (collisionShape) {
            CollisionBody* p2 = new CollisionBody();
            mWallBody = p2;
            field<s32>(p2, 0x18) = (s32)collisionShape;
            b2024 = mId;
            mWallBody->setOwner(&b2024);
            mWallBody->update();
            mWallBody->mRoom = -0x64;
            mWallBody->mShape->mAttribute = 0x224;
            sCollisionMgr->addStaticBody(mWallBody, 2);
            mWallBody->mIsEnabled = false;
        }
    }
}
