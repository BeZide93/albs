#include "Minigame/MiniGameRSObj.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/MiniGameRSCrowly.hpp"
#include "Minigame/MiniGameRSMgr.hpp"
#include "Minigame/S_0072623C.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 data_0069EAC8;
extern s32 data_0069EACC;
extern s32 data_0069EAD0;
extern s32 data_0069EAD4;
extern S_0072623C* data_0072623C;

void MiniGameRSMgr::notifyLostBall()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_MiniGameRSMgr, sActorMgr2->mTable.mActors);
    ActorBase* p2 = *p;
    S_0072623C* s_0072623C = data_0072623C;
    MiniGameRSMgr* miniGameRSMgr = sead::DynamicCast<MiniGameRSMgr>(p2);
    if (miniGameRSMgr) {
        s_0072623C = NULL;
        miniGameRSMgr->mPotStreak = (s32)s_0072623C;
    }
}

void MiniGameRSMgr::notifyMiss()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_MiniGameRSMgr, sActorMgr2->mTable.mActors);
    ActorBase* p2 = *p;
    S_0072623C* s_0072623C = data_0072623C;
    MiniGameRSMgr* miniGameRSMgr = sead::DynamicCast<MiniGameRSMgr>(p2);
    if (miniGameRSMgr) {
        s_0072623C = (S_0072623C*)miniGameRSMgr->mHasSwung;
        if (s_0072623C) {
            s_0072623C = (S_0072623C*)(miniGameRSMgr->mMissNum + 1);
            miniGameRSMgr->mMissNum = (s32)s_0072623C;
        }
    }
}

bool MiniGameRSObj::flyToTarget()
{
    s32 targetId = mTargetId;
    if (targetId != 0) {
        Actor* actor = sActorMgr->mTable.findById(targetId);
        if (actor) {
            MiniGameRSCrowly* miniGameRSCrowly = sead::DynamicCast<MiniGameRSCrowly>(actor);
            if ((u8)miniGameRSCrowly->mStateMachine.mState == 0) {
                f32 y = mPosition.y;
                if (y - miniGameRSCrowly->mPosition.y > 0.0f) {
                    s32 homingFrames = mHomingFrames;
                    if (homingFrames <= 0) {
                        homingFrames = toInt(mVelocity.y * 100.0f);
                        mHomingFrames = homingFrames;
                    }
                    s32 v = homingFrames - 1;
                    s32 v2 = v;
                    mHomingFrames = v;
                    if (v <= 0) mTargetId = 0;
                    f32 positionX = mPosition.x;
                    f32 positionZ = mPosition.z;
                    f32 nextX = positionX + (miniGameRSCrowly->mPosition.x + miniGameRSCrowly->mVelocity.x * (f32)v2 - positionX) * (1.0f / (f32)(v > 1 ? v : 1));
                    s32 v3 = v;
                    if (v <= 1) v = 1;
                    mPosition.x = nextX;
                    f32 nextZ = positionZ + (miniGameRSCrowly->mPosition.z + miniGameRSCrowly->mVelocity.z * (f32)v3 - positionZ) * (1.0f / (f32)v);
                    mPosition.z = nextZ;
                    f32 y2 = mVelocity.y;
                    mVelocity.x = nextX - positionX;
                    mVelocity.z = nextZ - positionZ;
                    mPosition.y = y + y2;
                    return true;
                }
            }
        }
    }
    return false;
}

bool MiniGameRSObj::checkMapHit(sead::Vector3f* correction, f32 radius)
{
    sead::Vector3f vector;
    s32 queryDefaults[11];
    s32 query[15];
    sead::Vector3f start;
    field<s32>(queryDefaults, 0x0) = 0;
    field<s32>(queryDefaults, 0x14) = 0xFF;
    field<s32>(queryDefaults, 0x4) = 0;
    field<s32>(queryDefaults, 0x8) = 0;
    field<s32>(queryDefaults, 0xC) = 0;
    field<s16>(queryDefaults, 0x10) = -1;
    field<s32>(queryDefaults, 0x18) = 0;
    field<s32>(queryDefaults, 0x1C) = 0;
    field<s32>(queryDefaults, 0x20) = 0;
    field<f32>(queryDefaults, 0x24) = 0.0f;
    field<u8>(queryDefaults, 0x28) = 0;
    field<u8>(queryDefaults, 0x29) = 1;
    memcpy(query, queryDefaults, 0x2A);
    field<f32>(query, 0x2C) = 0.0f;
    vector = *&sead::Vector3f::zero;
    start = mPrevPosition;
    ContactDelegate* contactDelegate = mContactDelegate;
    field<s32>(query, 0x1C) = (s32)&mPosition;
    field<s32>(query, 0x0) = (s32)correction;
    field<s32>(query, 0x4) = (s32)contactDelegate;
    field<s32>(query, 0x20) = (s32)&start;
    field<f32>(query, 0x2C) = radius;
    field<f32>(query, 0x30) = 0.0f;
    field<f32>(query, 0x34) = radius;
    field<f32>(query, 0x38) = 0.0f;
    field<s32>(query, 0xC) = mId;
    field<s32>(query, 0x14) = 0xDDF;
    field<u16>(query, 0x10) = (u16)mRoom;
    field<s32>(query, 0x18) = (s32)mHitAttr;
    return sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f);
}

void MiniGameRSObj::bounceOffMap(sead::Vector3f* correction)
{
    s32 effect[2];
    f32 x;
    mPosition.setAdd(mPosition, *correction);
    f32 x5 = mVelocity.x;
    f32 y = mVelocity.y;
    f32 z = mVelocity.z;
    if (__builtin_sqrtf(x5 * x5 + y * y + z * z) > 0.1f) {
        if (!mEventPlayer.mEffects) {
            mEffect.mEvent = NULL;
            mEffect.mId = 0;
        } else {
            xlink::EventELink* event = mEffect.mEvent;
            if (event && event->mId == mEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Land");
            mEffect = (*(xlink::HandleELink*)effect);
        }
        if (mBounceNum < 2) playSE(sead::SafeString("SE_Baseball_BOUND"), NULL);
    }
    mContactNormal.normalize();
    reflectVector(&mVelocity, &mVelocity, &mContactNormal);
    if (mContactNormal.x * 0.0f + mContactNormal.y * 1.0f + mContactNormal.z * 0.0f <= 0.95f) {
        f32 slowedY = mVelocity.y * 0.9f;
        f32 slowedZ = mVelocity.z * 0.9f;
        mVelocity.x *= 0.9f;
        mVelocity.y = slowedY;
        mVelocity.z = slowedZ;
    } else {
        f32 slidX = mVelocity.x * 0.975f;
        f32 bouncedY = mVelocity.y * 0.7f;
        mVelocity.z *= 0.975f;
        mVelocity.x = slidX;
        mVelocity.y = bouncedY;
    }
    if (!mHasBounced) mHasBounced = true;
    mBounceNum++;
}

void MiniGameRSObj::updateModel()
{
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, mAngleX, mAngleY, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    model3->mScale.x = 0.6f;
    model3->mScale.y = 0.6f;
    model3->mScale.z = 0.6f;
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
}

void MiniGameRSObj::calc()
{
    sead::Vector3f correction;
    f32 x;
    if (mHasHitPot) {
        mIsDead = true;
    } else {
        if (!flyToTarget()) {
            mPosition.setAdd(mPosition, mVelocity);
            mVelocity.setMul(mVelocity, 0.99f);
        }
        if (mIsHit) mVelocity.y -= 0.02f;
        mAngleX = mSpinSpeedX + mAngleX;
        mAngleY = mSpinSpeedY + mAngleY;
        updateModel();
        s32 frames = mFrames;
        if (!mIsHit) {
            if (frames > 0x5A) {
                mIsDead = true;
                if (!mHasHitPot) MiniGameRSMgr::notifyLostBall();
                MiniGameRSMgr::notifyMiss();
                return;
            }
        } else {
            if (frames > 0xB4) {
                mIsDead = true;
                if (mHasHitPot) return;
                MiniGameRSMgr::notifyLostBall();
                return;
            }
            correction.x = 0.0f;
            correction.y = 0.0f;
            correction.z = 0.0f;
            if (checkMapHit(&correction, 0.1f)) bounceOffMap(&correction);
        }
        if (mPosition.y >= -1.0f) {
            CollisionShape* shape = mShape;
            if (shape && mCollider->mIsEnabled) {
                shape->mPosition = mPosition;
                mShape->update();
            }
            mFrames++;
            return;
        }
        mIsDead = true;
        if (!mHasHitPot) MiniGameRSMgr::notifyLostBall();
    }
}

void MiniGameRSObj::onMapContact(ContactInfo* contact)
{
    mContactNormal = contact->mNormal;
    onContact(contact);
}

bool MiniGameRSObj::onBallContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MiniGameRSPeace) {
            reflectVector(&mVelocity, &mVelocity, &contact->mNormal);
            mVelocity.setMul(mVelocity, 0.9f);
        }
    }
    return true;
}

MiniGameRSObj::MiniGameRSObj(ActorParam* param)
    : Actor(param)
{
    s32 b2c;
    f32 x;
    mCollider = NULL;
    mShape = NULL;
    s32 v = data_0069EAC8;
    s32 v2 = data_0069EACC;
    mBallDelegate.mOwner = this;
    mBallDelegate.mFunction[0] = v;
    mBallDelegate.mFunction[1] = v2;
    mEffect.mEvent = NULL;
    mModel = NULL;
    mShadow = createShadow(0);
    mIsHit = false;
    mHasHitPot = false;
    mHasBounced = false;
    mIsFast = false;
    mTargetId = 0;
    mHomingFrames = 0;
    mFrames = 0;
    mAngleX = 0;
    mAngleY = 0;
    mSpinSpeedX = sMiniGameRSObjSpinSpeedX;
    mSpinSpeedY = sMiniGameRSObjSpinSpeedY;
    mContactNormal.x = 0.0f;
    mContactNormal.y = 1.0f;
    mContactNormal.z = 0.0f;
    mContactDelegate = (ContactDelegate*)&mMapDelegate;
    mBounceNum = 0;
    s32 v4 = data_0069EAD0;
    s32 v5 = data_0069EAD4;
    mMapDelegate.mOwner = this;
    mMapDelegate.mFunction[0] = v4;
    mMapDelegate.mFunction[1] = v5;
    mModel = createModel(1, 0, 0, true, 0, 0);
    mShadow->setVisible(true);
    s32 isFast = (u16)param->mArgs[1];
    if (isFast != 1) isFast = 0;
    mIsFast = isFast;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = isFast != 0 ? 0.4f : 0.3f;
    CollisionShape* collisionShape = createShape(0);
    collisionShape->mAttribute = 0xE0;
    collisionShape->mPosition = mPosition;
    collisionShape->update();
    mShape = collisionShape;
    Collider* collider_ = new Collider();
    mCollider = collider_;
    b2c = mId;
    initCollider(collider_, mShape, mHitAttr, &b2c, mRoom, (ContactDelegate*)&mBallDelegate, 0xFFFF);
    mCollider->mIsEnabled = true;
    updateModel();
}

MiniGameRSObj::~MiniGameRSObj()
{

}
