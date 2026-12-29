#include "Actor/Object/MojBeamos.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojSwitchHit.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Angle.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069C8D0[];
extern u8 data_0069C8D8[];
extern u8 data_0069C8E0[];

// The cooldown starts anew each time, so that a beam that stays on it toggles it only once.
void MojSwitchHit::hitByBeam(bool playsSound)
{
    toggle(playsSound);
    mHitCooldown.mDuration = 0xF;
    mHitCooldown.mRate = 0.06666667f;
    mHitCooldown.mTime = 0;
}

void MojSwitchColor::hitByBeam(bool playsSound)
{
    toggle(playsSound);
    mTimer.mDuration = 0xF;
    mTimer.mRate = 0.06666667f;
    mTimer.mTime = 0;
}

bool MojBeamos::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (!otherAttr || mHitCooldown.mDuration > mHitCooldown.mTime) return false;
    HitKind hitKind = otherAttr->mHitKind;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (hitKind == cHitKind_Sword) {
        if (sPlayerMgr2->isBracingSword()) {
            CollisionShape* bodyShape2 = mBodyShape;
            bodyShape2->mFlags |= 16;
            return false;
        }
        sPlayerMgr->startSwordRecoil(&mPosition, false, 0.2f);
        CollisionShape* bodyShape = mBodyShape;
        bodyShape->mFlags &= ~16;
    } else if (hitKind == cHitKind_Hammer) {
        sPlayerMgr2->startHammerRecoil(&mPosition, 0.2f);
    } else if (hitKind == cHitKind_Net) {
        sPlayerMgr2->startNetRecoil(&mPosition, 0.2f);
    } else if (hitKind == cHitKind_Ice) {
        mBeamCollider->mIsEnabled = false;
        mBeamModel->mAlpha = 0.0f;
        xlink::EventELink* event = mBeamEffect.mEvent;
        if (event && event->mId == mBeamEffect.mId) {
            event->mFlags = event->mFlags & ~0x44 | 8;
            event->killEmitterSet();
        }
        xlink::EventELink* event2 = mLaunchEffect.mEvent;
        if (event2 && event2->mId == mLaunchEffect.mId) {
            event2->mFlags = event2->mFlags & ~0x44 | 8;
            event2->killEmitterSet();
        }
        xlink::EventELink* event3 = mFlashEffect.mEvent;
        if (event3 && event3->mId == mFlashEffect.mId) {
            event3->mFlags = event3->mFlags & ~0x44 | 8;
            event3->killEmitterSet();
        }
        mStateMachine.change(cState_Freeze);
    }
    mHitCooldown.mDuration = 0x1E;
    mHitCooldown.mRate = 0.033333335f;
    mHitCooldown.mTime = 0;
    return true;
}

void MojBeamos::executeReady()
{
    s32 effect[2];
    if (!mFlashEffect.isAlive() && !mLaunchEffect.isAlive()) {
        if (!mEventPlayer.mEffects) {
            mLaunchEffect.mEvent = NULL;
            mLaunchEffect.mId = 0;
        } else {
            xlink::EventELink* event = mLaunchEffect.mEvent;
            if (event && event->mId == mLaunchEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Launch");
            mLaunchEffect = (*(xlink::HandleELink*)effect);
        }
    }
    u32 timer = mStateMachine.mTimer;
    if ((u16)mArgs[0] == 1) {
        if ((s32)timer <= 0xB4) return;
    } else if ((s32)timer <= 0x1E) {
        return;
    }
    mStateMachine.change(cState_Shoot);
}

void MojBeamos::executeShoot()
{
    s32 effectJoint = mEffectJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[effectJoint];
    mBeamStart.x = matrix34f->m[0][3];
    mBeamStart.y = matrix34f->m[1][3];
    mBeamStart.z = matrix34f->m[2][3];
    s32 sMojBeamosBeamAngle2 = sMojBeamosBeamAngle;
    mBeamAngleX = sMojBeamosBeamAngle2 + 0x40000000;
    u32 time = mFadeTimer.mTime;
    if (time < mFadeTimer.mDuration) {
        mFadeTimer.mTime = (s32)time + 1;
        u32 duration = mFadeTimer.mDuration;
        f32 alpha = ((s32)duration == 0 || (s32)((s32)time + 1) == 0 ? 0.0f : (duration <= (s32)time + 1 ? 1.0f : (f32)(u32)((s32)time + 1) * mFadeTimer.mRate)) + mFadeStartAlpha;
        ActorModel* beamModel = mBeamModel;
        if (alpha >= 1.0f) {
            beamModel->mAlpha = 1.0f;
        } else {
            beamModel->mAlpha = alpha;
        }
    }
    f32* p = &sSinCosTable[((u32)sMojBeamosBeamAngle2 >> 0x18) * 4];
    mBeamAngleSin = *p + p[1] * ((f32)(u32)(sMojBeamosBeamAngle2 & 0xFFFFFF) * 5.9604645e-8f);
    mBeamLength = 20.0f;
    s32 step = degToAngle(1.0f);
    bool isReversed = mIsTurnReversed;
    s32 headAngle = mHeadAngle;
    mHeadAngle = isReversed ? headAngle - step : headAngle + step;
    s32 beamAngleY = mBeamAngleY;
    mBeamAngleY = isReversed ? beamAngleY - step : step + beamAngleY;
    u32 time2 = mTurnTimer.mTime;
    if (mTurnTimer.mDuration > time2) {
        mTurnTimer.mTime = (s32)time2 + 1;
    } else {
        bool isDone = isTurnDone();
        if (isDone) {
            mTurnTimer.mDuration = 0x3C;
            mTurnTimer.mRate = 0.016666668f;
            mTurnTimer.mTime = 0;
            xlink::EventELink* event = mBeamEffect.mEvent;
            if (event && event->mId == mBeamEffect.mId) {
                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                event->mFlags = event->mFlags & ~4 | 8;
            }
            xlink::EventELink* event2 = mLaunchEffect.mEvent;
            if (event2 && event2->mId == mLaunchEffect.mId) {
                nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
                if (emitterSet2 && event2->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
                event2->mFlags = event2->mFlags & ~4 | 8;
            }
            mBeamAngleY = mAngle;
            mHeadAngle = 0;
            mStateMachine.change(cState_ShiftStay);
            mIsTurnUnfinished = false;
        }
    }
    playSE2(sead::SafeString("SE_Beamos_BEAM"), NULL);
}

bool MojBeamos::preCalc()
{
    if (sEventMgr->mCurrent) {
        bool isEntering = sPlayerMgr->isEnteringWall();
        if (!isEntering) return isEntering;
    }
    return Actor::preCalc();
}

void MojBeamos::executeFreeze()
{
    u32 time = mFreezeTimer.mTime;
    if (mFreezeTimer.mDuration > time) {
        mFreezeTimer.mTime = (s32)time + 1;
    } else {
        resetModelFrozen(mModel);
        playSE(sead::SafeString("SE_OBJ_RECOVER_FROM_ICE"), NULL);
        if (!mIsTurnUnfinished) {
            mStateMachine.change(cState_Stay);
            return;
        }
        mStateMachine.change(cState_Turn);
    }
}

void MojBeamos::postCalc(s32 result)
{
    sead::Matrix34f matrix;
    s32 effect[2];
    f32 x;
    bool isEntering = sPlayerMgr->isEnteringWall();
    Animator* beamAnimator = mBeamAnimator;
    AnimTrack* tracks = beamAnimator->mTracks;
    if (!isEntering) {
        if (tracks->mSpeed < 1.0f) {
            beamAnimator->mTracks->mSpeed = 1.0f;
            mBeamMaterialAnimator->mTracks->mSpeed = 1.0f;
        }
        if (!mBeamEffect.isAlive() && (u8)mStateMachine.mState == cState_Shoot) {
            if (!mEventPlayer.mEffects) {
                mBeamEffect.mEvent = NULL;
                mBeamEffect.mId = 0;
            } else {
                xlink::EventELink* event = mBeamEffect.mEvent;
                if (event && event->mId == mBeamEffect.mId) event->fade();
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Beam");
                mBeamEffect = (*(xlink::HandleELink*)effect);
            }
        }
        if (!mLaunchEffect.isAlive()) {
            s8 state = mStateMachine.mState;
            if (state == 1 || state == 2) {
                if (!mEventPlayer.mEffects) {
                    mLaunchEffect.mEvent = NULL;
                    mLaunchEffect.mId = 0;
                } else {
                    xlink::EventELink* event2 = mLaunchEffect.mEvent;
                    if (event2 && event2->mId == mLaunchEffect.mId) event2->fade();
                    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Launch");
                    mLaunchEffect = (*(xlink::HandleELink*)effect);
                }
            }
        }
    } else {
        if (tracks->mSpeed > 0.0f) {
            beamAnimator->mTracks->mSpeed = 0.0f;
            mBeamMaterialAnimator->mTracks->mSpeed = 0.0f;
        }
        if (mBeamEffect.isAlive()) {
            xlink::EventELink* event3 = mBeamEffect.mEvent;
            if (event3 && event3->mId == mBeamEffect.mId) {
                event3->mFlags = event3->mFlags & ~0x44 | 8;
                event3->killEmitterSet();
            }
        }
        if (mLaunchEffect.isAlive()) {
            xlink::EventELink* event4 = mLaunchEffect.mEvent;
            if (event4 && event4->mId == mLaunchEffect.mId) {
                event4->mFlags = event4->mFlags & ~0x44 | 8;
                event4->killEmitterSet();
            }
        }
        if (mFlashEffect.isAlive()) {
            xlink::EventELink* event5 = mFlashEffect.mEvent;
            if (event5 && event5->mId == mFlashEffect.mId) {
                event5->mFlags = event5->mFlags & ~0x44 | 8;
                event5->killEmitterSet();
            }
        }
    }
    s32 effectJoint = mEffectJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[effectJoint];
    mBeamStart.x = matrix34f->m[0][3];
    mBeamStart.y = matrix34f->m[1][3];
    mBeamStart.z = matrix34f->m[2][3];
    s8 state2 = mStateMachine.mState;
    if ((state2 == 1 || state2 == 2) && mLaunchEffect.isAlive()) {
        makeMatrixY(&matrix, mBeamAngleY, &mBeamStart);
        xlink::EventELink* event6 = mLaunchEffect.mEvent;
        if (event6 && event6->mId == mLaunchEffect.mId) event6->setMatrix(&matrix);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    updateBeam();
    CollisionShape* shape = mCollisionBody->mShape;
    shape->mPosition = mPosition;
    mCollisionBody->mShape->update();
    Actor::postCalc(result);
}

void MojBeamos::enterStay()
{
    mBeamCollider->mIsEnabled = false;
}

void MojBeamos::enterTurn()
{

}

void MojBeamos::enterReady()
{
    s32 effect[2];
    sead::Matrix34f matrix;
    playSE(sead::SafeString("SE_Beamos_BEAM_PRE"), NULL);
    if (!mEventPlayer.mEffects) {
        mFlashEffect.mEvent = NULL;
        mFlashEffect.mId = 0;
    } else {
        xlink::EventELink* event = mFlashEffect.mEvent;
        if (event && event->mId == mFlashEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Flash");
        mFlashEffect = (*(xlink::HandleELink*)effect);
    }
    makeMatrixY(&matrix, mBeamAngleY, &mBeamStart);
    xlink::EventELink* event2 = mFlashEffect.mEvent;
    if (event2 && event2->mId == mFlashEffect.mId) event2->setMatrix(&matrix);
}

void MojBeamos::enterShoot()
{
    s32 effect[2];
    sead::Vector3f toPlayer;
    mIsTurnUnfinished = true;
    toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
    if ((u32)(angleOf(toPlayer) - 1) < 0x7FFFFFFF) {
        mIsTurnReversed = false;
    } else {
        mIsTurnReversed = true;
    }
    mBeamCollider->mIsEnabled = true;
    if (!mEventPlayer.mEffects) {
        mBeamEffect.mEvent = NULL;
        mBeamEffect.mId = 0;
    } else {
        xlink::EventELink* event = mBeamEffect.mEvent;
        if (event && event->mId == mBeamEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Beam");
        mBeamEffect = (*(xlink::HandleELink*)effect);
    }
    mFadeTimer.mDuration = 0xA;
    mFadeTimer.mRate = 0.1f;
    mFadeTimer.mTime = 0;
    mFadeStartAlpha = mBeamModel->mAlpha;
}

void MojBeamos::executeShiftStay()
{
    u32 time = mFadeTimer.mTime;
    if (time < mFadeTimer.mDuration) {
        mFadeTimer.mTime = (s32)time + 1;
        u32 duration = mFadeTimer.mDuration;
        u32 v = duration;
        s32 v2 = 0;
        if ((s32)v != v2) {
            v = (s32)time + 1;
            v2 = 0;
        }
        f32 alpha = mFadeStartAlpha - ((s32)v == v2 ? 0.0f : (duration <= (s32)time + 1 ? 1.0f : (f32)(u32)((s32)time + 1) * mFadeTimer.mRate));
        if (!(alpha <= 0.0f)) {
            mBeamModel->mAlpha = alpha;
            return;
        }
        mBeamModel->mAlpha = 0.0f;
    }
    mStateMachine.change(cState_Stay);
}

void MojBeamos::enterFreeze()
{
    mFreezeTimer.mDuration = 0xB4;
    mFreezeTimer.mRate = 0.0055555557f;
    mFreezeTimer.mTime = 0;
    setModelFrozen(mModel);
}

void MojBeamos::registerCollisionBody()
{
    s32 b28;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    f32 centerY = getShapeHalfSize(0, 1) + y;
    sead::Vector3f* vector3f = &mBodyShape->mPosition;
    vector3f->x = x;
    vector3f->y = centerY;
    vector3f->z = z;
    mBodyShape->update();
    mBodyShape->mAttribute = 0xA4;
    CollisionShape* bodyShape = mBodyShape;
    bodyShape->mFlags = bodyShape->mFlags & ~0x700 | 0x200;
    CollisionShape* bodyShape2 = mBodyShape;
    bodyShape2->mFlags = bodyShape2->mFlags & ~0x1800 | 0x1000;
    CollisionShape* bodyShape3 = mBodyShape;
    s32 v3 = bodyShape3->mFlags | 4;
    bodyShape3->mFlags = v3;
    mBodyShape->mFlags = v3 | 1;
    mBodyShape->mFlags = v3 | 0x81;
    mCollisionBody->mShape = mBodyShape;
    b28 = mId;
    mCollisionBody->setOwner(&b28);
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mCollisionBody, 2);
}

void MojBeamos::enterShiftStay()
{
    mFadeTimer.mDuration = 0xA;
    mFadeTimer.mRate = 0.1f;
    mFadeTimer.mTime = 0;
    mFadeStartAlpha = mBeamModel->mAlpha;
    mBeamCollider->mIsEnabled = false;
}

bool MojBeamos::isInRange()
{
    s32 inRange = Actor::isInRange();
    mModel->setVisible(inRange);
    mCollisionBody->mIsEnabled = inRange;
    return inRange;
}

// Casts a line from the eye to find where the beam ends, then fits the model and the collision to it.
void MojBeamos::updateBeam()
{
    s32 bb0[27];
    xlink::EventELink* event;
    sead::Vector3f* vector3f;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 x;
    f32 y;
    s8 state = mStateMachine.mState;
    if (state == 2 || state == 3) {
        ActorModel* beamModel = mBeamModel;
        beamModel->mFlags |= 0x40000000;
        makeMatrix(&beamModel->mMatrix, mBeamAngleX, mBeamAngleY, &mBeamStart);
        ActorModel* beamModel2 = mBeamModel;
        field<s32>(bb0, 0x38) = bits(beamModel2->mMatrix.m[0][1]);
        field<s32>(bb0, 0x3C) = bits(beamModel2->mMatrix.m[1][1]);
        field<s32>(bb0, 0x40) = bits(beamModel2->mMatrix.m[2][1]);
        ((sead::Vector3f*)((s32)bb0 + 8))->setMul(*(sead::Vector3f*)((s32)bb0 + 0x38), mBeamLength);
        copy<3>((void*)((s32)bb0 + 0x2C), (void*)((s32)bb0 + 8));
        ((sead::Vector3f*)((s32)bb0 + 8))->setAdd(mBeamStart, *(sead::Vector3f*)((s32)bb0 + 0x2C));
        f32 x12 = field<f32>(bb0, 0xC);
        f32 x13 = field<f32>(bb0, 0x10);
        mBeamHitPosition.x = field<f32>(bb0, 0x8);
        mBeamHitPosition.y = x12;
        mBeamHitPosition.z = x13;
        copy<3>((void*)((s32)bb0 + 0x58), &mBeamStart);
        field<s32>(bb0, 0x0) = 0;
        field<s32>(bb0, 0x8) = 0;
        field<s32>(bb0, 0xC) = 0;
        field<s16>(bb0, 0x10) = -1;
        field<s32>(bb0, 0x18) = 0;
        field<f32>(bb0, 0x24) = 0.0f;
        field<u8>(bb0, 0x28) = 0;
        field<u8>(bb0, 0x29) = 1;
        field<s32>(bb0, 0x1C) = (s32)&mBeamHitPosition;
        field<s32>(bb0, 0x20) = (s32)bb0 + 0x58;
        field<s32>(bb0, 0x14) = 0x1F;
        field<s32>(bb0, 0x4) = (s32)&mBeamLineDelegate;
        sCollisionMgr->checkLine((SweepQuery*)bb0, 0xF);
        f32 beamLength = 0.0f;
        y = mBeamStart.y;
        s32 pointsForward = 0;
        if (!mIsBeamBlocked) {
            vector3f = &mBeamHitPosition;
            mBeamLength = (y - mBeamHitPosition.y) / mBeamAngleSin;
            event = mBeamEffect.mEvent;
            if (!event || event->mId != mBeamEffect.mId) goto LA7;
        } else {
            mBeamLength = (y - mBeamEnd.y) / mBeamAngleSin;
            if ((u32)(mBeamAngleY + 0x3FFFFFFF) < 0x7FFFFFFF) {
                pointsForward = 1;
                copy<3>((void*)((s32)bb0 + 4), &mBeamStart);
                ((sead::Vector3f*)((s32)bb0 + 4))->setSub(*(sead::Vector3f*)((s32)bb0 + 4), mBeamEnd);
                ((sead::Vector3f*)((s32)bb0 + 4))->normalize();
                copy<3>((void*)((s32)bb0 + 0x58), &mBeamEnd);
                field<s32>(bb0, 0x0) = (s32)bb0 + 0x58;
                ((sead::Vector3f*)((s32)bb0 + 0x1C))->setMul(*(sead::Vector3f*)((s32)bb0 + 4), 0.5f);
                copy<3>((void*)((s32)bb0 + 16), (void*)((s32)bb0 + 0x1C));
                sead::Vector3f* vector3f2 = (sead::Vector3f*)field<s32>(bb0, 0x0);
                vector3f2->setAdd(*vector3f2, *(sead::Vector3f*)((s32)bb0 + 16));
                xlink::EventELink* event2 = mBeamEffect.mEvent;
                if (event2 && event2->mId == mBeamEffect.mId) event2->setPosition((sead::Vector3f*)((s32)bb0 + 0x58));
                beamLength = (mBeamStart.y - field<f32>(bb0, 0x5C)) / mBeamAngleSin;
                if (!(beamLength <= 0.0f)) goto LA7;
                beamLength = 0.1f;
                goto LA7;
            }
            event = mBeamEffect.mEvent;
            vector3f = &mBeamEnd;
            if (!event || event->mId != mBeamEffect.mId) goto LA7;
        }
        event->setPosition(vector3f);
    LA7:;
        mBeamEnd.setMulAdd(mBeamLength, *(sead::Vector3f*)((s32)bb0 + 0x38), mBeamStart);
        s32 v10 = pointsForward;
        s32 v11 = 0;
        if (v10 != v11) {
            v10 = mIsBeamBlocked;
            v11 = 0;
        }
        ActorModel* beamModel3 = mBeamModel;
        if (v10 == v11) beamLength = mBeamLength;
        beamModel3->mFlags |= 0x40000000;
        beamModel3->mScale.x = 4.0f;
        beamModel3->mScale.y = beamLength;
        beamModel3->mScale.z = 4.0f;
        mBeamModel->updateMatrix();
        if (!mIsBeamBlocked) {
            startX = mBeamStart.x;
            startY = mBeamStart.y;
            startZ = mBeamStart.z;
            endX = mBeamHitPosition.x;
            endY = mBeamHitPosition.y;
            endZ = mBeamHitPosition.z;
        } else {
            endX = mBeamEnd.x;
            endY = mBeamEnd.y;
            endZ = mBeamEnd.z;
            startX = mBeamStart.x;
            startY = mBeamStart.y;
            startZ = mBeamStart.z;
        }
        ((sead::Vector3f*)((s32)bb0 + 0x50))->setSub(*Actor::getPlayerPosition(), mPosition);
        f32 x54 = field<f32>(bb0, 0x50);
        f32 x55 = field<f32>(bb0, 0x54);
        f32 x56 = field<f32>(bb0, 0x58);
        s32 beamAngleY = mBeamAngleY;
        s32 sMojBeamosBeamLag2 = sMojBeamosBeamLag;
        makeVector((sead::Vector3f*)((s32)bb0 + 0x5C), mIsTurnReversed ? beamAngleY + sMojBeamosBeamLag2 : beamAngleY - sMojBeamosBeamLag2, __builtin_sqrtf(x54 * x54 + x55 * x55 + x56 * x56));
        field<f32>(bb0, 0x60) = 0.0f;
        CollisionShape* beamShape = mBeamShape;
        ((sead::Vector3f*)((s32)bb0 + 32))->setAdd(mPosition, *(sead::Vector3f*)((s32)bb0 + 0x5C));
        f32 x65 = field<f32>(bb0, 0x20);
        f32 x66 = field<f32>(bb0, 0x24);
        f32 x67 = field<f32>(bb0, 0x28);
        beamShape->mLastPosition = beamShape->mPosition;
        beamShape->mPrevPosition = beamShape->mPosition;
        beamShape->mPosition.x = x65;
        beamShape->mPosition.y = x66;
        beamShape->mPosition.z = x67;
        s32 v16 = (s32)((u8*)mBeamShape + 0x58);
        field<f32>(v16, 0x0) = startX;
        field<f32>(v16, 0x4) = startY;
        field<f32>(v16, 0x8) = startZ;
        field<f32>(v16, 0xC) = endX;
        field<f32>(v16, 0x10) = endY;
        field<f32>(v16, 0x14) = endZ;
        field<f32>(v16, 0x18) = 0.3f;
        mBeamShape->update();
        s32 beamAngle = angleOf(*(sead::Vector3f*)((s32)bb0 + 0x38));
        sead::Vector3f* vector3f3 = &mBeamCollider->mAttr.mAttackDirection;
        makeVector(vector3f3, mIsTurnReversed ? beamAngle + (s32)(s32)0xE0000000 : beamAngle + 0x20000000, 1.0f);
        vector3f3->y = 0.0f;
        u32 time = mBlockTimer.mTime;
        if (time < mBlockTimer.mDuration) {
            mBlockTimer.mTime = (s32)time + 1;
        } else {
            mIsBeamBlocked = false;
        }
    }
}

// Keeps the nearest thing that the beam runs into.
bool MojBeamos::onBeamLineContact(ContactInfo* contact)
{
    s32 ba0[32];
    f32 x;
    ((sead::Vector3f*)((s32)ba0 + 0x64))->setSub(contact->mPosition, mPosition);
    ((sead::Vector3f*)((s32)ba0 + 0x70))->setSub(mBeamHitPosition, mPosition);
    f32 x9 = field<f32>(ba0, 0x70);
    f32 x10 = field<f32>(ba0, 0x6C);
    f32 x11 = field<f32>(ba0, 0x74);
    f32 x12 = field<f32>(ba0, 0x78);
    f32 x13 = field<f32>(ba0, 0x64);
    f32 x14 = field<f32>(ba0, 0x68);
    if (x9 * x9 + x11 * x11 + x12 * x12 > x13 * x13 + x14 * x14 + x10 * x10) {
        mBeamHitPosition = contact->mPosition;
        xlink::EventELink* event = mBeamEffect.mEvent;
        if (event && event->mId == mBeamEffect.mId) {
            field<f32>(ba0, 0x0) = 0.0f;
            field<f32>(ba0, 0x4) = 0.0f;
            field<f32>(ba0, 0x8) = 1.0f;
            f32 cosine = contact->mNormal.x * 0.0f + contact->mNormal.y * 0.0f + contact->mNormal.z * 1.0f;
            if (!(cosine > 0.0f)) cosine = -cosine;
            if (cosine > 0.999f) {
                field<f32>(ba0, 0x0) = 1.0f;
                field<f32>(ba0, 0x8) = 0.0f;
            }
            crossProduct((sead::Vector3f*)((s32)ba0 + 0x58), &contact->mNormal, (sead::Vector3f*)ba0);
            copy<3>((void*)((s32)ba0 + 0x4C), (void*)((s32)ba0 + 0x58));
            ((sead::Vector3f*)((s32)ba0 + 0x4C))->normalize();
            crossProduct((sead::Vector3f*)((s32)ba0 + 0x58), (sead::Vector3f*)((s32)ba0 + 0x4C), &contact->mNormal);
            copy<3>(ba0, (void*)((s32)ba0 + 0x58));
            ((sead::Vector3f*)ba0)->normalize();
            field<s32>(ba0, 0x10) = field<s32>(ba0, 0x4C);
            field<s32>(ba0, 0x20) = field<s32>(ba0, 0x50);
            field<s32>(ba0, 0x30) = field<s32>(ba0, 0x54);
            field<s32>(ba0, 0x14) = bits(contact->mNormal.x);
            field<s32>(ba0, 0x24) = bits(contact->mNormal.y);
            field<s32>(ba0, 0x34) = bits(contact->mNormal.z);
            field<s32>(ba0, 0x18) = field<s32>(ba0, 0x0);
            field<s32>(ba0, 0x28) = field<s32>(ba0, 0x4);
            field<s32>(ba0, 0x38) = field<s32>(ba0, 0x8);
            field<s32>(ba0, 0x1C) = bits(mBeamHitPosition.x);
            field<s32>(ba0, 0x2C) = bits(mBeamHitPosition.y);
            field<s32>(ba0, 0x3C) = bits(mBeamHitPosition.z);
            mBeamEffect.mEvent->setMatrix((sead::Matrix34f*)((s32)ba0 + 16), 1.0f);
        }
        if (!mIsBeamBlocked) {
            mEventPlayer.setMaterial((u32)(contact->mAttribute & 0x7E0) >> 5);
        } else {
            mEventPlayer.setMaterial(5);
        }
    }
    return true;
}

void MojBeamos::calc()
{
    sead::Vector3f correction;
    u32 time = mHitCooldown.mTime;
    if (time < mHitCooldown.mDuration) mHitCooldown.mTime = (s32)time + 1;
    checkHitInRoom(mBodyShape, (ContactDelegate*)&mHitDelegate, 0x1600, NULL, NULL);
    mStateMachine.execute();
    f32 velocityY = mVelocity.y - 0.06f;
    if (velocityY < -0.2f) velocityY = -0.2f;
    mVelocity.y = velocityY;
    mJointCallback.mAngle = mHeadAngle;
    mPosition.setAdd(mPosition, mVelocity);
    correction = *&sead::Vector3f::zero;
    if (moveAndCollide(&correction, &mMoveOffset, 0xDDF, 0.5f) != 0) mPosition.setAdd(mPosition, correction);
    mBeamAnimator->update();
    mBeamAnimator->apply(mBeamModel, 0);
    mBeamMaterialAnimator->update();
    mBeamMaterialAnimator->apply(mBeamModel, 0);
}

// A shield blocks the beam for some frames; switches are hit by it.
bool MojBeamos::onBeamContact(ContactInfo* contact)
{
    HitAttr* queryAttr = contact->mQueryAttr;
    if (queryAttr && (u16)queryAttr->mWeapon == 4) {
        f32 x = contact->mPosition.x;
        f32 y = contact->mPosition.y;
        mBeamEnd.z = contact->mPosition.z;
        mBeamEnd.x = x;
        mBeamEnd.y = y;
        mEventPlayer.setMaterial(5);
        mBlockTimer.mDuration = 5;
        mBlockTimer.mRate = 0.2f;
        mBlockTimer.mTime = 0;
        mIsBeamBlocked = true;
        return true;
    }
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    Actor* actor2 = actor;
    if (actor2) {
        s32 actorId = actor->getActorId();
        if (actorId != cActorId_MojSwitchHit) {
            if (actorId != cActorId_MojSwitchColor) return true;
            actor2 = sead::DynamicCast<MojSwitchColor>(actor2);
            Actor* actor3 = actor2;
            if (!actor3) return true;
            ((MojSwitchColor*)actor3)->hitByBeam(true);
        } else {
            actor2 = sead::DynamicCast<MojSwitchHit>(actor2);
            Actor* actor4 = actor2;
            if (!actor4) return true;
            ((MojSwitchHit*)actor4)->hitByBeam(true);
        }
        return false;
    }
    return true;
}

void MojBeamos::executeStay()
{
    s32 query[11];
    s32 start[3];
    s32 end[3];
    f32 x;
    u32 timer = mStateMachine.mTimer;
    if ((u16)mArgs[0] == 1) {
        if ((s32)timer < 0x168) return;
    } else if ((s32)timer < 0x3C) {
        return;
    }
    if (isPlayerInRange(5.0f, 0.0f) && !Actor::isPlayerScaled()) {
        s32 x5 = bits(mBeamStart.x);
        s32 y = bits(mBeamStart.y);
        s32 z = bits(mBeamStart.z);
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        s32 x6 = bits(playerPosition->x);
        s32 y2 = bits(playerPosition->y);
        field<s32>(end, 0x8) = bits(playerPosition->z);
        field<s32>(end, 0x0) = x6;
        field<s32>(end, 0x4) = y2;
        field<s32>(query, 0x0) = 0;
        field<s32>(query, 0x4) = 0;
        field<s32>(query, 0x8) = 0;
        field<s32>(query, 0xC) = 0;
        field<s16>(query, 0x10) = -1;
        field<s32>(query, 0x18) = 0;
        field<s32>(start, 0x0) = x5;
        field<s32>(start, 0x4) = y;
        field<s32>(start, 0x8) = z;
        field<f32>(query, 0x24) = 0.0f;
        field<u8>(query, 0x28) = 0;
        field<s32>(query, 0x20) = (s32)start;
        field<s32>(query, 0x1C) = (s32)end;
        field<u8>(query, 0x29) = 1;
        field<s32>(query, 0x14) = 0x78;
        if (!sCollisionMgr->checkLine((SweepQuery*)query, 0xF)) mStateMachine.change(cState_Ready);
    }
}

void MojBeamos::executeTurn()
{
    f32 x;
    s32 effectJoint = mEffectJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[effectJoint];
    mBeamStart.x = matrix34f->m[0][3];
    mBeamStart.y = matrix34f->m[1][3];
    mBeamStart.z = matrix34f->m[2][3];
    mBeamAngleX = sMojBeamosBeamAngle + 0x40000000;
    s32 step = degToAngle(1.0f);
    bool isReversed = mIsTurnReversed;
    s32 headAngle = mHeadAngle;
    mHeadAngle = isReversed ? headAngle - step : headAngle + step;
    s32 beamAngleY = mBeamAngleY;
    mBeamAngleY = isReversed ? beamAngleY - step : step + beamAngleY;
    u32 time = mTurnTimer.mTime;
    if (mTurnTimer.mDuration > time) {
        mTurnTimer.mTime = (s32)time + 1;
    } else {
        bool isDone = isTurnDone();
        if (isDone) {
            mTurnTimer.mDuration = 0x3C;
            mTurnTimer.mRate = 0.016666668f;
            mTurnTimer.mTime = 0;
            mHeadAngle = 0;
            mBeamAngleY = mAngle;
            mStateMachine.change(cState_ShiftStay);
            mIsTurnUnfinished = false;
        }
    }
}

MojBeamos::MojBeamos(ActorParam* param)
    : Actor(param)
{
    s32 b9c;
    AnimRequest animRequest;
    f32 x;
    f32 y;
    s32 z;
    mModel = NULL;
    mBeamModel = NULL;
    mBeamAnimator = NULL;
    mBeamMaterialAnimator = NULL;
    mBodyShape = createShape(0);
    mBeamShape = NULL;
    mBeamCollider = NULL;
    mCollisionBody = new CollisionBody();
    mMoveOffset.x = 0.0f;
    mMoveOffset.y = 0.5f;
    mMoveOffset.z = 0.0f;
    mHeadAngle = 0;
    mBeamAngleY = mAngle;
    mBeamAngleX = 0;
    mBeamStart = mPosition;
    mBeamHitPosition = *&sead::Vector3f::zero;
    f32 x9 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    mBeamEnd.z = sead::Vector3f::zero.z;
    mBeamEnd.x = x9;
    mBeamEnd.y = y;
    mBeamLength = 1.0f;
    mFadeStartAlpha = 0.0f;
    mBeamAngleSin = 0.0f;
    mHeadJoint = 0;
    mEffectJoint = 0;
    mFadeTimer.mDuration = 0xA;
    mFadeTimer.mTime = 0;
    mFadeTimer.mRate = 1.0f;
    mTurnTimer.mDuration = 0x3C;
    mTurnTimer.mTime = 0;
    mTurnTimer.mRate = 1.0f;
    mFreezeTimer.mTime = 0;
    mFreezeTimer.mDuration = 0;
    mFreezeTimer.mRate = 1.0f;
    mHitCooldown.mTime = 0;
    mHitCooldown.mDuration = 0;
    mHitCooldown.mRate = 1.0f;
    mBlockTimer.mTime = 0;
    mBlockTimer.mDuration = 0;
    mBlockTimer.mRate = 1.0f;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mAngle = 0;
    mJointCallback.mOwner = this;
    copy<2>((void*)mBeamDelegate.mFunction, (void*)data_0069C8D0);
    mBeamDelegate.mOwner = this;
    copy<2>((void*)mBeamLineDelegate.mFunction, (void*)data_0069C8D8);
    mBeamLineDelegate.mOwner = this;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069C8E0);
    mHitDelegate.mOwner = this;
    mBeamEffect.mEvent = NULL;
    mLaunchEffect.mEvent = NULL;
    mFlashEffect.mEvent = NULL;
    mStateMachine.mOwner = NULL;
    mIsTurnReversed = false;
    mIsBeamBlocked = false;
    mIsTurnUnfinished = false;
    registerCollisionBody();
    mModel = createModel(1, 0, 0, true, 0, 0);
    ActorModel* actorModel = createActorModel(mProfile, 1, 1, 0, 0, 0);
    mBeamModel = actorModel;
    actorModel->mAlpha = 0.0f;
    mBeamModel->mTiltBackRate = 0.0f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    s32 headJoint = mModel->findJoint("Beamos");
    mHeadJoint = headJoint;
    mJointCallback.mHeadJoint = headJoint;
    H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[headJoint];
    h3dBoneTransform->mFlags |= 16;
    mModel->mJointCallback = &mJointCallback;
    s32 effectJoint = mModel->findJoint("Effect");
    mEffectJoint = effectJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[effectJoint];
    mBeamStart.x = matrix34f->m[0][3];
    mBeamStart.y = matrix34f->m[1][3];
    mBeamStart.z = matrix34f->m[2][3];
    Animator* animator = createAnimator(1, true);
    mBeamAnimator = animator;
    animator->loadResource_00169688(0, sMojBeamosAnimNames[0], mProfile->mModelResources[1]);
    mBeamAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mBeamAnimator->play(&animRequest);
    Animator* animator2 = createAnimator(1, true);
    mBeamMaterialAnimator = animator2;
    animator2->loadResource(0, sMojBeamosMaterialAnimNames[0], mProfile->mModelResources[1]);
    mBeamMaterialAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mBeamMaterialAnimator->play(&animRequest);
    CollisionShape* collisionShape = createShape(1);
    collisionShape->mLastPosition = collisionShape->mPosition;
    collisionShape->mPrevPosition = collisionShape->mPosition;
    collisionShape->mPosition = mBeamStart;
    s32 y2 = bits(mBeamStart.y);
    z = bits(mBeamStart.z);
    s32 x74 = bits(mBeamHitPosition.x);
    s32 y3 = bits(mBeamHitPosition.y);
    s32 z2 = bits(mBeamHitPosition.z);
    field<s32>(collisionShape, 0x58) = bits(mBeamStart.x);
    field<s32>(collisionShape, 0x5C) = y2;
    field<s32>(collisionShape, 0x60) = z;
    field<s32>(collisionShape, 0x64) = x74;
    field<s32>(collisionShape, 0x68) = y3;
    field<s32>(collisionShape, 0x6C) = z2;
    field<f32>(collisionShape, 0x70) = 0.1f;
    collisionShape->update();
    mBeamShape = collisionShape;
    s32 v32 = collisionShape->mFlags | 0x20000;
    collisionShape->mFlags = v32;
    mBeamShape->mFlags = v32 | 0x40000;
    mBeamShape->mFlags = v32 | 0xC0000;
    mBeamShape->mFlags = (v32 | 0xC0000) & ~8;
    Collider* p2 = new Collider();
    mBeamCollider = p2;
    b9c = mId;
    initCollider(p2, mBeamShape, mHitAttr, &b9c, mRoom, (ContactDelegate*)&mBeamDelegate, 0xFFFF);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Stay, "cState_Stay", &MojBeamos::enterStay, &MojBeamos::executeStay, NULL);
    mStateMachine.registerState(cState_Ready, "cState_Ready", &MojBeamos::enterReady, &MojBeamos::executeReady, NULL);
    mStateMachine.registerState(cState_Shoot, "cState_Shoot", &MojBeamos::enterShoot, &MojBeamos::executeShoot, NULL);
    mStateMachine.registerState(cState_ShiftStay, "cState_ShiftStay", &MojBeamos::enterShiftStay, &MojBeamos::executeShiftStay, NULL);
    mStateMachine.registerState(cState_Freeze, "cState_Freeze", &MojBeamos::enterFreeze, &MojBeamos::executeFreeze, NULL);
    mStateMachine.registerState(cState_Turn, "cState_Turn", &MojBeamos::enterTurn, &MojBeamos::executeTurn, NULL);
    mStateMachine.change(cState_Stay);
    mFlags |= 2;
}

MojBeamos::~MojBeamos()
{

}

// Whether the beam is about to point where the statue looks again.
bool MojBeamos::isTurnDone()
{
    s32 angle = mAngle;
    s32 v = degToAngle(22.5f) + angle;
    s32 beamAngleY = mBeamAngleY;
    if ((s32)((u32)v >> 0x1D) == 0) {
        f32* p = &sSinCosTable[((u32)beamAngleY >> 0x18) * 4];
        s32 quadrant = (u32)(mHeadAngle + 0x20000000) >> 0x1E;
        f32 sine = *p + p[1] * ((f32)(u32)(beamAngleY & 0xFFFFFF) * 5.9604645e-8f);
        if (!mIsTurnReversed) {
            if (quadrant == 0 && sine < 0.0f && sine > -0.05f) return true;
        } else if (quadrant == 0 && sine > 0.0f && sine < 0.05f) {
            return true;
        }
    } else if ((u32)beamAngleY > (u32)(angle + (s32)(s32)0xFFA4FA50) && (u32)(angle + 0x5B05B0) > (u32)beamAngleY) {
        return true;
    }
    return false;
}
