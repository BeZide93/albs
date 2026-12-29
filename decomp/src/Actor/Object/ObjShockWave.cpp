#include "Actor/Object/ObjShockWave.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjJewelRockBullet.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Collision/CollisionShape.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

void ObjShockWave::calc()
{
    u32 time = mTimer.mTime;
    if (time >= mTimer.mDuration) {
        mIsDead = true;
    } else {
        mTimer.mTime = (s32)time + 1;
        s32 variation = mVariation;
        if (variation != -1) {
            mEventPlayer.setVariation(variation);
            mVariation = -1;
        }
        mMatrix.m[0][0] = mScale.x;
        mMatrix.m[1][0] = 0.0f;
        mMatrix.m[2][0] = 0.0f;
        mMatrix.m[0][1] = 0.0f;
        mMatrix.m[1][1] = mScale.y;
        mMatrix.m[2][1] = 0.0f;
        mMatrix.m[0][2] = 0.0f;
        mMatrix.m[1][2] = 0.0f;
        mMatrix.m[2][2] = mScale.z;
        mMatrix.m[0][3] = mCenter.x;
        mMatrix.m[1][3] = mCenter.y;
        mMatrix.m[2][3] = mCenter.z;
    }
}

ObjShockWave::ObjShockWave(ActorParam* param)
    : Actor(param),
      mTimer(0xFFFF),
      unk418(1.0f),
      unk41C(0.84f),
      unk420(0.0f),
      unk424(0.5f),
      mCenter(mPosition),
      mHalfHeight(getShapeHalfSize(0, 1)),
      mVariation(0),
      mIsLarge(false)
{
    mGrowth.reset(0.0f);

    mIsLarge = param->mFloatArg != 0.0f;
    mShape = createShape(mIsLarge ? 1 : 0);
    mScale = mProfile->mShapeTable.getShape(mIsLarge ? 1 : 0)->mSize;
    mCenter.y += mHalfHeight;
    mShape->mPosition = mCenter;
    mShape->update();
    mMatrix.m[0][0] = 1.0f;
    mMatrix.m[0][1] = 0.0f;
    mMatrix.m[0][2] = 0.0f;
    mMatrix.m[1][0] = 0.0f;
    mMatrix.m[1][1] = 1.0f;
    mMatrix.m[1][2] = 0.0f;
    mMatrix.m[2][0] = 0.0f;
    mMatrix.m[2][1] = 0.0f;
    mMatrix.m[2][2] = 1.0f;
    mMatrix.m[0][3] = mCenter.x;
    mMatrix.m[1][3] = mCenter.y;
    mMatrix.m[2][3] = mCenter.z;
    s32 ownerId = mId;
    initCollider(&mCollider, mShape, mHitAttr, &ownerId, mRoom, NULL, 0xFFFF);

    u32 frames = 26;
    if (param->mParentId == 0) {
        mVariation = mIsLarge ? 4 : 0;
    } else {
        Actor* parent = sActorMgr->mTable.findById(param->mParentId);
        if (parent != NULL) {
            s32 actorId = parent->getActorId();
            if (actorId == cActorId_EnemyShadowLink) {
                mVariation = mIsLarge ? 5 : 1;
            } else if (actorId == cActorId_EnemyFallMaster) {
                mVariation = 2;
                frames = 10;
            } else if (actorId == cActorId_EnemyJewelRock) {
                mVariation = 3;
            }
        }
    }
    EventPlayerArg arg(Actor::getEventPlayerName()->cstr(), this);
    arg.mVariation = mVariation;
    createEventPlayerFromArg(&arg, NULL);
    mVariation = -1;

    mTimer = Timer(frames, 1.0f / frames);
    mFlags |= 2;
}

ObjShockWave::~ObjShockWave()
{

}
