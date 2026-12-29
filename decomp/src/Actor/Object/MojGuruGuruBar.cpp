#include "Actor/Object/MojGuruGuruBar.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyStalfos.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojGuruGuruBarContactDelegate.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Math/Angle.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void MojGuruGuruBar::postCalc(s32 result)
{
    if (result == 0 && (sPlayerMgr->isChangingRoom() || sPlayerMgr->isChangingRoomNextStage() || sPlayerMgr->isChangingRoomNext()) && (s32)mStateMachine.mTimer > 1 && !mIsFireFaded) {
        mIsFireFaded = true;
        for (s32 i = 0; mFireNum > i; i++) {
            xlink::HandleELink* handleELink = &mFireEffects[safeIndex(i, 0xC)];
            xlink::EventELink* event = handleELink->mEvent;
            if (event && event->mId == handleELink->mId) {
                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                event->mFlags = event->mFlags & ~4 | 8;
            }
        }
    }
    Actor::postCalc(result);
}

void MojGuruGuruBar::updateTransform()
{
    sead::Vector3f fireOffset;
    sead::Vector3f eventPosition;
    sead::Vector3f firePosition;
    f32 x;
    s32 turn = degToAngle(mSpeedEase->mValue * 0.4f * ((f32)mSpeed * 0.5f));
    if (!mIsFrozen) {
        s32 barAngle = mBarAngle;
        mBarAngle = !mTurnsLeft ? barAngle - turn : turn + barAngle;
    }
    mAngle = mBarAngle;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    updateShape();
    mShape->update();
    for (s32 i = 0; mFireNum > i; i++) {
        fireOffset.x = 0.0f;
        fireOffset.y = 0.0f;
        fireOffset.z = 1.6f + (f32)((i << 1) - 1) * 0.52f;
        rotateY(&fireOffset, mBarAngle);
        firePosition.setAdd(mPosition, fireOffset);
        eventPosition = firePosition;
        xlink::HandleELink* handleELink = &mFireEffects[safeIndex(i, 0xC)];
        xlink::EventELink* event = handleELink->mEvent;
        if (event && event->mId == handleELink->mId) event->setPosition(&eventPosition);
    }
    CollisionShapeOrientedBox* baseShape = mBaseShape;
    baseShape->mPosition = mPosition;
    mBaseShape->update();
}

void MojGuruGuruBar::enterMove()
{
    RateEase* speedEase = mSpeedEase;
    speedEase->mValue = speedEase->mStart;
    speedEase->mRate = 0.0f;
}

void MojGuruGuruBar::enterStop()
{

}

void MojGuruGuruBar::initSpeed()
{
    void* newEase = operator new(0x1C);
    if (newEase) {
        field<f32>(newEase, 0x8) = 0.04f;
        field<f32>(newEase, 0x0) = 0.0f;
        field<f32>(newEase, 0x4) = 1.0f;
        field<f32>(newEase, 0xC) = 0.0f;
        field<f32>(newEase, 0x10) = 0.0f;
        field<s32>(newEase, 0x14) = 0;
        field<s32>(newEase, 0x18) = 0;
    }
    mSpeedEase = (RateEase*)newEase;
    if (!mHasFlag || isFlagOn(0)) {
        mStateMachine.change(cState_Move);
        return;
    }
    RateEase* speedEase = mSpeedEase;
    speedEase->mValue = speedEase->mEnd;
    speedEase->mRate = 1.0f;
    if (!mHasStopTimer) {
        mStateMachine.change(cState_Stop);
        return;
    }
    mStateMachine.change(cState_TimerStop);
    s32 stopFrames = mStopFrames;
    mStopTimer.mDuration = stopFrames;
    if (stopFrames == 0) {
        mStopTimer.mRate = 0.0f;
    } else {
        mStopTimer.mRate = 1.0f / (f32)(u32)stopFrames;
    }
    mStopTimer.mTime = 0;
}

void MojGuruGuruBar::executeTimerStop()
{
    RateEase* speedEase = mSpeedEase;
    speedEase->mValue = stepEaseOut(&speedEase->mRate, speedEase->mEnd, speedEase->mStart, speedEase->mStep);
    if (mStopTimer.mDuration <= mStopTimer.mTime && isFlagOn(0)) mStateMachine.change(cState_Move);
}

void MojGuruGuruBar::updateShape()
{
    sead::Vector3f center2;
    sead::Vector3f endSum;
    sead::Vector3f innerEnd;
    sead::Vector3f outerEnd;
    sead::Vector3f origin;
    sead::Vector3f center;
    f32 y;
    s32 angle = mAngle;
    f32 length = (f32)(mFireNum - 1) * 0.52f * 2.0f;
    if (length < 0.1f) length = 0.1f;
    makeVector(&innerEnd, angle, 1.08f);
    innerEnd.y = 0.0f;
    makeVector(&outerEnd, mAngle, 1.08f + length);
    outerEnd.y = 0.0f;
    y = mPosition.y;
    f32 z = mPosition.z;
    origin.x = mPosition.x;
    origin.y = y;
    origin.z = z;
    origin.y = y + 0.52f;
    innerEnd.setAdd(innerEnd, origin);
    outerEnd.setAdd(outerEnd, origin);
    s32 x18 = bits(innerEnd.x);
    f32 y2 = outerEnd.y;
    f32 z2 = outerEnd.z;
    sead::Vector3f* capsuleStart = &mShape->mStart;
    f32 y3 = innerEnd.y;
    f32 z3 = innerEnd.z;
    capsuleStart->x = outerEnd.x;
    capsuleStart->y = y2;
    capsuleStart->z = z2;
    field<s32>(capsuleStart, 0xC) = x18;
    field<f32>(capsuleStart, 0x10) = y3;
    field<f32>(capsuleStart, 0x14) = z3;
    field<f32>(capsuleStart, 0x18) = 0.52f;
    CollisionShapeCapsule* shape = mShape;
    center.setAdd(outerEnd, innerEnd);
    endSum = center;
    center2.setDiv(endSum, 2.0f);
    shape->mPosition = center2;
}

void MojGuruGuruBar::enterTimerStop()
{

}

void MojGuruGuruBar::checkHits()
{
    f32 newRate;
    mHitInfo->clear();
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1F20, NULL, NULL);
    HitInfo* hitInfo = mHitInfo;
    s32 isBlown = 0;
    if (hitInfo->mKindMask != 0) {
        HitKind kind = hitInfo->mKind;
        if (kind == cHitKind_Tornado) {
            isBlown = 1;
        } else if (kind == cHitKind_Ice) {
            setModelFrozen(mModel);
            mIsFrozen = true;
            mFreezeTimer.mDuration = 0xB4;
            mFreezeTimer.mRate = 0.0055555557f;
            mFreezeTimer.mTime = 0;
            mCollider->mIsEnabled = false;
        }
    }
    f32 minRate = 0.0f;
    if (!mIsFrozen) {
        f32 fireRate = mFireRate;
        if (isBlown == 0) {
            newRate = fireRate + 0.05f;
            if (newRate < minRate) goto L28;
            if (!(newRate > 1.0f)) goto L48;
        } else {
            newRate = fireRate - 0.05f;
            minRate = 0.3f;
            if (newRate < minRate) goto L28;
            if (!(newRate > 1.0f)) goto L48;
        }
    } else {
        newRate = mFireRate - 0.05f;
        if (newRate < minRate) goto L28;
        if (!(newRate > 1.0f)) goto L48;
    }
    newRate = 1.0f;
    goto L48;
L28:;
    newRate = minRate;
L48:;
    mFireRate = newRate;
    s32 i = 0;
    if (mFireNum <= 0) return;
    do {
        xlink::HandleELink* handleELink = &mFireEffects[safeIndex(i, 0xC)];
        f32 fireRate2 = mFireRate;
        xlink::EventELink* event = handleELink->mEvent;
        if (event && event->mId == handleELink->mId) {
            event->mColor[3] = fireRate2;
            event->mFlags |= 32;
        }
        i++;
    } while (mFireNum > i);
}

void xlink::HandleELink::construct()
{
    mEvent = NULL;
}

void MojGuruGuruBar::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 stateTimer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = stateTimer;
    if (events) events->update(true, (f32)(u32)stateTimer);
    checkHits();
    if (mIsFrozen) {
        u32 time = mFreezeTimer.mTime;
        u32 duration = mFreezeTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mFreezeTimer.mTime = time;
        }
        s32 framesLeft = duration - time;
        if (framesLeft < 0x28) {
            s32 barAngle = mBarAngle;
            mBarAngle = (framesLeft & 4) != 0 ? barAngle + 0x4000000 : barAngle + (s32)(s32)0xFC000000;
        }
        if (mFreezeTimer.mTime >= mFreezeTimer.mDuration) {
            mIsFrozen = false;
            resetModelFrozen(mModel);
            mCollider->mIsEnabled = true;
        }
    }
    updateTransform();
    u32 time2 = mTimer.mTime;
    if (time2 < mTimer.mDuration) mTimer.mTime = (s32)time2 + 1;
    u32 time3 = mStopTimer.mTime;
    if (time3 < mStopTimer.mDuration) mStopTimer.mTime = (s32)time3 + 1;
    playSE2(sead::SafeString("SE_GuruGuruBar_BURNING"), NULL);
}

// What the flames burn: the player and its shadow, Gibdos, and two layers of collision.
bool MojGuruGuruBar::filterFireContact(ContactInfo* contact)
{
    s32 actorId;
    s32 isBurned = (s32)sActorMgr->mTable.findById(contact->mOtherId);
    Actor* actor = (Actor*)isBurned;
    if (actor) {
        HitAttr* queryAttr = contact->mQueryAttr;
        if (queryAttr) {
            s32 layer = (u8)queryAttr->mLayer;
            if (layer == 3 || layer == 0xC) goto L25;
        }
        actorId = actor->getActorId();
        if (actorId != cActorId_EnemyGibdo) {
            s32 actorId2 = actor->getActorId();
            if (actorId2 != cActorId_EnemyShadowLink) {
                s32 actorId3 = actor->getActorId();
                if (actorId3 != cActorId_PlayerObject) {
                    isBurned = 0;
                    return isBurned;
                }
            }
        }
    L25:;
        isBurned = 1;
    }
    return isBurned;
}

void MojGuruGuruBar::executeMove()
{
    RateEase* speedEase = mSpeedEase;
    speedEase->mValue = stepEaseOut(&speedEase->mRate, speedEase->mStart, speedEase->mEnd, speedEase->mStep);
    if (mHasFlag && !isFlagOn(0)) {
        if (!mHasStopTimer) {
            mStateMachine.change(cState_Stop);
        } else {
            mStateMachine.change(cState_TimerStop);
            s32 stopFrames = mStopFrames;
            mStopTimer.mDuration = stopFrames;
            if (stopFrames == 0) {
                mStopTimer.mRate = 0.0f;
            } else {
                mStopTimer.mRate = 1.0f / (f32)(u32)stopFrames;
            }
            mStopTimer.mTime = 0;
        }
        RateEase* speedEase2 = mSpeedEase;
        speedEase2->mValue = speedEase2->mEnd;
        speedEase2->mRate = 0.0f;
    }
}

void MojGuruGuruBar::executeStop()
{
    RateEase* speedEase = mSpeedEase;
    speedEase->mValue = stepEaseOut(&speedEase->mRate, speedEase->mEnd, speedEase->mStart, speedEase->mStep);
    if (isFlagOn(0)) mStateMachine.change(cState_Move);
}

static void makeIdentity(sead::Matrix33f* out)
{
    out->m[0][0] = 1.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 1.0f;
    out->m[1][2] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f;
}

MojGuruGuruBar::MojGuruGuruBar(ActorParam* param)
    : Actor(param),
      unk440(NULL, NULL),
      mHitInfo(NULL),
      mBaseShape(NULL),
      mSpeedEase(NULL),
      mFreezeTimer(0xFFFF),
      mIsFrozen(false),
      mIsFireFaded(false)
{

    mHitInfo = new HitInfo();
    mModel = createModel(1, 0, 0, true, 0, 0);
    mTurnsLeft = param->mArgs[0] != 0;
    mFireNum = param->mArgs[1];
    mSpeed = param->mArgs[2];
    mStopFrames = param->mArgs[3];
    mHasStopTimer = mStopFrames != 0;
    mHasFlag = param->mFlagNums[0] != 0;
    mBarAngle = mAngle;

    mStateMachine.initialize(this, 3);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.registerState(cState_Stop, "cState_Stop", &MojGuruGuruBar::enterStop, &MojGuruGuruBar::executeStop, NULL);
    mStateMachine.registerState(cState_TimerStop, "cState_TimerStop", &MojGuruGuruBar::enterTimerStop, &MojGuruGuruBar::executeTimerStop, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &MojGuruGuruBar::enterMove, &MojGuruGuruBar::executeMove, NULL);
    initSpeed();

    Course course = sStageMgr->mLocation.mCourse;
    bool isCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle;
    mFireRate = 1.0f;
    unk580 = 1.0f;

    // The bar of fire.
    mCollider = new Collider();
    mFireDelegate = new MojGuruGuruBarContactDelegate();
    mShape = sead::DynamicCast<CollisionShapeCapsule>(createShape(0));
    mShape->mAttribute = 0x1A0;
    mShape->mFlags |= 0x8000;
    mFireDelegate->mOwner = this;
    (bool (MojGuruGuruBar::*&)(ContactInfo*))mFireDelegate->mFunction = &MojGuruGuruBar::filterFireContact;
    mShape->update();
    s32 ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)mFireDelegate, 0xFFFF);
    if (isCrossBattle) mCollider->mAttr.mDamage = 2;

    // The block in the middle.
    s32 type = cCollisionShapeType_Box;
    mBaseShape = (CollisionShapeOrientedBox*)createCollisionShape(&type);
    makeIdentity(&mBaseShape->mRotation);
    mBaseShape->mSize.x = 1.0f;
    mBaseShape->mSize.y = 1.5f;
    mBaseShape->mSize.z = 1.0f;
    mBaseShape->mPosition = mPosition;
    mBaseShape->mAttribute = 0xE3;
    mBaseShape->mFlags |= 0x80;
    mBaseShape->update();
    mCollisionBody.mShape = mBaseShape;
    s32 bodyOwnerId = mId;
    mCollisionBody.setOwner(&bodyOwnerId);
    mCollisionBody.mRoom = mRoom;
    sCollisionMgr->addBody(&mCollisionBody, 0);
    mHitDelegate = MojGuruGuruBarContactDelegate(this, &MojGuruGuruBar::onHit);

    mModel->mBoundRadius = mFireNum + 1.0f;
    EventPlayerArg arg(Actor::getEventPlayerName()->cstr(), this);
    createEventPlayerFromArg(&arg, NULL);
    for (s32 i = 0; i < mFireNum; i++) {
        xlink::HandleELink* handle = &mFireEffects[safeIndex(i, 12)];
        if (mEventPlayer.mEffects == NULL) {
            handle->mEvent = NULL;
            handle->mId = 0;
        } else {
            if (handle->mEvent != NULL && handle->mEvent->mId == handle->mId) handle->mEvent->fade();
            xlink::HandleELink effect;
            xlink::UserInstanceELink::searchAndEmit(&effect, mEventPlayer.mEffects, "ObjFire");
            *handle = effect;
        }
    }
    updateTransform();
}

MojGuruGuruBar::~MojGuruGuruBar()
{

}
