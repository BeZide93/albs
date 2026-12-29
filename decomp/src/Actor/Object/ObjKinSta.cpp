#include "Actor/Object/ObjKinSta.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/KinStaKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjKinSta_478.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Field/Course.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_006A19A4;
extern s32 data_006A19A8;
extern s32 data_006A19AC;
extern s32 data_006A19B0;
extern s32 data_006A1ADC;
extern s32 data_006A1AE0;
extern s32 data_006A1AE4;
extern s32 data_006A1AE8;
extern s32 data_006A1AEC;
extern s32 data_006A1AF0;
extern u8 data_006A1AFC[];
extern s32 data_006A1B00;
extern u8 data_006A1B04[];
extern u8 data_006F0ECC[];

void MapMgr::setKinStaFound(s32 kinSta)
{
    mCourseInfo->setKinStaFound(kinSta);
}

void CurveWalk::start(sead::Vector3f* position, sead::Vector3f* target, s32 angle, f32 speed, f32 sideDamping)
{
    f32 x;
    mPosition.x = position->x;
    mPosition.y = position->y;
    mPosition.z = position->z;
    mTarget.x = target->x;
    mTarget.y = target->y;
    mTarget.z = target->z;
    mSpeed = speed;
    mSideSpeed = speed;
    mSideDamping = sideDamping;
    makeVector(&mSideDirection, angle, 1.0f);
}

void CurveWalk::update(sead::Vector3f* outPosition, s32* outAngle)
{
    sead::Vector3f work4;
    sead::Vector3f work3;
    sead::Vector3f step2;
    sead::Vector3f work2;
    sead::Vector3f step;
    sead::Vector3f direction;
    sead::Vector3f move;
    sead::Vector3f oldPosition;
    sead::Vector3f work;
    f32 offsetX = mTarget.x - mPosition.x;
    f32 offsetZ = mTarget.z - mPosition.z;
    f32 sideSpeed = 0.0f;
    if (offsetX * offsetX + offsetZ * offsetZ < 1.0f) {
        mSideSpeed = sideSpeed;
    } else {
        sideSpeed = mSideSpeed;
    }
    mSideSpeed = sideSpeed + -sideSpeed * mSideDamping;
    oldPosition = mPosition;
    work.setMul(mSideDirection, mSideSpeed);
    step = work;
    ((sead::Vector3f*)this)->setAdd(mPosition, step);
    work2.setSub(mTarget, mPosition);
    direction = work2;
    direction.normalize();
    work3.setMul(direction, mSpeed - mSideSpeed);
    step2 = work3;
    ((sead::Vector3f*)this)->setAdd(mPosition, step2);
    work4.setSub(mPosition, oldPosition);
    move = work4;
    *outAngle = angleOf(move);
    outPosition->x = mPosition.x;
    outPosition->y = mPosition.y;
    outPosition->z = mPosition.z;
}

CurveWalk::CurveWalk()
{
    mPosition = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mTarget.z = sead::Vector3f::zero.z;
    mTarget.x = x;
    mTarget.y = y;
    f32 x2 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    mSideDirection.z = sead::Vector3f::zero.z;
    mSideDirection.x = x2;
    mSideDirection.y = y2;
    mSpeed = 0.0f;
    mSideDamping = 0.0f;
    mSideSpeed = 0.0f;
}

s32 ObjKinSta::startAction(ActionInfo* info)
{
    return getAction(info);
}

void ObjKinSta::chirp()
{
    SoundHandle handle;
    if (mKind == cKinStaKind_Water) {
        playSE2(sead::SafeString("SE_KinSta_CHIRP_IN_WATER"), NULL);
    } else if (!mChirpsReversed) {
        playSE2(sead::SafeString("SE_KinSta_CHIRP"), &handle);
    } else {
        playSE2(sead::SafeString("SE_KinSta_CHIRP_REVERSE"), NULL);
    }
    if (mModel->mIsVisible || !handle.isAttached()) {
        if (handle.isAttached()) handle.setVolume(0, 0.8f);
    } else {
        switch (mKind - 2) {
        case 0: case 1: case 3: case 4: case 5: case 6:
            handle.setVolume(0, 1.0f);
            handle.setLowPassFilterFrequency(0, -0.5f);
            break;
        case 2: default:
            break;
        }
    }
}

void ObjKinSta::onGetDemoEnd()
{
    Course course = sStageMgr->mLocation.mCourse;
    if ((u32)course <= 5 || (u32)(course - 0x16) <= 4) {
        s16 kinSta = mArgs[0];
        if (kinSta >= 1) sMapMgr->setKinStaFound(kinSta);
    }
    mIsDead = true;
}

bool ObjKinSta::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        KinStaKind kind = mKind;
        HitKind hitKind = otherAttr->mHitKind;
        if ((kind == cKinStaKind_Wall || kind == (KinStaKind)1) && (hitKind == cHitKind_Fire || hitKind == cHitKind_Ice || hitKind == cHitKind_Sword || hitKind == cHitKind_SwordBeam || hitKind == cHitKind_Arrow || hitKind == cHitKind_Hammer || hitKind == cHitKind_HookShot || hitKind == cHitKind_Boomerang || hitKind == cHitKind_Tornado || hitKind == cHitKind_ShockWave || hitKind == cHitKind_Net || hitKind == cHitKind_Bomb)) mIsHit = true;
    }
    return false;
}

void ObjKinSta::startAbsorb()
{
    AnimRequest request(7, 6, false);
    mAnimator->play(&request);
    AnimRequest request2(0, 6, false);
    mMaterialAnimator->play(&request2);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    mStateMachine.change(cState_MotherAbsorb);
}

void ObjKinSta::executeHardenHand()
{
    if (!sPlayerMgr->isPlayerState(0xAA)) mStateMachine.change(cState_Stop);
}

void ObjKinSta::enterHarden()
{
    AnimRequest animRequest(3, 0, false);
    mAnimator->play(&animRequest);
}

void ObjKinSta::executeMotherJump()
{
    s32 newEffect[2];
    s32 jumpDelay = mJumpDelay;
    if (jumpDelay != 0) {
        mJumpDelay = jumpDelay - 1;
        if (jumpDelay == 1) playSE(sead::SafeString("SE_KinSta_JUMP"), NULL);
        return;
    }
    mVelocity.y -= 0.01f;
    mPosition.setAdd(mPosition, mVelocity);
    if (mJumpFrames == 8) {
        if (!mEventPlayer.mEffects) {
            mDiveEffect.mEvent = NULL;
            mDiveEffect.mId = 0;
        } else {
            xlink::EventELink* event = mDiveEffect.mEvent;
            if (event && event->mId == mDiveEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), mEventPlayer.mEffects, "Dive");
            mDiveEffect = (*(xlink::HandleELink*)newEffect);
        }
        xlink::EventELink* event2 = mDiveEffect.mEvent;
        if (event2 && event2->mId == mDiveEffect.mId) event2->setPosition(&mPosition);
    }
    if (mJumpFrames <= 0) {
        playSE(sead::SafeString("SE_KinSta_FALL_WATER_S"), NULL);
        mStateMachine.change(cState_Erase);
    }
    mJumpFrames--;
}

void ObjKinSta::updateModel()
{
    sead::Vector3f position;
    sead::Matrix33f rotation;
    f32 x;
    touchesWater();
    ActorModel* model = mModel;
    if (model) {
        position = mPosition;
        model->mFlags |= 0x40000000;
        makeRotation(&model->mMatrix, mAngleX, mAngle, 0);
        model->mFlags |= 0x40000000;
        model->mMatrix.m[0][3] = position.x;
        model->mMatrix.m[1][3] = position.y;
        model->mMatrix.m[2][3] = position.z;
        if ((u8)mStateMachine.mState == cState_MotherWalkIn) {
            f32 walkInScale = mWalkInScale;
            u32 flags = model->mFlags;
            model->mScale.x = walkInScale;
            model->mFlags = flags | 0x40000000;
            model->mScale.y = walkInScale;
            model->mScale.z = walkInScale;
        } else {
            f32 scaleRate = mScaleRate;
            u32 flags2 = model->mFlags;
            model->mScale.x = scaleRate;
            model->mFlags = flags2 | 0x40000000;
            model->mScale.y = scaleRate;
            model->mScale.z = scaleRate;
        }
        model->updateMatrix();
        Shadow* shadow = mShadow;
        if (shadow) {
            makeRotationXYZ(&rotation, 0, mAngle, 0);
            position.y += -0.4f;
            shadow->setRotation(&rotation);
            shadow->setPosition(&position);
        }
    }
    if (!mInteractShape) return;
    updateInteractShape();
    mInteractShape->update();
}

void ObjKinSta::startJump(sead::Vector3f* target, s32 delay, s32 frames)
{
    sead::Vector3f offset;
    offset.setSub(*target, mPosition);
    mVelocity = offset;
    mVelocity.setDiv(mVelocity, (f32)frames);
    mJumpFrames = frames;
    mJumpDelay = delay;
    mVelocity.y = 0.45f;
    mStateMachine.change(cState_MotherJump);
}

void ObjKinSta::updateHitShape()
{
    s32 work[26];
    field<f32>(work, 0x18) = 0.0f;
    field<f32>(work, 0x1C) = 0.0f;
    field<f32>(work, 0x24) = 0.0f;
    field<f32>(work, 0x28) = 0.0f;
    field<f32>(work, 0x20) = -1.0f;
    field<f32>(work, 0x2C) = 1.0f;
    makeRotationZXY((sead::Matrix34f*)((s32)work + 0x30), mAngleX, mAngle, 0);
    rotateVector((sead::Vector3f*)((s32)work + 0x18), (sead::Matrix34f*)((s32)work + 0x30), (sead::Vector3f*)((s32)work + 0x18));
    rotateVector((sead::Vector3f*)((s32)work + 0x24), (sead::Matrix34f*)((s32)work + 0x30), (sead::Vector3f*)((s32)work + 0x24));
    ((sead::Vector3f*)((s32)work + 0x18))->setAdd(*(sead::Vector3f*)((s32)work + 0x18), mPosition);
    ((sead::Vector3f*)((s32)work + 0x24))->setAdd(*(sead::Vector3f*)((s32)work + 0x24), mPosition);
    f32 startY = field<f32>(work, 0x1C);
    f32 startZ = field<f32>(work, 0x20);
    f32 endX = field<f32>(work, 0x24);
    f32 endY = field<f32>(work, 0x28);
    f32 endZ = field<f32>(work, 0x2C);
    s32 points = (s32)((u8*)mHitShape + 0x58);
    field<f32>(points, 0x0) = field<f32>(work, 0x18);
    field<f32>(points, 0x4) = startY;
    field<f32>(points, 0x8) = startZ;
    field<f32>(points, 0xC) = endX;
    field<f32>(points, 0x10) = endY;
    field<f32>(points, 0x14) = endZ;
    field<f32>(points, 0x18) = 0.4f;
    CollisionShape* hitShape = mHitShape;
    ((sead::Vector3f*)work)->setAdd(*(sead::Vector3f*)((s32)work + 0x18), *(sead::Vector3f*)((s32)work + 0x24));
    copy<3>((void*)((s32)work + 0xC), work);
    ((sead::Vector3f*)work)->setDiv(*(sead::Vector3f*)((s32)work + 0xC), 2.0f);
    copy<3>(&hitShape->mPosition, work);
}

void ObjKinSta::enterGetDemo()
{
    KinStaKind kind = mKind;
    mWantsGetDemo = true;
    if (kind != cKinStaKind_Water) return;
    mModel->setVisible(false);
}

void ObjKinSta::executeWaitGetDemo()
{
    if ((s32)mStateMachine.mTimer > 0x1E) {
        mStateMachine.change(cState_GetDemo);
        playSE(sead::SafeString("SE_KinSta_GET_IN_WATER"), NULL);
    }
}

void ObjKinSta::initLandingPoint()
{
    mHasLandingPoint = false;
    mLandingPoint.x = 0.0f;
    mLandingPoint.y = 0.0f;
    mLandingPoint.z = 0.0f;
    if (mRailIndex >= 0 && mRailPointIndex >= 0) {
        sead::PtrArrayImpl* rails = sMapMgr->getRails();
        s32 railIndex = mRailIndex;
        s32 point = field<s32>(field<s32>((u32)rails->mPtrNum > (u32)railIndex ? rails->mPtrs[railIndex] : NULL, 0x28), 0x0);
        mHasLandingPoint = true;
        mLandingPoint.x = field<f32>(point, 0x18);
        mLandingPoint.y = field<f32>(point, 0x1C);
        mLandingPoint.z = field<f32>(point, 0x20);
    }
}

void ObjKinSta::enterBrokeOut()
{
    sead::Vector3f direction2;
    sead::Vector3f work2;
    sead::Vector3f direction;
    sead::Vector3f work;
    KinStaKind kind;
    f32 x;
    if (mKind == cKinStaKind_Wall) removeInteractCollider();
    playSE(sead::SafeString("SE_KinSta_APPEAR"), NULL);
    mShadow->setVisible(true);
    mModel->setVisible(true);
    if (mHasLandingPoint) {
        direction.setSub(mPosition, mLandingPoint);
        f32 offsetX = direction.x;
        f32 offsetZ = direction.z;
        if (direction.y > 0.5f) {
            f32 distance = __builtin_sqrtf(offsetX * offsetX + offsetZ * offsetZ);
            if (distance > 1.0f) {
                work.setSub(mLandingPoint, mPosition);
                f32 z2 = work.z;
                direction2.x = work.x;
                direction2.z = z2;
                direction2.y = 0.0f;
                direction2.normalize();
                work2.setMul(direction2, 0.08f + (distance - 1.0f) * 0.045f);
                f32 z3 = work2.z;
                mVelocity.x = work2.x;
                mVelocity.z = z3;
                mVelocity.y = 0.3f;
                goto L5B;
            }
        }
    }
    kind = mKind;
    if (kind == cKinStaKind_Wall) {
        makeVector(&mVelocity, mAngleX + (s32)(s32)0xC0000000, mAngle, 0.18f);
    } else {
        if (kind != (KinStaKind)1 && kind != (KinStaKind)2) goto L5B;
        mVelocity.x = 0.0f;
        mVelocity.z = 0.13f;
    }
    mVelocity.y = 0.45f;
L5B:;
    EaseOutAngle* fallAngle = mFallAngle;
    fallAngle->mStartAngle = mAngleX;
    fallAngle->mEndAngle = 0;
    fallAngle->mStep = 0.05f;
    fallAngle->mFrom = 0.0f;
    fallAngle->mTo = 1.0f;
    fallAngle->mValue = 0.0f;
    fallAngle->mProgress = 0.0f;
}

void ObjKinSta::enterSandFall()
{
    f32 x;
    mShadow->setVisible(true);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = 0.5f;
    AnimRequest animRequest(2, 6, false);
    mAnimator->play(&animRequest);
}

void ObjKinSta::executeMotherAbsorb()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        AnimRequest request(0, 6, false);
        mAnimator->play(&request);
    }
}

void ObjKinSta::executeMotherWalkIn()
{
    f32 walkInScale = mWalkInScale;
    mWalkInScale = walkInScale + (1.0f - walkInScale) * 0.06f;
    mWalk.update(&mPosition, &mAngle);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L2F;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L2F;
        }
        AnimRequest request(9, 0xA, false);
        mAnimator->play(&request);
    }
L2F:;
    if (mWalk.isAtTarget()) {
        mPosition = mWalkTarget;
        mStateMachine.change(cState_MotherWalkEnd);
    }
}

void ObjKinSta::onEventCalc(Event* event)
{
    if (mWantsGetDemo && (u8)mStateMachine.mState == cState_GetDemo && sPlayerMgr->startGetDemo(cGetItem_KinSta, (ObjPendantDelegate*)&mGetDemoDelegate)) mWantsGetDemo = false;
}

void ObjKinSta::enterBoundWait()
{

}

void ObjKinSta::enterSandBound()
{
    AnimRequest request(6, 6, false);
    mAnimator->play(&request);
    mVelocity.y = -0.02f;
    playSE(sead::SafeString("SE_KinSta_BOUND"), NULL);
    mChirpsReversed = true;
}

void ObjKinSta::executeMotherWalkEnd()
{
    approach(&mAngle, 0, 0.18f);
}

void ObjKinSta::enterHardenHand()
{
    AnimRequest animRequest(4, 0, false);
    mAnimator->play(&animRequest);
}

void ObjKinSta::enterMotherJump()
{

}

void ObjKinSta::enterWaitGetDemo()
{

}

void ObjKinSta::startAbsorbWithPlayer()
{
    AnimRequest animRequest(8, 6, false);
    mAnimator->play(&animRequest);
    AnimRequest animRequest2(1, 6, false);
    mMaterialAnimator->play(&animRequest2);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    mStateMachine.change(cState_MotherAbsorb);
}

void ObjKinSta::enterMotherAbsorb()
{

}

void ObjKinSta::enterMotherWalkIn()
{
    sead::Vector3f offset;
    f32 x;
    s32 targetAngle;
    AnimRequest request(0xA, 0xA, false);
    mAnimator->play(&request);
    mModel->setVisible(true);
    offset.setSub(mWalkTarget, mPosition);
    f32 offsetZ = offset.z;
    f32 offsetX = offset.x;
    if (offsetZ == 0.0f && offsetX == 0.0f) {
        targetAngle = 0;
    } else if (!(offsetZ >= 0.0f)) {
        if (!(offsetX >= 0.0f)) {
            if (!(offsetZ <= offsetX)) {
                targetAngle = (s32)(s32)0xC0000000 - atanTable(offsetZ / offsetX);
            } else {
                targetAngle = atanTable(offsetX / offsetZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-offsetZ >= offsetX)) {
            targetAngle = atanTable(-offsetZ / offsetX) + 0x40000000;
        } else {
            targetAngle = (s32)(s32)0x80000000 - atanTable(offsetX / -offsetZ);
        }
    } else if (!(offsetX >= 0.0f)) {
        if (!(offsetZ >= -offsetX)) {
            targetAngle = atanTable(offsetZ / -offsetX) + (s32)(s32)0xC0000000;
        } else {
            targetAngle = -atanTable(-offsetX / offsetZ);
        }
    } else if (!(offsetZ >= offsetX)) {
        targetAngle = 0x40000000 - atanTable(offsetZ / offsetX);
    } else {
        targetAngle = atanTable(offsetX / offsetZ);
    }
    mWalk.start(&mPosition, &mWalkTarget, (s32)(targetAngle < 0x40000000 ? (void*)(s32)0xAAAAAAAA : (void*)0x55555555), 0.04f, 0.0078f);
    mWalkInScale = 0.001f;
    playSE(sead::SafeString("SE_KinSta_OUT"), NULL);
}

void ObjKinSta::enterMotherWalkEnd()
{
    AnimRequest animRequest(0, 0xA, false);
    mAnimator->play(&animRequest);
}

void ObjKinSta::updateInteractShape()
{
    sead::Vector3f work2;
    sead::Vector3f sum;
    sead::Vector3f start;
    sead::Vector3f end;
    sead::Matrix34f rotation;
    sead::Vector3f work;
    f32 x;
    f32 y;
    f32 z;
    start.x = 0.0f;
    end.x = 0.0f;
    end.z = 0.8f;
    end.y = -0.3f;
    start.y = -0.3f;
    start.z = -0.8f;
    makeRotationZXY(&rotation, 0, mAngle, 0);
    rotateVector(&start, &rotation, &start);
    rotateVector(&end, &rotation, &end);
    CollisionShape* interactShape = mInteractShape;
    CollisionShapeCapsule* capsule = sead::DynamicCast<CollisionShapeCapsule>(interactShape);
    start.setAdd(start, mPosition);
    end.setAdd(end, mPosition);
    if (capsule) {
        y = start.y;
        z = start.z;
        f32 endX = end.x;
        f32 endY = end.y;
        f32 endZ = end.z;
        capsule->mStart.x = start.x;
        capsule->mStart.y = y;
        capsule->mStart.z = z;
        capsule->mEnd.x = endX;
        capsule->mEnd.y = endY;
        capsule->mEnd.z = endZ;
        capsule->mRadius = 0.15f;
        work.setAdd(start, end);
        sum = work;
        work2.setDiv(sum, 2.0f);
        capsule->mPosition = work2;
    }
}

bool ObjKinSta::onMoveContact(ContactInfo* contact)
{
    s32 isKept;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    s32 code = (u32)(contact->mAttribute & 0x7E0) >> 5;
    if (code == 0x13 || code == 0x14 || code == 0x12) {
        isKept = 0;
    } else {
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_MapFloatRoom) {
                s32 actorId2 = actor->getActorId();
                if (actorId2 != cActorId_MapFloatFloor) {
                    s32 actorId3 = actor->getActorId();
                    if (actorId3 != cActorId_MapPartsMove) {
                        s32 actorId4 = actor->getActorId();
                        if (actorId4 != cActorId_MojLiftJumpStandL) {
                            s32 actorId5 = actor->getActorId();
                            if (actorId5 != cActorId_MojLiftJumpStandCave) goto L36;
                        }
                    }
                }
            }
            actor->getMove(&mGroundMove, &mPosition);
        }
    L36:;
        mNormalSum.setAdd(mNormalSum, contact->mNormal);
        mContactNormal = contact->mNormal;
        onContact(contact);
        isKept = 1;
    }
    return isKept;
}

void ObjKinSta::calc()
{
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    updateModel();
    CollisionShape* touchShape = mTouchShape;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    touchShape->mPosition.x = mPosition.x;
    touchShape->mPosition.y = y;
    touchShape->mPosition.z = z;
    mTouchShape->update();
    updateHitShape();
    mHitShape->update();
    f32 scale = 0.29999995f * (mPosition.y - mStartHeight - 0.0f) / 3.0f + 1.0f;
    mScaleRate = scale;
    if (scale < 1.0f) {
        scale = 1.0f;
    } else if (scale > 1.3f) {
        scale = 1.3f;
    }
    mScaleRate = scale;
    if ((u16)mArgs[3] == 0) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 offsetX = mPosition.x - playerPosition->x;
        f32 offsetZ = mPosition.z - playerPosition->z;
        if (offsetX * offsetX + offsetZ * offsetZ < 30.25f) sPlayerMgr->requestLookAt(&mPosition, 1, 0.07f);
    }
}

bool ObjKinSta::onTouch(ContactInfo* contact)
{
    s32 isKept;
    KinStaKind kind = mKind;
    if (kind == cKinStaKind_Wall) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (!otherAttr || otherAttr->mHitKind != cHitKind_Body) return false;
        mIsPulledOff = true;
        isKept = 1;
    } else {
        if (kind != cKinStaKind_SandPillar) return false;
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (!actor) return false;
        s32 actorId = actor->getActorId();
        if (actorId != cActorId_ObjSandPillar) return false;
        isKept = 1;
    }
    return isKept;
}

void ObjKinSta::executeFall()
{
    if (!(mPosition.y <= mStartPosition.y) || !touchesValley()) {
        if (touchesWater()) {
            isInWater();
            mStateMachine.change(cState_Stop);
        }
    } else {
        mStateMachine.change(cState_Erase);
    }
}

void ObjKinSta::executeStop()
{
    KinStaKind kind = mKind;
    mIsHit = false;
    if (kind == cKinStaKind_Wall) {
        if (sPlayerMgr->isPlayerState(0xAA)) {
            mStateMachine.change(cState_HardenHand);
            return;
        }
        if (!sPlayerMgr->isPlayerScaled() && mIsPulledOff) {
            mStateMachine.change(cState_BrokeOut);
            return;
        }
        mIsPulledOff = false;
        checkHitInRoom(mTouchShape, (ContactDelegate*)&mTouchDelegate, 0x4000, NULL, NULL);
        checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1600, NULL, NULL);
        if (!mIsHit) goto L57;
    } else {
        if (kind == cKinStaKind_SandPillar) {
            if (collideWithGround() == 0) goto L57;
            mStateMachine.change(cState_SandFall);
            goto L57;
        }
        if (kind != (KinStaKind)1) goto L57;
        checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1600, NULL, NULL);
        if (!mIsHit) goto L57;
    }
    mStateMachine.change(cState_Harden);
L57:;
    chirp();
}

void ObjKinSta::executeWait()
{
    s32 playerState = sPlayerMgr->getPlayerState();
    if (playerState == 0x4D || playerState == 0x4E || playerState == 0x51 || !checkHitInRoom(mTouchShape, (ContactDelegate*)&mTouchDelegate, 0x100, NULL, NULL)) {
        chirp();
        return;
    }
    mStateMachine.change(cState_GetDemo);
    playSE(sead::SafeString("SE_KinSta_GET"), NULL);
}

ObjKinSta::ObjKinSta(ActorParam* param)
    : InteractActor(param)
{
    s32 y;
    s32 v = data_006A19A4;
    mListenerDelegate.mFunction[1] = data_006A19A8;
    mListenerDelegate.mListener = &((ObjKinSta_478&)*this);
    mListenerDelegate.mFunction[0] = v;
    mStateMachine.mOwner = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mAngleX = 0;
    mTimer.mTime = 0;
    mWantsGetDemo = false;
    mTouchShape = NULL;
    mHitShape = NULL;
    mTouchDelegate.mOwner = NULL;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_006A1AFC);
    mHitDelegate.mOwner = NULL;
    s32 v3 = (s32&)data_006A1AFC;
    s32 v2 = data_006A1B00;
    mHitDelegate.mFunction[0] = v3;
    mHitDelegate.mFunction[1] = v2;
    s32 v5 = data_006A19AC;
    s32 v4 = data_006A19B0;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v5;
    mMoveDelegate.mFunction[1] = v4;
    mGetDemoDelegate.mOwner = NULL;
    copy<2>((void*)mGetDemoDelegate.mFunction, (void*)data_006A1B04);
    mIsPulledOff = false;
    mFallAngle = NULL;
    mModel = NULL;
    mShadow = NULL;
    mNormalSum = *&sead::Vector3f::zero;
    mGroundMove = *&sead::Vector3f::zero;
    mContactNormal = *&sead::Vector3f::zero;
    mKind = cKinStaKind_Wall;
    mIsHit = false;
    mChirpsReversed = false;
    mScaleRate = 1.0f;
    mStartHeight = mPosition.y;
    mWalkTarget = *&sead::Vector3f::zero;
    s32 x = bits(sead::Vector3f::zero.x);
    y = bits(sead::Vector3f::zero.y);
    unk588 = bits(sead::Vector3f::zero.z);
    unk580 = x;
    unk584 = y;
    unk58C = 0.0f;
    mJumpFrames = 0;
    mJumpDelay = 0;
    mWalkInScale = 0.0f;
    mDiveEffect.mEvent = NULL;
    mKind = (KinStaKind)(u16)param->mArgs[1];
    Shadow* shadow = createShadow(0);
    mShadow = shadow;
    shadow->setVisible(false);
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    if (mKind == cKinStaKind_Water) {
        mModel = createModel(1, 1, 0, true, 0, 0);
        Animator* animator = createAnimator(1, true);
        mAnimator = animator;
        animator->loadResource_00169688(0, sObjKinStaWaterAnimNames[0], mProfile->mModelResources[1]);
        mAnimator->bind(0, mModel);
        mAnimator->createBuffers(-1, -1, NULL);
        AnimRequest animRequest(0, 0xA, false);
        mAnimator->play(&animRequest);
        Animator* p = new Animator(1, sEmptyString, 1);
        mMaterialAnimator = p;
        (p)->loadResource(0, sObjKinStaWaterMaterialAnimNames[0], mProfile->mModelResources[1]);
        mMaterialAnimator->createBuffers(-1, -1, NULL);
        AnimRequest animRequest2(0, 0xA, false);
        mMaterialAnimator->play(&animRequest2);
        mMaterialAnimator->mTracks->mSpeed = 1.0f;
    } else {
        mModel = createModel(1, 0, 0, true, 0, 0);
        mAnimator = createAnimator(0xB, true);
        for (s32 i = 0; i < 0xB; i++) {
            mAnimator->loadResource_00169688(i, sObjKinStaAnimNames[i], mProfile->mModelResources[0]);
            mAnimator->bind(i, mModel);
        }
        mAnimator->createBuffers(-1, -1, NULL);
        AnimRequest animRequest3(0, 0xA, false);
        mAnimator->play(&animRequest3);
        mMaterialAnimator = new Animator(2, sEmptyString, 1);
        for (s32 j = 0; j < 2; j++) {
            mMaterialAnimator->loadResource(j, sObjKinStaMaterialAnimNames[j], mProfile->mModelResources[0]);
        }
        mMaterialAnimator->createBuffers(-1, -1, NULL);
        AnimRequest animRequest4(0, 0xA, false);
        mMaterialAnimator->play(&animRequest4);
        mMaterialAnimator->mTracks->mSpeed = 0.0f;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0x12;
    mStateMachine.initialize(this, 18);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjKinSta::enterFall, &ObjKinSta::executeFall, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjKinSta::enterStop, &ObjKinSta::executeStop, NULL);
    mStateMachine.registerState(cState_BrokeOut, "cState_BrokeOut", &ObjKinSta::enterBrokeOut, &ObjKinSta::executeBrokeOut, NULL);
    mStateMachine.registerState(cState_SandFall, "cState_SandFall", &ObjKinSta::enterSandFall, &ObjKinSta::executeSandFall, NULL);
    mStateMachine.registerState(cState_Bound, "cState_Bound", &ObjKinSta::enterBound, &ObjKinSta::executeBound, NULL);
    mStateMachine.registerState(cState_Harden, "cState_Harden", &ObjKinSta::enterHarden, &ObjKinSta::executeHarden, NULL);
    mStateMachine.registerState(cState_HardenHand, "cState_HardenHand", &ObjKinSta::enterHardenHand, &ObjKinSta::executeHardenHand, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjKinSta::enterWait, &ObjKinSta::executeWait, NULL);
    mStateMachine.registerState(cState_Water, "cState_Water", &ObjKinSta::enterWater, &ObjKinSta::executeWater, NULL);
    mStateMachine.registerState(cState_GetDemo, "cState_GetDemo", &ObjKinSta::enterGetDemo, &ObjKinSta::executeGetDemo, NULL);
    mStateMachine.registerState(cState_WaitGetDemo, "cState_WaitGetDemo", &ObjKinSta::enterWaitGetDemo, &ObjKinSta::executeWaitGetDemo, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjKinSta::enterErase, &ObjKinSta::executeErase, NULL);
    mStateMachine.registerState(cState_BoundWait, "cState_BoundWait", &ObjKinSta::enterBoundWait, &ObjKinSta::executeBoundWait, NULL);
    mStateMachine.registerState(cState_SandBound, "cState_SandBound", &ObjKinSta::enterSandBound, &ObjKinSta::executeSandBound, NULL);
    mStateMachine.registerState(cState_MotherWalkIn, "cState_MotherWalkIn", &ObjKinSta::enterMotherWalkIn, &ObjKinSta::executeMotherWalkIn, NULL);
    mStateMachine.registerState(cState_MotherWalkEnd, "cState_MotherWalkEnd", &ObjKinSta::enterMotherWalkEnd, &ObjKinSta::executeMotherWalkEnd, NULL);
    mStateMachine.registerState(cState_MotherJump, "cState_MotherJump", &ObjKinSta::enterMotherJump, &ObjKinSta::executeMotherJump, NULL);
    mStateMachine.registerState(cState_MotherAbsorb, "cState_MotherAbsorb", &ObjKinSta::enterMotherAbsorb, &ObjKinSta::executeMotherAbsorb, NULL);
    CollisionShape* collisionShape = createShape(0);
    CollisionShapeSphere* collisionShapeSphere = sead::DynamicCast<CollisionShapeSphere>(collisionShape);
    mTouchShape = collisionShapeSphere;
    collisionShapeSphere->mAttribute = 0x244;
    CollisionShape* touchShape = mTouchShape;
    touchShape->mPosition = mPosition;
    mTouchShape->update();
    s32 v46 = data_006A1ADC;
    s32 v47 = data_006A1AE0;
    mTouchDelegate.mOwner = this;
    mTouchDelegate.mFunction[0] = v46;
    mTouchDelegate.mFunction[1] = v47;
    s16 args = param->mArgs[3];
    if (args == 0) {
        if (mKind == cKinStaKind_Water) {
            mStateMachine.change(cState_Water);
            goto L36D;
        }
    } else {
        if (args == 1) {
            mWalkTarget = param->mScale;
            mStateMachine.change(cState_MotherWalkIn);
            goto L36D;
        }
        if (args == 2) {
            mStateMachine.change(cState_MotherWalkEnd);
            goto L36D;
        }
    }
    mStateMachine.change(cState_Stop);
L36D:;
    void* p3 = operator new(0x74);
    if (p3) {
        s32 x106 = bits(sead::Vector3f::zero.x);
        s32 y2 = bits(sead::Vector3f::zero.y);
        field<s32>(p3, 0x60) = bits(sead::Vector3f::zero.z);
        field<s32>(p3, 0x58) = x106;
        field<s32>(p3, 0x5C) = y2;
        copy<3>((u8*)p3 + 0x64, (void*)&sead::Vector3f::ex);
        field<f32>(p3, 0x70) = 0.0f;
        field<s32>(p3, 0x0) = (s32)data_006F0F64;
        field<f32>(p3, 0x4) = 0.0f;
        field<f32>(p3, 0x8) = 0.0f;
        field<f32>(p3, 0xC) = 0.0f;
        field<f32>(p3, 0x10) = 0.0f;
        field<f32>(p3, 0x14) = 0.0f;
        field<f32>(p3, 0x18) = 0.0f;
        field<f32>(p3, 0x1C) = 0.0f;
        field<f32>(p3, 0x20) = 0.0f;
        field<f32>(p3, 0x24) = 0.0f;
        field<u16>(p3, 0x28) = 0;
        field<s32>(p3, 0x2C) = 0;
        field<u8>(p3, 0x30) = 0;
        field<f32>(p3, 0x34) = 3.40282347e38f;
        field<f32>(p3, 0x38) = 3.40282347e38f;
        field<f32>(p3, 0x3C) = 3.40282347e38f;
        field<f32>(p3, 0x40) = -3.40282347e38f;
        field<f32>(p3, 0x44) = -3.40282347e38f;
        field<f32>(p3, 0x48) = -3.40282347e38f;
        field<s32>(p3, 0x4C) = 0;
        field<s32>(p3, 0x50) = 0;
        field<u16>(p3, 0x54) = 9;
        field<s32>(p3, 0x0) = (s32)data_006F0ECC;
    }
    mHitShape = (CollisionShape*)p3;
    field<u16>(p3, 0x28) = 0xE0;
    mHitShape->mAttribute = 0xE4;
    updateHitShape();
    mHitShape->update();
    s32 v61 = data_006A1AE4;
    s32 v62 = data_006A1AE8;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v61;
    mHitDelegate.mFunction[1] = v62;
    mAngleX = param->mAngleX;
    if (mKind == cKinStaKind_Wall && (u16)param->mArgs[3] != 1) {
        createInteractShape(1);
        registerInteractCollider();
    }
    initLandingPoint();
    KinStaKind kind = mKind;
    if (kind == cKinStaKind_SandPillar) {
        mPosition.y += -1.0f;
    } else if (kind == cKinStaKind_Water) {
        mPosition.y += -1.8f;
    }
    updateModel();
    registerEventReceiver();
    void* p4 = operator new(0x1C);
    if (p4) {
        field<f32>(p4, 0x8) = 0.05f;
        field<f32>(p4, 0x0) = 0.0f;
        field<f32>(p4, 0x4) = 1.0f;
        field<f32>(p4, 0xC) = 0.0f;
        field<f32>(p4, 0x10) = 0.0f;
        field<s32>(p4, 0x14) = 0;
        field<s32>(p4, 0x18) = 0;
    }
    mFallAngle = (EaseOutAngle*)p4;
    if ((u16)param->mArgs[3] == 0) {
        Course course = sStageMgr->mLocation.mCourse;
        if (((u32)course <= 5 || (u32)(course - 0x16) <= 4) && sMapMgr->isKinStaFound(mArgs[0])) mIsDead = true;
    }
    KinStaKind kind2 = mKind;
    if (kind2 == (KinStaKind)3 || kind2 == (KinStaKind)6 || kind2 == (KinStaKind)7 || kind2 == (KinStaKind)2 || kind2 == (KinStaKind)8) mModel->setVisible(false);
    Actor* actor = sActorMgr->mTable.findById(param->mParentId);
    if (actor && sead::IsDerivedFrom<NpcShopManKinSta>(actor)) mFlags |= 2;
    s32 v77 = data_006A1AEC;
    s32 v78 = data_006A1AF0;
    mGetDemoDelegate.mOwner = this;
    mGetDemoDelegate.mFunction[0] = v77;
    mGetDemoDelegate.mFunction[1] = v78;
}

ObjKinSta::~ObjKinSta()
{

}

bool MapMgr::isKinStaFound(s32 kinSta)
{
    return mCourseInfo->isKinStaFound(kinSta);
}

s32 PlayerMgr::getPlayerState()
{
    return mStateMgr->mState;
}

bool CurveWalk::isAtTarget()
{
    sead::Vector3f vector;
    f32 x;
    vector.setSub(mTarget, mPosition);
    f32 x5 = vector.x;
    f32 z = vector.z;
    return __builtin_sqrtf(x5 * x5 + z * z) <= 0.05f ? 1 : 0;
}

s32 ObjKinSta::getAction(ActionInfo* info)
{
    sead::Vector3f playerOffset;
    s32 action;
    if (mKind != cKinStaKind_Wall) {
        action = 0;
    } else {
        playerOffset.setSub(mPosition, *sPlayerMgr->mPlayerPosition);
        action = 0x1B;
    }
    return action;
}
