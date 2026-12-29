#include "Actor/Boss/ObjBlackShueyesBall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/BlackShueyesBallEffect.hpp"
#include "Actor/Boss/BlackShueyesBallGroup.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/HookShotReturn.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/ItemLevel.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

extern s32 data_006A0B94;
extern s32 data_006A0B98;
extern s32 data_006A0B9C;
extern s32 data_006A0BA0;
extern s32 sEnemyBlackShueyesTypeInfoGuard;

void EnemyBlackShueyes::setBallId(s32* id, s32 ball)
{
    (f32&)*((u32)ball < 3 ? &mMainBalls.mBallIds[ball] : &mSubBalls.mBallIds[safeIndex(ball - 3, 3)]) = flt(*id);
}

void EnemyBlackShueyes::onBallReturn(s32 ball)
{
    if ((u32)ball >= 3) {
        s32 shotBallNum = mSubBalls.mShotBallNum;
        if (shotBallNum != 0) mSubBalls.mShotBallNum = shotBallNum - 1;
        return;
    }
    s32 shotBallNum2 = mMainBalls.mShotBallNum;
    if (shotBallNum2 != 0) mMainBalls.mShotBallNum = shotBallNum2 - 1;
}

void EnemyBlackShueyes::getBallPosition(sead::Vector3f* outPosition, s32 ball)
{
    if ((u32)ball >= 3) {
        mSubBalls.getBallPosition(outPosition, ball - 3);
        return;
    }
    mMainBalls.getBallPosition(outPosition, ball);
}

void BlackShueyesBallGroup::getBallPosition(sead::Vector3f* outPosition, s32 ball)
{
    sead::Vector3f* vector3f = &mPositions[ball];
    if ((mCalculatedMask & lsl(1, ball)) != 0) {
        if ((u32)ball >= 3) vector3f = &mPositions[0];
        *outPosition = *vector3f;
        return;
    }
    mFormation.calcBallPosition(outPosition, ball);
    if ((u32)ball >= 3) vector3f = &mPositions[0];
    *vector3f = *outPosition;
    mCalculatedMask |= lsl(1, ball);
}

bool ObjBlackShueyesBall::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (hitKind == cHitKind_Sword) {
            sPlayerMgr2->damageWithIce(-((s16)mHitAttr->mAttack));
        } else if (hitKind == cHitKind_Hammer) {
            sPlayerMgr2->startHammerRecoil(&mPosition, 0.3f);
        } else if (hitKind == cHitKind_HookShot) {
            startHookShotReturn(contact);
        } else if (hitKind == cHitKind_Net) {
            sPlayerMgr2->startNetRecoil(&mPosition, 0.3f);
        }
    }
    return false;
}

void ObjBlackShueyesBall::setEffect(BlackShueyesBallEffect kind)
{
    s32 effect3[2];
    s32 effect2[2];
    s32 effect[2];
    xlink::UserInstanceELink* effects;
    const char* effectName;
    if (kind == cBlackShueyesBallEffect_Wait) {
        mAttackEffect.fade();
        mTriangleEffect.fade();
        xlink::EventELink* event = mWaitEffect.mEvent;
        if (event && event->mId == mWaitEffect.mId) {
            s32 flags = event->mFlags;
            if ((flags & 4) != 0 || (flags & 64) != 0) goto L4A;
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) goto L4A;
        }
        if (!mEventPlayer.mEffects) {
            mWaitEffect.mEvent = NULL;
            mWaitEffect.mId = 0;
        } else {
            if (event && event->mId == mWaitEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Wait");
            mWaitEffect = (*(xlink::HandleELink*)effect);
        }
    L4A:;
        if (mIsNew) {
            mIsNew = false;
            mShadow->setVisible(true);
            if ((u16)mArgs[3] == 0) {
                effects = mEventPlayer.mEffects;
                effectName = "Appear";
                if (!effects) goto LAC;
            } else {
                effects = mEventPlayer.mEffects;
                effectName = "Appear2";
                if (!effects) goto LAC;
            }
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, effectName);
        }
    } else if (kind == cBlackShueyesBallEffect_Attack) {
        mWaitEffect.fade();
        mTriangleEffect.fade();
        xlink::EventELink* event2 = mAttackEffect.mEvent;
        if (event2 && event2->mId == mAttackEffect.mId) {
            s32 flags2 = event2->mFlags;
            if ((flags2 & 4) != 0 || (flags2 & 64) != 0) goto LAC;
            nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
            if (emitterSet2 && event2->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) goto LAC;
        }
        if (!mEventPlayer.mEffects) {
            mAttackEffect.mEvent = NULL;
            mAttackEffect.mId = 0;
        } else {
            if (event2 && event2->mId == mAttackEffect.mId) event2->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect2), mEventPlayer.mEffects, "Attack");
            mAttackEffect = (*(xlink::HandleELink*)effect2);
        }
    } else {
        if (kind != cBlackShueyesBallEffect_Triangle) return;
        mWaitEffect.fade();
        mAttackEffect.fade();
        xlink::EventELink* event3 = mTriangleEffect.mEvent;
        if (event3 && event3->mId == mTriangleEffect.mId) {
            s32 flags3 = event3->mFlags;
            if ((flags3 & 4) != 0 || (flags3 & 64) != 0) goto LAC;
            nw::eft::EmitterSet* emitterSet3 = event3->mEffect.mEmitterSet;
            if (emitterSet3 && event3->mEffect.mCreateId == emitterSet3->mCreateId && emitterSet3->mEmitterNum > 0) goto LAC;
        }
        if (!mEventPlayer.mEffects) {
            mTriangleEffect.mEvent = NULL;
            mTriangleEffect.mId = 0;
        } else {
            if (event3 && event3->mId == mTriangleEffect.mId) event3->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect3), mEventPlayer.mEffects, "TriAttack");
            mTriangleEffect = (*(xlink::HandleELink*)effect3);
        }
    }
LAC:;
    mEffectKind = kind;
}

void ObjBlackShueyesBall::startWarp(bool isShrinking, s32 frames)
{
    s32 effect[3];
    mWarpFrames = frames;
    mWarpTimer = mWarpFrames;
    mIsShrinking = isShrinking;
    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
    if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Warp");
}

void ObjBlackShueyesBall::shoot(s32 delay)
{
    mShotDelay = delay;
    mIsShot = true;
    mIsReturning = false;
    Collider* collider = mCollider;
    if (collider) collider->mIsEnabled = true;
    if (delay != 0) return;
    startShot();
}

void ObjBlackShueyesBall::returnToRing()
{
    if (mIsShot) {
        mIsReturning = true;
        mReturnsToRing = true;
    }
}

void ObjBlackShueyesBall::startShot()
{
    mShotStart = mPosition;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    mShotTarget.z = playerPosition->z;
    mShotTarget.x = x;
    mShotTarget.y = y;
    f32 ownY = mPosition.y;
    mShotTarget.y = ownY;
    mShotStart.y = ownY;
    playSE(sead::SafeString("SE_BlackShueyesBall_SHOT"), NULL);
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    s32 sEnemyBlackShueyesTypeInfoGuard2 = sEnemyBlackShueyesTypeInfoGuard;
    EnemyBlackShueyes* enemyBlackShueyes = sead::DynamicCast<EnemyBlackShueyes>(actor);
    if (enemyBlackShueyes) {
        sEnemyBlackShueyesTypeInfoGuard2 = enemyBlackShueyes->mShotCount + 1;
        enemyBlackShueyes->mShotCount = sEnemyBlackShueyesTypeInfoGuard2;
    }
}

void ObjBlackShueyesBall::create(s16 index, EnemyBlackShueyes* boss, bool isMain, bool isReappearing)
{
    s32 param[177];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBlackShueyesBall);
    s32 id = boss->mId;
    ((ActorParam*)param)->mArgs[1] = index;
    ((ActorParam*)param)->mParentId = id;
    ((ActorParam*)param)->mArgs[2] = isMain ^ 1;
    ((ActorParam*)param)->mArgs[3] = isReappearing;
    ((ActorParam*)param)->mPosition = boss->mPosition;
    ((ActorParam*)param)->mPosition.y = boss->mStartPosition.y + 1.0f;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjBlackShueyesBall::calc()
{
    s32 b98[27];
    f32 z;
    f32 x;
    mAngle = field<s32>(mIsShot ? (void*)&sBlackShueyesBallTurnStepShot : (void*)&sBlackShueyesBallTurnStep, 0x0) + mAngle;
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    Actor* boss = sead::IsDerivedFrom<EnemyBlackShueyes>(actor) ? actor : NULL;
    s32 pitch = 0x15555555;
    if (boss) {
        if (!mIsShot) {
            ((EnemyBlackShueyes*)boss)->getBallPosition(&mPosition, mArgs[1]);
            mPosition.y += 1.0f;
        } else {
            s32 shotDelay = mShotDelay;
            if (shotDelay == 0) {
                copy<3>(b98, mIsReturning ? &mShotStart : &mShotTarget);
                if (mReturnsToRing) {
                    ((EnemyBlackShueyes*)boss)->getBallPosition((sead::Vector3f*)b98, mArgs[1]);
                    field<s32>(b98, 0x4) = bits(mShotTarget.y);
                }
                bool hasArrived = chaseRate(&mPosition, *(sead::Vector3f*)b98, 1.0f, 0.3f, 0.3f);
                if (hasArrived) {
                    if (!mIsReturning) {
                        mIsReturning = true;
                    } else {
                        ((EnemyBlackShueyes*)boss)->onBallReturn(mArgs[1]);
                        mIsShot = false;
                        mReturnsToRing = false;
                        Collider* collider = mCollider;
                        if (collider) collider->mIsEnabled = false;
                    }
                }
            } else {
                mShotDelay = shotDelay - 1;
                if (shotDelay == 1) startShot();
            }
        }
        CollisionShape* shape = mShape;
        if (shape) {
            z = mPosition.z;
            f32 shapeY = mPosition.y - 0.5f;
            shape->mPosition.x = mPosition.x;
            shape->mPosition.y = shapeY;
            shape->mPosition.z = z;
            mShape->update();
            field<s32>(b98, 0x0) = 0;
            field<s32>(b98, 0x8) = 0;
            field<s16>(b98, 0x10) = -1;
            field<s32>(b98, 0xC) = 0;
            field<s32>(b98, 0x14) = 0xFF;
            field<s32>(b98, 0x18) = 0;
            field<s32>(b98, 0x1C) = 0;
            field<u8>(b98, 0x20) = 0;
            field<s32>(b98, 0x4) = (s32)&mHitDelegate;
            field<s32>(b98, 0x1C) = (s32)mShape;
            field<s32>(b98, 0xC) = mId;
            field<u16>(b98, 0x10) = (u16)mRoom;
            field<s32>(b98, 0x14) = 1;
            field<s32>(b98, 0x18) = (s32)mHitAttr;
            sCollisionMgr->checkHitInRoom((HitQuery*)b98, 0x1600);
        }
        pitch = field<s32>(boss, 0x500);
    }
    s32 warpTimer = mWarpTimer;
    if (warpTimer > 0) {
        mWarpTimer = warpTimer - 1;
        f32 x18 = 0.0f;
        f32 frameNum = (f32)mWarpFrames;
        if (x18 != frameNum) x18 = ((f32)(warpTimer - 1) - x18) / (frameNum - x18);
        if (!mIsShrinking) {
            mScaleRate = 0.5f + (1.0f - x18) * 0.5f;
        } else {
            mScaleRate = 0.5f + x18 * 0.5f;
        }
    }
    ActorModel* model = mModel;
    f32 scale = mScaleRate * 1.25f;
    model->mFlags |= 0x40000000;
    model->mScale.x = scale;
    model->mScale.y = scale;
    model->mScale.z = scale;
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    makeMatrixY(&model2->mMatrix, mAngle, &mPosition);
    field<f32>(b98, 0x2C) = 1.0f;
    field<f32>(b98, 0x30) = 0.0f;
    field<f32>(b98, 0x34) = 0.0f;
    rotateY((sead::Vector3f*)((s32)b98 + 0x2C), -mAngle);
    makeQuat((sead::Quatf*)((s32)b98 + 8), (sead::Vector3f*)((s32)b98 + 0x2C), pitch);
    makeMatrix((sead::Matrix33f*)((s32)b98 + 0x44), (sead::Quatf*)((s32)b98 + 8));
    multiplyRotation(&model2->mMatrix, &model2->mMatrix, (sead::Matrix33f*)((s32)b98 + 0x44));
    mModel->updateMatrix();
    s32 scaleRate = bits(mScaleRate);
    field<s32>(b98, 0x38) = scaleRate;
    field<f32>(b98, 0x3C) = 1.0f;
    field<s32>(b98, 0x40) = scaleRate;
    mShadow->setScale((sead::Vector3f*)((s32)b98 + 0x38));
    mShadow->followActor();
}

bool ObjBlackShueyesBall::onAttackContact(ContactInfo* contact)
{
    if (mIsShot && !mIsReturning) mIsReturning = true;
    return true;
}

ObjBlackShueyesBall::ObjBlackShueyesBall(ActorParam* param)
    : Actor(param)
{
    s32 b1028;
    s32 b28[1];
    s32 b1c;
    f32 x;
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    s32 v = data_006A0B94;
    mAttackDelegate.mFunction[1] = data_006A0B98;
    mAttackDelegate.mOwner = this;
    mAttackDelegate.mFunction[0] = v;
    s32 v2 = data_006A0B9C;
    mHitDelegate.mFunction[1] = data_006A0BA0;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v2;
    mCollider = NULL;
    mShape = NULL;
    mModel = NULL;
    mShadow = NULL;
    mShotTarget.x = 0.0f;
    mShotTarget.y = 0.0f;
    mShotTarget.z = 0.0f;
    mShotStart.x = 0.0f;
    mShotStart.y = 0.0f;
    mShotStart.z = 0.0f;
    mWaitEffect.mEvent = NULL;
    mAttackEffect.mEvent = NULL;
    mTriangleEffect.mEvent = NULL;
    mScaleRate = 1.0f;
    mShotDelay = 0;
    mWarpTimer = 0;
    mWarpFrames = 0;
    mEffectKind = cBlackShueyesBallEffect_None;
    mIsShot = false;
    mIsReturning = false;
    mIsShrinking = false;
    mReturnsToRing = false;
    mIsNew = true;
    field<s32>(b28, 0x0) = 1;
    ActorModel* actorModel = createModel(1, 0, 0, field<s32>(b28, 0x0), 0, 0);
    mModel = actorModel;
    mEventPlayer.mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    actorModel->mScale.x = 1.25f;
    actorModel->mScale.y = 1.25f;
    actorModel->mScale.z = 1.25f;
    Shadow* shadow = createShadow(0);
    mShadow = shadow;
    shadow->setVisible(false);
    CollisionShape* collisionShape = createShape(0);
    collisionShape->mPosition = mPosition;
    collisionShape->update();
    mShape = collisionShape;
    field<u16>(b28, 0x0) = 0x120;
    collisionShape->mAttribute = 0x120;
    CollisionShape* shape = mShape;
    shape->mFlags |= 8;
    if ((u32)sPlayerMgr->getItemLevel(1) < 3) {
        CollisionShape* shape2 = mShape;
        shape2->mFlags |= 0x8000;
    }
    mCollider = new Collider();
    HitAttr* hitAttr = getHitAttr(0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    b1c = mId;
    initCollider(mCollider, mShape, mHitAttr, &b1c, mRoom, (ContactDelegate*)&mAttackDelegate, 0x1100);
    Actor* actor6 = sActorMgr->mTable.findById(param->mParentId);
    EnemyBlackShueyes* enemyBlackShueyes = sead::DynamicCast<EnemyBlackShueyes>(actor6);
    if (enemyBlackShueyes) {
        s32 id = mId;
        b1028 = id;
        enemyBlackShueyes->mCameraEvent->addActiveActor(id);
        s16 args = param->mArgs[1];
        b1028 = mId;
        enemyBlackShueyes->setBallId(&b1028, args);
    }
    Collider* collider7 = mCollider;
    if (collider7) collider7->mIsEnabled = false;
}

ObjBlackShueyesBall::~ObjBlackShueyesBall()
{

}
