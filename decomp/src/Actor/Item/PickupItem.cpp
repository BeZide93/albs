#include "Actor/Item/PickupItem.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MojRaft.hpp"
#include "Actor/Object/ObjBoomerangBase.hpp"
#include "Actor/Object/ObjBoomerangBaseParts.hpp"
#include "Actor/Object/ObjDemonBase.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Event/CatchInsectEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/Shadow.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

extern s32 data_00694050;
extern s32 data_00694054;
extern s32 data_00694058;
extern s32 data_0069405C;
extern u8 data_00694060[];
extern f32 data_00694064;

void PlayerMgr::onPickupItemTouch()
{
    mStateMgr->onPickupItemTouch();
}

// After these frames the item blinks for 100 more and is gone; 400 for a negative number.
void PickupItem::startVanish(s32 frames)
{
    mVanishState = 1;
    s32 v = frames >= 0 ? frames : 0x190;
    mVanishTimer.mDuration = v;
    if (v == 0) {
        mVanishTimer.mRate = 0.0f;
    } else {
        mVanishTimer.mRate = 1.0f / (f32)(u32)v;
    }
    mVanishTimer.mTime = 0;
}

void PickupItem::cancelVanish()
{
    ActorModel* model = mModel;
    mVanishState = 0;
    Shadow* shadow = mShadow;
    if (!model || !shadow) return;
    model->setVisible(true);
    shadow->setVisible(true);
}

void PickupItem::init()
{
    sead::Vector3f vector;
    f32 x;
    if ((u16)mCollisionKind == 0) {
        f32 radius = mRadius;
        vector.x = 0.0f;
        vector.y = radius;
        vector.z = 0.0f;
        moveAndCollide(&vector, 0xDDF, mRadius);
    }
}

bool PickupItem::preCalc()
{
    bool v = Actor::preCalc();
    if (mNetState != 2) {
        if ((sMiniGameMgr->mFlags & 8) != 0) v = true;
        return v;
    }
    ActorModel* model = mModel;
    Shadow* shadow = mShadow;
    if (model && shadow) {
        model->setVisible(false);
        shadow->setVisible(false);
    }
    if (func_00556CD0(sPlayerMgr) == 0) mIsDead = true;
    return false;
}

void PickupItem::postCalc(s32 result)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z;
    if (result == 0) {
        s16 collisionKind = mCollisionKind;
        s32 v = collisionKind != 0 && !mIsGroundInWater ? 0 : 1;
        mTouchesGround = false;
        unk428 = 0;
        mIsGroundInWater = false;
        if (collisionKind == 0 && v != 0) {
            f32 radius = mRadius;
            f32 x = 0.0f;
            vector.x = x;
            vector.y = radius;
            vector.z = x;
            s32 v2 = moveAndCollide(&vector, 0xDDF, mRadius);
            unk428 = v2;
            if (v2 != 0) {
                bool v4 = touchesWater();
                if (v4) x = -0.25f;
                f32 modelOffsetY = mModelOffsetY;
                f32 x6 = modelOffsetY + (x - modelOffsetY) * 0.1f;
                mModelOffsetY = x6;
                z = mPosition.z;
                f32 x7 = mPosition.x;
                f32 x8 = mPosition.y + x6;
                vector2.x = x7;
                vector2.y = x8;
                vector2.z = z;
                ActorModel* model = mModel;
                if (model) {
                    model->mFlags |= 0x40000000;
                    model->mMatrix.m[0][3] = x7;
                    model->mMatrix.m[1][3] = vector2.y;
                    model->mMatrix.m[2][3] = vector2.z;
                    model->updateMatrix();
                }
                Shadow* shadow = mShadow;
                if (shadow) shadow->setPosition(&vector2);
            }
        }
    }
    Actor::postCalc(result);
}

// The hookshot or the boomerang starts to pull the item, the player or a net takes it.
bool PickupItem::onTouch(ContactInfo* info)
{
    if (sPlayerMgr != NULL) sPlayerMgr->onPickupItemTouch();
    if (!mCanTake || info->mOtherAttr == NULL) return false;

    s32 otherId = info->mOtherId;
    HitKind hitKind = info->mOtherAttr->mHitKind;
    if (mPullerId == 0 && (hitKind == cHitKind_HookShot || hitKind == cHitKind_Boomerang)) {
        Actor* actor = sActorMgr->mTable.findById(otherId);
        if (actor == NULL) return false;
        bool isReturning;
        if (hitKind == cHitKind_HookShot) {
            ObjHookShot* hookShot = sead::DynamicCast<ObjHookShot>(actor);
            isReturning = hookShot != NULL && hookShot->startReturn();
        } else {
            ObjBoomerangBase* boomerang = sead::DynamicCast<ObjBoomerangBase>(actor);
            isReturning = boomerang != NULL && boomerang->startReturn();
        }
        if (isReturning) {
            mVanishState = 0;
            mPullerId = otherId;
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            onPullStart();
        }
        return true;
    }

    if (hitKind == cHitKind_Sword || hitKind == 17) {
        if (isPlayerId(&info->mOtherId)) {
            if (mIsDead) return false;
            if (onPlayerTouch(hitKind)) return true;
        } else {
            Actor* actor = sActorMgr->mTable.findById(otherId);
            if (actor == NULL) return false;
            EnemyShadowLink* shadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
            if (shadowLink != NULL && onShadowLinkTouch(shadowLink)) return true;
        }
    }

    if (hitKind != cHitKind_Net || mItemNum == 0) return false;
    if (unk42A == 0) {
        mNetState = 1;
    } else {
        ShadowLinkItem content;
        switch (mItemNum) {
        case cBottleContent_Heart:
            content = cShadowLinkItem_Heart;
            break;
        case cBottleContent_AppleRed:
            content = cShadowLinkItem_AppleRed;
            break;
        case cBottleContent_AppleGreen:
            content = cShadowLinkItem_AppleGreen;
            break;
        default:
            return true;
        }
        if (!sShadowLinkMgr->fillBottle(info->mOtherId, content)) return true;
        mIsDead = true;
    }
    if (isPlayerId(&info->mOtherId)) {
        sSoundMgr->playSystemSE("SE_PL_Net_GET", NULL);
    } else {
        sSoundMgr->playShadowLinkSE("SE_PL_Net_GET", NULL);
    }
    return true;
}

void PickupItem::startWaterFloat()
{
    mFlags |= 4;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = -0.1f;
}

bool PickupItem::onShadowLinkTouch(EnemyShadowLink* shadowLink)
{
    return true;
}

void PickupItem::setItemNum(s32 itemNum)
{
    if ((u32)itemNum >= 0xE) return;
    mItemNum = itemNum;
    registerEventReceiver();
}

void ObjDemonBase::executeTreasureBox()
{
    updateRise();
}

// The item comes up out of a treasure box and stays there for two seconds.
void PickupItem::updateRise()
{
    if ((sMiniGameMgr->mFlags & 8) == 0 || !sMenuMgr->isWipeClosed()) {
        u8 riseState = mRiseState;
        if (riseState == 0) {
            u32 time = mRiseTimer.mTime;
            if (time < mRiseTimer.mDuration) {
                mRiseTimer.mTime = (s32)time + 1;
            } else {
                mRiseTimer.mDuration = 0x78;
                mRiseTimer.mRate = 0.008333334f;
                mRiseTimer.mTime = 0;
                mRiseState = 1;
            }
            s32 v2 = mRiseTimer.mDuration - mRiseTimer.mTime;
            if (v2 <= 1) v2 = 1;
            f32 y = mPosition.y;
            mPosition.y = y + (mRiseTargetY - y) * (1.0f / (f32)v2);
            return;
        }
        if (riseState != 1) return;
        u32 time2 = mRiseTimer.mTime;
        if (mRiseTimer.mDuration > time2) {
            mRiseTimer.mTime = (s32)time2 + 1;
            return;
        }
        if ((sMiniGameMgr->mFlags & 8) != 0) return;
    }
    mIsDead = true;
}

void PickupItem::onEventCalc(Event* event)
{
    if (mNetState == 1 && sPlayerMgr->startCatchInsect((BottleContent)mItemNum, mId)) {
        ActorModel* model = mModel;
        mNetState = 2;
        Shadow* shadow = mShadow;
        if (model && shadow) {
            model->setVisible(false);
            shadow->setVisible(false);
        }
    }
}

// What every item does each frame: follows what pulls it or moves, checks who touches it, blinks before it is gone.
void PickupItem::updateItem()
{
    sead::Vector3f vector;
    f32 y;
    f32 z;
    bool isGroundInWater;
    f32 x;
    s32 pullerId = mPullerId;
    if (pullerId == 0) {
        if (!mCanTake) {
            u32 time = mTakeTimer.mTime;
            if (time < mTakeTimer.mDuration) {
                mTakeTimer.mTime = (s32)time + 1;
            } else if (!mIsTakeBlocked) {
                mCanTake = true;
            }
        }
        s16 collisionKind = mCollisionKind;
        if (collisionKind != 0) {
            isGroundInWater = mIsGroundInWater;
            if (!isGroundInWater) goto L4F;
        }
        isGroundInWater = true;
    L4F:;
        mTouchesGround = false;
        unk428 = 0;
        mIsGroundInWater = false;
        if (collisionKind != 2) {
            if (!isGroundInWater) {
                func_0037D2B4();
            } else {
                f32 radius = mRadius;
                vector.x = 0.0f;
                vector.y = radius;
                vector.z = 0.0f;
                unk428 = moveAndCollide(&vector, 0xDDF, mRadius);
            }
        }
    } else {
        Actor* actor = sActorMgr->mTable.findById(pullerId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_ObjHookShot) {
                s32 actorId2 = actor->getActorId();
                if (actorId2 != cActorId_ObjBoomerang) {
                    s32 actorId3 = actor->getActorId();
                    if (actorId3 != cActorId_ObjBoomerangRental) {
                        s32 actorId4 = actor->getActorId();
                        if (actorId4 != cActorId_ObjBoomerangHypha) goto L36;
                    }
                }
                if (((ObjHookShot*)actor)->getPosition(&mPosition)) goto L64;
            } else if (((ObjHookShot*)actor)->getTipPosition(&mPosition, 0.0f)) {
                goto L64;
            }
        }
    L36:;
        onPullEnd();
        mPullerId = 0;
    }
L64:;
    CollisionShape* otherTouchShape = mOtherTouchShape;
    if (!otherTouchShape) {
        y = mPosition.y;
        f32 x13 = y - mPrevPosition.y;
        CollisionShape* touchShape = mTouchShape;
        f32 x14 = mPosition.x;
        z = mPosition.z;
        if (mTouchHeight > 1.2f && (x13 < 1.1920929e-7f || isOnGround()) && mStartPosition.y + (3.0f - mRadius * 2.0f) > mPosition.y) {
            f32 x15 = x13;
            if (x15 > -0.05f) x15 = -0.05f;
            f32 x16 = mTouchHeight + x15;
            mTouchHeight = x16;
            if (x16 <= 1.2f) x16 = 1.2f;
            mTouchHeight = x16;
        }
        if (unk427 != 0) {
            f32 touchHeight = mTouchHeight;
            f32 touchHeightMax = mTouchHeightMax;
            if (touchHeightMax > touchHeight && x13 > 0.0f && mStartPosition.y + (1.2f - mRadius * 2.0f) < mPosition.y) {
                f32 x17 = touchHeight + x13;
                mTouchHeight = x17;
                if (x17 > touchHeightMax) x17 = touchHeightMax;
                mTouchHeight = x17;
            }
        }
        f32 touchHeight2 = mTouchHeight;
        f32 x18 = mRadius * 2.0f;
        field<f32>(touchShape, 0x58) = x18;
        field<f32>(touchShape, 0x5C) = touchHeight2;
        field<f32>(touchShape, 0x60) = x18;
        touchShape->mPosition.x = x14;
        touchShape->mPosition.y = y + (1.2f - touchHeight2 * 0.5f - 0.2f);
        touchShape->mPosition.z = z;
        touchShape->update();
        checkHitInRoom(mTouchShape, (ContactDelegate*)&mDefaultTouchDelegate, mTouchMask, NULL, NULL);
    } else {
        checkHitInRoom(otherTouchShape, mTouchDelegate, mTouchMask, NULL, NULL);
    }
    s32 vanishState = mVanishState;
    u32 time2 = (s32)&mVanishTimer;
    if (vanishState == 1) {
        u32 time3 = mVanishTimer.mTime;
        if (time3 >= mVanishTimer.mDuration) {
            mVanishState = 2;
            field<s32>(time2, 0x4) = 0x64;
            field<f32>(time2, 0x8) = 0.01f;
            field<s32>(time2, 0x0) = 0;
            return;
        }
        time2 = (s32)time3 + 1;
    } else {
        if (vanishState != 2) return;
        ActorModel* model = mModel;
        Shadow* shadow = mShadow;
        s32 v12 = 1 & ~(mVanishTimer.mTime << 0xF >> 16);
        if (model && shadow) {
            model->setVisible(v12);
            shadow->setVisible(v12);
        }
        time2 = mVanishTimer.mTime;
        if (time2 >= mVanishTimer.mDuration) {
            mIsDead = true;
            return;
        }
        time2 = (s32)time2 + 1;
    }
    mVanishTimer.mTime = time2;
}

void PickupItem::func_0037D2B4()
{
    sead::Vector3f vector2;
    s32 ba0[11];
    s32 b74[15];
    s32 b30[3];
    sead::Vector3f vector;
    f32 x;
    field<s32>(ba0, 0x0) = 0;
    field<s32>(ba0, 0x4) = 0;
    field<s32>(ba0, 0x8) = 0;
    field<s32>(ba0, 0x14) = 0xFF;
    field<s16>(ba0, 0x10) = -1;
    field<s32>(ba0, 0xC) = 0;
    field<s32>(ba0, 0x18) = 0;
    field<s32>(ba0, 0x1C) = 0;
    field<s32>(ba0, 0x20) = 0;
    field<f32>(ba0, 0x24) = 0.0f;
    field<u8>(ba0, 0x28) = 0;
    field<u8>(ba0, 0x29) = 1;
    memcpy(b74, ba0, 0x2A);
    field<f32>(b74, 0x2C) = 0.0f;
    vector2 = *&sead::Vector3f::zero;
    vector = mPosition;
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    field<s32>(b30, 0x0) = bits(mPosition.x);
    field<s32>(b30, 0x4) = y;
    field<s32>(b30, 0x8) = z;
    field<f32>(b30, 0x4) = flt(y) - mRadius * 0.1f;
    ContactDelegate* contactDelegate = mContactDelegate;
    field<s32>(b74, 0x0) = 0;
    field<s32>(b74, 0x4) = (s32)contactDelegate;
    field<s32>(b74, 0x20) = (s32)&vector;
    field<s32>(b74, 0x1C) = (s32)b30;
    field<s32>(b74, 0x2C) = bits(mRadius);
    s32 radius = bits(mRadius);
    field<f32>(b74, 0x30) = 0.0f;
    field<s32>(b74, 0x34) = radius;
    field<f32>(b74, 0x38) = 0.0f;
    field<s32>(b74, 0xC) = mId;
    field<s32>(b74, 0x14) = 0xDDF;
    field<u16>(b74, 0x10) = (u16)mRoom;
    clearContacts();
    sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)b74, mCollisionMask, 2.0f, 4.0f);
}

void PickupItem::updateModel(s32 angle, sead::Vector3f* position)
{
    sead::Vector3f vector;
    f32 x;
    if (touchesWater()) {
        x = -0.25f;
    } else {
        x = 0.0f;
    }
    f32 modelOffsetY = mModelOffsetY;
    f32 x2 = modelOffsetY + (x - modelOffsetY) * 0.1f;
    mModelOffsetY = x2;
    f32 x3 = position->y + x2;
    f32 z = position->z;
    vector.x = position->x;
    vector.y = x3;
    vector.z = z;
    ActorModel* model = mModel;
    if (model) {
        model->mFlags |= 0x40000000;
        makeRotation(&model->mMatrix, 0, angle, 0);
        model->mFlags |= 0x40000000;
        model->mMatrix.m[0][3] = vector.x;
        model->mMatrix.m[1][3] = vector.y;
        model->mMatrix.m[2][3] = vector.z;
        model->mFlags |= 0x40000000;
        model->mScale = mScale;
        model->updateMatrix();
    }
    Shadow* shadow = mShadow;
    if (shadow) shadow->setPosition(&vector);
}

bool PickupItem::onGroundContact(ContactInfo* info)
{
    f32 x;
    s32 v3;
    mGroundVelocity.x = 0.0f;
    mGroundVelocity.y = 0.0f;
    mGroundVelocity.z = 0.0f;
    if (info->mNormal.y < -0.01f) mTouchesGround = true;
    Actor* actor = sActorMgr->mTable.findById(info->mOtherId);
    bool v = onContact(info);
    if (!v && !touchesWater()) {
        v3 = 0;
    } else {
        v3 = 1;
    }
    bool v4 = isInWater();
    if (v4) mIsGroundInWater = true;
    if (actor) {
        s32 actorId = actor->getActorId();
        if ((actorId == cActorId_MapFloatRoom || actorId == cActorId_MapFloatFloor || actorId == cActorId_MapPartsMove || actorId == cActorId_MojLargeRaft) && info->mNormal.y >= 0.95f) actor->getMove(&mGroundVelocity, &mPosition);
    }
    mNormalSum.setAdd(mNormalSum, info->mNormal);
    return (info->mAttribute & 0x1F) == 6 ? 0 : v3;
}

PickupItem::PickupItem(ActorParam* param)
    : Actor(param)
{
    s32 b28;
    f32 x;
    f32 z;
    mModel = NULL;
    mShadow = NULL;
    mPullerId = 0;
    b28 = 7;
    CollisionShape* collisionShape = createCollisionShape(&b28);
    mTouchMask = 0x1300;
    mTouchShape = collisionShape;
    mOtherTouchShape = NULL;
    mTouchesGround = false;
    mIsTakeBlocked = false;
    mCanTake = false;
    unk427 = 0;
    unk428 = 0;
    mIsGroundInWater = false;
    Course course = sStageMgr->mLocation.mCourse;
    unk42A = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle ? 1 : 0;
    mNetState = 0;
    mCollisionKind = 0;
    mTakeTimer.mTime = 0;
    mTakeTimer.mDuration = 0;
    mTakeTimer.mRate = 1.0f;
    mRadius = 0.5f;
    mTouchHeight = 3.0f;
    mTouchHeightMax = 3.0f;
    mModelOffsetY = 0.0f;
    unk44C = 4;
    mVanishState = 0;
    mVanishTimer.mTime = 0;
    mVanishTimer.mDuration = 0;
    mVanishTimer.mRate = 1.0f;
    f32 x5 = param->mScale.x;
    f32 y = param->mScale.y;
    mScale.z = param->mScale.z;
    mScale.x = x5;
    mScale.y = y;
    mFallMotion.mVelocity = &mVelocity;
    mFallMotion.mActor = this;
    mFallMotion.mScale = &mScale;
    mFallMotion.mFramesLeft = 0;
    mFallMotion.mHasSound = true;
    mFallMotion.mHasFallSound = false;
    mFallMotion.mIsLarge = false;
    mFallMotion.mPlaysValley = true;
    mTouchDelegate = (ContactDelegate*)&mDefaultTouchDelegate;
    mItemNum = 0;
    mDefaultTouchDelegate.mOwner = NULL;
    copy<2>(&mDefaultTouchDelegate.mFunction, (void*)data_00694060);
    mGroundDelegate.mOwner = NULL;
    f32 x6 = data_00694064;
    (f32&)mGroundDelegate.mFunction = (f32&)data_00694060;
    (f32&)mGroundDelegate.mAdjust = x6;
    mRiseTimer.mTime = 0;
    mRiseTimer.mDuration = 0;
    mRiseTimer.mRate = 1.0f;
    mRiseTargetY = 0.0f;
    mRiseState = 0;
    f32 y2 = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mNormalSum.x = sead::Vector3f::zero.x;
    mNormalSum.y = y2;
    mNormalSum.z = z;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mGroundVelocity.x = sead::Vector3f::zero.x;
    mGroundVelocity.y = y3;
    mGroundVelocity.z = z2;
    if (unk42A != 0) mTouchMask = 0x1308;
    CollisionShape* touchShape = mTouchShape;
    s32 v2 = touchShape->mFlags | 1;
    touchShape->mFlags = v2;
    mTouchShape->mFlags = v2 | 4;
    mTouchShape->mFlags = v2 | 0x200004;
    mTouchShape->mAttribute = 7;
    CollisionShape* touchShape2 = mTouchShape;
    s32 touchHeight = bits(mTouchHeight);
    f32 x7 = mRadius * 2.0f;
    field<f32>(touchShape2, 0x58) = x7;
    field<s32>(touchShape2, 0x5C) = touchHeight;
    field<f32>(touchShape2, 0x60) = x7;
    f32 z3 = mPosition.z;
    f32 x8 = mPosition.y + (1.2f - mTouchHeight * 0.5f - 0.2f);
    touchShape2->mPosition.x = mPosition.x;
    touchShape2->mPosition.y = x8;
    touchShape2->mPosition.z = z3;
    touchShape2->update();
    unk3CC = 1;
    s32 v5 = data_00694050;
    s32 v6 = data_00694054;
    mDefaultTouchDelegate.mOwner = this;
    mDefaultTouchDelegate.mFunction = v5;
    mDefaultTouchDelegate.mAdjust = v6;
    s32 v7 = data_00694058;
    s32 v8 = data_0069405C;
    mGroundDelegate.mOwner = this;
    mGroundDelegate.mFunction = v7;
    mGroundDelegate.mAdjust = v8;
    unk44C = 3;
    mContactDelegate = (ContactDelegate*)&mGroundDelegate;
    s16 serial = mSerial;
    mCanTake = (serial >> 0x1F) + 1;
    if ((serial >> 0x1F) + 1 == 0) {
        mTakeTimer.mDuration = 0x18;
        mTakeTimer.mRate = 0.041666668f;
        mTakeTimer.mTime = 0;
    }
}

s32 func_00556CD0(PlayerMgr* a0)
{
    Event* current = sEventMgr->mCurrent;
    return current && current == a0->mStateMgr->mCatchInsectEvent ? 1 : 0;
}
