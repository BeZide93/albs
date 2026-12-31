#include "Actor/Object/ObjGoroIwa.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorStageWork.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/HookShotReturn.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojCubeBreak.hpp"
#include "Actor/Object/ObjGoroIwaDelegate.hpp"
#include "Actor/Object/ObjStopGoroNeedle.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Spring.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern ObjGoroIwaParam sObjGoroIwaParams[4];

void ObjGoroIwa::updateRoll()
{
    sead::Quatf turn;
    sead::Vector3f moved;
    sead::Quatf newRotation;
    sead::Vector3f axis;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    moved.setSub(mPosition, mPrevRollPosition);
    if (mMovesThisFrame) {
        f32 movedX = mLastMovePosition.x - mPosition.x;
        f32 movedZ = mLastMovePosition.z - mPosition.z;
        s32 isStill2 = movedX * movedX + movedZ * movedZ < 0.0004f && mRollParam->mGravity * -2.0f < mVelocity.y ? 1 : 0;
        if (mIsStill != isStill2) {
            mIsStill = isStill2;
            setHitAttr(mCollider, mHitAttr);
            if (isStill2 != 0) {
                Collider* collider = mCollider;
                u8 layer = collider->mAttr.mLayer;
                u16 savedBits = collider->mAttr.unk12;
                collider->mAttr.mLayer = 0;
                collider->mAttr.mHitKind = (HitKind)31;
                collider->mAttr.mDamageKind = 0xFF;
                collider->mAttr.mElement = 0;
                collider->mAttr.mAttackDirection.x = 0.0f;
                collider->mAttr.mAttackDirection.y = 0.0f;
                collider->mAttr.mAttackDirection.z = 0.0f;
                collider->mAttr.mDamage = 0;
                collider->mAttr.unk12 = -1;
                collider->mAttr.unk14 = 1.0f;
                mCollider->mAttr.mLayer = layer;
                mCollider->mAttr.unk12 = savedBits;
            }
        }
    }
    bool isVisible = mModel->mIsVisible;
    if (isVisible) {
        if (!mIsOutOfRange) {
            f32 angle = mRadius * mRollParam->mRollRate;
            crossProduct(&axis, &mGroundNormal, &moved);
            f32 axisLength = axis.normalize();
            if (axisLength == 0.0f) {
                f32 x17 = sIdentityQuat.x;
                y = sIdentityQuat.y;
                z = sIdentityQuat.z;
                turn.w = sIdentityQuat.w;
                turn.x = x17;
                turn.y = y;
                turn.z = z;
            } else {
                makeQuat(&turn, &axis, angle);
            }
            multiplyQuat(&newRotation, &turn, &mRotation);
            w = newRotation.w;
            f32 y2 = newRotation.y;
            f32 z2 = newRotation.z;
            f32 x26 = newRotation.x;
            mRotation.x = x26;
            mRotation.w = w;
            mRotation.y = y2;
            mRotation.z = z2;
            f32 length = __builtin_sqrtf(w * w + x26 * x26 + y2 * y2 + z2 * z2);
            if (length > 0.0f) {
                f32 invLength = 1.0f / length;
                f32 x29 = mRotation.y * invLength;
                mRotation.w = w * invLength;
                mRotation.x = x26 * invLength;
                mRotation.y = x29;
                mRotation.z = z2 * invLength;
            }
        }
        isVisible = mIsStill;
        if (!isVisible) {
            s32 actorId = getActorId();
            if (actorId != cActorId_ObjGoroIwa) {
                playSE2(sead::SafeString("SE_IronBall_ROLL_L"), NULL);
                return;
            }
            playSE2(sead::SafeString("SE_GoroIwal_ROLL"), NULL);
        }
    }
}

void ObjGoroIwa::executeInvisible()
{
    moveAlongRail();
}

// Speeds up toward the next point and goes on to the point after it once that is close enough.
bool ObjGoroIwa::moveAlongRail()
{
    sead::Vector3f toGoal;
    f32 x;
    f32 velocityZ;
    s32 isEnd;
    f32 z;
    f32 x18;
    f32 maxSpeed2;
    bounceOffWall();
    toGoal = mRailDirection;
    toGoal.setMul(toGoal, mRollParam->mReachDistance);
    toGoal.setAdd(toGoal, mPosition);
    toGoal.setSub(mSegmentEnd, toGoal);
    toGoal.y = 0.0f;
    if (toGoal.x * mRailDirection.x + toGoal.z * mRailDirection.z < 0.0f && !goToNextPoint()) {
        isEnd = 1;
    } else {
        ObjGoroIwaParam* rollParam = mRollParam;
        f32 maxAcceleration = rollParam->mMaxAcceleration;
        f32 acceleration = mAcceleration + rollParam->mAccelerationStep;
        if (acceleration > maxAcceleration) acceleration = maxAcceleration;
        mAcceleration = acceleration;
        f32 velocityX = mVelocity.x + mRailDirection.x * acceleration;
        f32 maxSpeed = rollParam->mMaxSpeed;
        if (velocityX < -maxSpeed) {
            velocityX = -maxSpeed;
        } else if (velocityX > maxSpeed) {
            velocityX = maxSpeed;
        }
        mVelocity.x = velocityX;
        z = mRailDirection.z;
        s32 directionZBits = z > 0.0f ? bits(z) : bits(-z);
        if (directionZBits <= 0x3D4CCCCD && mSegmentEnd.z < mPosition.z) {
            f32 oldVelocityZ = mVelocity.z;
            if (oldVelocityZ >= 0.0f && oldVelocityZ <= 0.01f) {
                mVelocity.z = 0.0f;
                goto L67;
            }
        }
        x18 = mVelocity.z + rollParam->mPushZ + z * acceleration;
        mVelocity.z = x18;
        maxSpeed2 = rollParam->mMaxSpeed;
        velocityZ = x18;
        if (velocityZ < -maxSpeed2) {
            velocityZ = -maxSpeed2;
        } else if (velocityZ > maxSpeed2) {
            velocityZ = maxSpeed2;
        }
        mVelocity.z = velocityZ;
    L67:;
        isEnd = 0;
    }
    return isEnd;
}

void ObjGoroIwa::dropRupees(Actor* actor)
{
    sead::Vector3f velocity;
    s32 rupeeNum = (s32)sPadMgr->mRandom.getU32(6) + 5;
    for (s32 i = 0; i < rupeeNum; i++) {
        u32 random = sPadMgr->mRandom.getU32();
        f32 speed = 0.02f + sPadMgr->mRandom.getF32() * 0.02f;
        f32* sineEntry = &sSinCosTable[(random >> 0x18) * 4];
        f32 velocityX = (*sineEntry + sineEntry[1] * ((f32)(u32)(random & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        f32 upSpeed = 0.3f + sPadMgr->mRandom.getF32() * 0.19999999f;
        f32* cosineEntry = &sSinCosTable[(random >> 0x18) * 4];
        f32 cosineStep = cosineEntry[3];
        f32 cosine = cosineEntry[2];
        velocity.x = velocityX;
        velocity.y = upSpeed;
        velocity.z = (cosine + cosineStep * ((f32)(u32)(random & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        if (sPadMgr->mRandom.getU32(0x64) >= 0xA) {
            spawnRupee(&mPosition, 0, 2, &velocity, -1);
        } else {
            spawnRupee(&mPosition, 1, 2, &velocity, -1);
        }
    }
    if (rupeeNum == 1) {
        playSE(sead::SafeString("SE_Rupee_APPEAR_1"), NULL);
        return;
    }
    if (rupeeNum == 2) {
        playSE(sead::SafeString("SE_Rupee_APPEAR_2"), NULL);
        return;
    }
    if (rupeeNum == 3) {
        playSE(sead::SafeString("SE_Rupee_APPEAR_3"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Rupee_APPEAR_A_LOT"), NULL);
}

void ObjGoroIwa::enterInvisible()
{
    mIsVisible = false;
    mModel->setVisible(false);
    mCollider->mIsEnabled = false;
    mShadow->setVisible(false);
    endTwinkle(false);
}

void ObjGoroIwa::endTwinkle(bool isFading)
{
    xlink::HandleELink* twinkleState = (xlink::HandleELink*)mTwinkleState;
    if ((u32)(s32)twinkleState == (u32)2) {
        xlink::EventELink* event = mTwinkleEffect.mEvent;
        twinkleState = &mTwinkleEffect;
        if (!isFading) {
            if (event) {
                twinkleState = (xlink::HandleELink*)twinkleState->mId;
                if ((u32)event->mId == (u32)(s32)twinkleState) {
                    nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                    if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                    twinkleState = (xlink::HandleELink*)(event->mFlags & ~4 | 8);
                    event->mFlags = (s32)twinkleState;
                }
            }
        } else if (event) {
            twinkleState = (xlink::HandleELink*)twinkleState->mId;
            if ((u32)event->mId == (u32)(s32)twinkleState) {
                event->mFlags = event->mFlags & ~0x44 | 8;
                event->killEmitterSet();
            }
        }
        mTwinkleState = 1;
    }
}

void ObjGoroIwa::exitFall(s32 next)
{
    ActorModel* model = mModel;
    f32 modelScale = mModelScale;
    u32 flags = model->mFlags;
    model->mScale.x = modelScale;
    model->mFlags = flags | 0x40000000;
    model->mScale.y = modelScale;
    model->mScale.z = modelScale;
}

void ObjGoroIwa::exitWait(s32 next)
{
    mIsStopped = false;
}

void ObjGoroIwa::enterFall()
{

}

void ObjGoroIwa::enterFree()
{

}

void ObjGoroIwa::enterLava()
{
    sead::Vector3f vector;
    s32 effect[2];
    xlink::EventELink* id;
    f32 x;
    f32 z;
    mVelocity.x = 0.0f;
    mVelocity.y = -0.01f;
    xlink::EventELink* event = NULL;
    mVelocity.z = 0.0f;
    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
    if (!effects) {
        id = event;
    } else {
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Lava");
        event = ((xlink::HandleELink*)effect)->mEvent;
        id = (xlink::EventELink*)((xlink::HandleELink*)effect)->mId;
    }
    f32 x5 = mPosition.x;
    z = mPosition.z;
    f32 lavaY = mLavaY;
    if (event && (u32)event->mId == (u32)(s32)id) {
        vector.x = x5;
        vector.y = lavaY;
        vector.z = z;
        event->setPosition(&vector);
    }
}

static RailPoint* pointOf(const Rail* rail, s32 index)
{
    return rail->mPoints.mPtrs != NULL ? rail->mPoints.at(index) : NULL;
}

void ObjGoroIwa::enterWait()
{
    mIsStopped = true;
    mPrevPosition = mSegmentEnd;
    mPosition = mSegmentEnd;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsVisible = false;
    mModel->setVisible(false);
    mCollider->mIsEnabled = false;
    mShadow->setVisible(false);
    mPointIndex++;
    if (mPointIndex == mRail->mPoints.mPtrNum) {
        restart();
    } else {
        const RailPoint* point = pointOf(mRail, mPointIndex);
        if (point != NULL) {
            mCounter = point->mArgs[1];
        } else {
            mIsDead = true;
        }
    }
    endTwinkle(false);
}

void ObjGoroIwa::startTwinkle()
{
    s32 handle[2];
    sead::Matrix34f matrix;
    if (mTwinkleState == 1) {
        if (!mEventPlayer.mEffects) {
            mTwinkleEffect.mEvent = NULL;
            mTwinkleEffect.mId = 0;
        } else {
            xlink::EventELink* event = mTwinkleEffect.mEvent;
            if (event && event->mId == mTwinkleEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, "Twinkle");
            mTwinkleEffect = (*(xlink::HandleELink*)handle);
        }
        makeMatrixY(&matrix, mAngle, &mPosition);
        xlink::EventELink* event2 = mTwinkleEffect.mEvent;
        if (event2 && event2->mId == mTwinkleEffect.mId) event2->setMatrix(&matrix);
        mTwinkleState = 2;
    }
}

void ObjGoroIwa::exitWait2(s32 next)
{
    mIsStopped = false;
}

void ObjGoroIwa::enterWait2()
{
    mIsStopped = true;
    mIsWallHit = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsVisible = false;
    mModel->setVisible(false);
    mCollider->mIsEnabled = false;
    mShadow->setVisible(false);
}

void ObjGoroIwa::executeRailTrail()
{
    f32 x;
    f32* p = &mPendingFall;
    if (field<u8>(p, 0x23) == 0) {
        if (field<u8>(p, 0x1E) == 0 && field<u8>(p, 0x1D) != 0) startTwinkle();
        p = (f32*)moveAlongRail();
        if (!p) updateRoll();
    } else {
        s32 args = (u16)mArgs[3];
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        f32 distanceX = mStartPosition.x - playerPosition->x;
        f32 distanceZ = mStartPosition.z - playerPosition->z;
        if (distanceX * distanceX + distanceZ * distanceZ <= (f32)((s16)args * (s16)args)) {
            mWaitsForPlayer = false;
            mVelocity.setMul(mRailDirection, mRollParam->mStartSpeed);
        }
    }
}

void ObjGoroIwa::createCollisionBody()
{
    s32 b18;
    mBodyShape = createShape(1);
    CollisionBody* p = new CollisionBody();
    CollisionShape* bodyShape = mBodyShape;
    mCollisionBody = p;
    CollisionShape* collisionShape = bodyShape;
    s32 v3 = 0;
    if ((u32)(s32)collisionShape != (u32)v3) {
        collisionShape = (CollisionShape*)p;
        v3 = 0;
    }
    if ((u32)(s32)collisionShape == (u32)v3) {
        mIsDead = true;
    } else {
        bodyShape->mAttribute = 0xE4;
        mCollisionBody->mIsEnabled = false;
        mCollisionBody->mShape = mBodyShape;
        mCollisionBody->update();
        b18 = mId;
        mCollisionBody->setOwner(&b18);
        mCollisionBody->mRoom = (u16)mRoom;
        sCollisionMgr->addBody(mCollisionBody, 2);
    }
}

bool ObjGoroIwa::calcOutOfRange()
{
    mStartDelay--;
    if (!mIsOutOfRange) {
        mIsOutOfRange = true;
        if (mIsVisible) {
            mModel->setVisible(false);
            mShadow->setVisible(false);
            endTwinkle(true);
        }
    }
    mStateMachine.execute();
    if (!mIsStopped) move();
    return true;
}

// A boulder that rolls sideways and has drifted too far toward the camera is thrown back across the rail instead.
void ObjGoroIwa::bounceOffWall()
{
    s32 b48[11];
    f32 x;
    f32 z = mRailDirection.z;
    if (!(z > 0.0f)) z = -z;
    if (z > 0.05f || mPosition.z - mSegmentEnd.z < 0.5f) {
        if (mIsWallHit) {
            copy<3>((void*)((s32)b48 + 0x1C), &mWallNormal);
            field<f32>(b48, 0x20) = 0.0f;
            ((sead::Vector3f*)((s32)b48 + 0x1C))->normalize();
            s32 v = angleOf(*(sead::Vector3f*)((s32)b48 + 0x1C));
            copy<3>((void*)((s32)b48 + 4), &mVelocity);
            field<s32>(b48, 0x18) = angleOf(*(sead::Vector3f*)((s32)b48 + 4)) - v;
            if ((u32)absAngle((s32*)((s32)b48 + 0x18)) >= 0x40000000) {
                rotateY((sead::Vector3f*)((s32)b48 + 4), -v);
                if (mIsGoingDown && (u32)mCounter >= 2) {
                    field<f32>(b48, 0xC) = 0.0f;
                } else {
                    field<f32>(b48, 0xC) = -(field<f32>(b48, 0xC) * mRollParam->mBounceRate);
                }
                rotateY((sead::Vector3f*)((s32)b48 + 4), v);
                mVelocity.x = field<f32>(b48, 0x4);
                mVelocity.y = field<f32>(b48, 0x8);
                mVelocity.z = field<f32>(b48, 0xC);
                mCounter++;
            }
        }
    } else {
        field<s32>(b48, 0x0) = bits(mVelocity.x);
        field<s32>(b48, 0x4) = bits(mVelocity.y);
        field<s32>(b48, 0x8) = bits(mVelocity.z);
        rotateY((sead::Vector3f*)b48, -mRailAngle);
        f32 x23 = -field<f32>(b48, 0x0);
        field<f32>(b48, 0x0) = x23;
        field<f32>(b48, 0x10) = x23;
        field<s32>(b48, 0x14) = field<s32>(b48, 0x4);
        field<s32>(b48, 0x18) = field<s32>(b48, 0x8);
        rotateY((sead::Vector3f*)b48, mRailAngle);
        mPosition.setAdd(mPosition, *(sead::Vector3f*)b48);
        field<f32>(b48, 0x10) *= mRollParam->mBounceRate;
        rotateY((sead::Vector3f*)((s32)b48 + 16), mRailAngle);
        mVelocity.x = field<f32>(b48, 0x10);
        mVelocity.y = field<f32>(b48, 0x14);
        mVelocity.z = field<f32>(b48, 0x18);
    }
}

// False if the boulder leaves the rail or has no point left.
bool ObjGoroIwa::goToNextPoint()
{
    mSegmentStart = mSegmentEnd;
    s32 pointIndex = mPointIndex + 1;
    mPointIndex = pointIndex;
    Rail* rail = mRail;
    s32 ptrNum = rail->mPoints.mPtrNum;
    if (pointIndex != ptrNum) {
        RailPoint** p = rail->mPoints.ptrs();
        if (p && (u32)ptrNum > (u32)pointIndex) {
            RailPoint* point = p[pointIndex];
            if (point) {
                mSegmentEnd = point->mPosition;
                mIsGoingDown = !(mSegmentStart.y - 1.0f > mSegmentEnd.y) ? 0 : 1;
                s32 args = point->mArgs[0];
                if (args == 0) {
                    mRailDirection.setSub(mSegmentEnd, mSegmentStart);
                    mRailDirection.y = 0.0f;
                    mRailDirection.normalize();
                    mRailAngle = angleOf(mRailDirection);
                    mAcceleration = 0.0f;
                } else if (args == 1) {
                    mStateMachine.change(cState_Free);
                }
                return true;
            }
        }
        mIsDead = true;
    } else {
        mPointIndex = 0;
        mStateMachine.change(cState_Free);
    }
    return false;
}

void ObjGoroIwa::enterRailTrail()
{
    sead::Vector3f pointPosition;
    f32 x;
    Rail* rail = mRail;
    s32 pointIndex = mPointIndex;
    RailPoint** p = rail->mPoints.ptrs();
    if (p && (u32)rail->mPoints.mPtrNum > (u32)pointIndex) {
        RailPoint* point = p[pointIndex];
        if (point) {
            mIsVisible = true;
            mModel->setVisible(true);
            mCollider->mIsEnabled = true;
            mShadow->setVisible(true);
            if (mIsOutOfRange && mIsVisible) {
                mModel->setVisible(false);
                mShadow->setVisible(false);
                endTwinkle(true);
            }
            f32 x5 = point->mPosition.x;
            f32 y = point->mPosition.y;
            f32 z = point->mPosition.z;
            pointPosition.x = x5;
            pointPosition.y = y;
            pointPosition.z = z;
            mSegmentEnd.x = x5;
            mSegmentEnd.y = pointPosition.y;
            mSegmentEnd.z = pointPosition.z;
            mIsGoingDown = mSegmentEnd.y < mSegmentStart.y - 1.0f ? 1 : 0;
            mCounter = 0;
            mRailDirection.setSub(pointPosition, mSegmentStart);
            mRailDirection.y = 0.0f;
            mRailDirection.normalize();
            mRailAngle = angleOf(mRailDirection);
            return;
        }
    }
    mIsDead = true;
}

void ObjGoroIwa::restart()
{
    endTwinkle(false);
    const RailPoint* point = pointOf(mRail, 0);
    if (point == NULL) {
        mIsDead = true;
        return;
    }
    mIsStill = true;
    sead::Vector3f start = point->mPosition;
    start.y += mRadius;
    mPrevPosition = start;
    mPosition = start;
    mSegmentStart = start;
    mPointIndex = 1;
    if ((u16)mArgs[2] != 0) {
        mStateMachine.change(cState_Wait2);
        return;
    }
    mStateMachine.change(cState_RailTrail);
    if ((u16)mArgs[3] != 0) {
        mWaitsForPlayer = true;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    } else {
        sead::Vector3f velocity;
        velocity.setMul(mRailDirection, mRollParam->mStartSpeed);
        mVelocity = velocity;
    }
}

void ObjGoroIwa::breakApart()
{
    s32 handle[2];
    Actor* actor;
    xlink::EventELink* id;
    xlink::EventELink* event = NULL;
    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
    if (!effects) {
        id = event;
    } else {
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), effects, "Break");
        event = ((xlink::HandleELink*)handle)->mEvent;
        id = (xlink::EventELink*)((xlink::HandleELink*)handle)->mId;
    }
    if (event && (u32)event->mId == (u32)(s32)id) event->setPosition(&mPosition);
    endTwinkle(false);
    ((EventPlayerHost&)*this).playBreak();
    if ((u16)mArgs[1] != 1 || !isSphereInView(sWorldRenderer, &mPosition, 3.0f)) {
        mStateMachine.change(cState_Invisible);
        return;
    }
    dropRupees(actor);
    setFlag(0, true);
    mIsDead = true;
}

bool ObjGoroIwa::onMoveContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MojCubeBreak) {
            MojCubeBreak* mojCubeBreak = sead::DynamicCast<MojCubeBreak>(actor);
            if (mojCubeBreak) {
                mojCubeBreak->breakApart();
                return true;
            }
        }
    }
    s32 isAccepted = onContact(contact);
    if ((lsl(1, contact->mAttribute & 0x1F) & 7) != 0 || contact->mNormal.y > 0.707f) {
        mVelocity.y = 0.0f;
        mGroundNormal = contact->mNormal;
        if (mIsVisible && (s32)((u32)(contact->mAttribute & 0x7E0) >> 5) != 0xB && contact->mDepth > 0.19f) {
            s32 actorId2 = getActorId();
            if (actorId2 != cActorId_ObjGoroIwa) {
                playSE(sead::SafeString("SE_IronBall_LAND_L"), NULL);
            } else {
                SoundHandle sound2;
                playSE(sead::SafeString("SE_GoroIwa_LAND"), &sound2);
                if (sound2.isAttached()) {
                    f32 landVolume = contact->mDepth * 5.0f;
                    if (landVolume > 1.0f) landVolume = 1.0f;
                    sound2.setVolume(0, landVolume);
                }
            }
        }
        CollisionBody* collisionBody = mCollisionBody;
        if (collisionBody) collisionBody->mIsEnabled = true;
    }
    if (touchesLava()) mLavaY = contact->mPosition.y;
    if (contact->mNormal.y < 0.1f) {
        mIsWallHit = true;
        mWallNormal = contact->mNormal;
        if (mIsVisible && contact->mDepth > 0.06f && !mIsStill) {
            SoundHandle sound3;
            playSEAt("SE_GoroIwa_HIT_WALL", &contact->mPosition, &sound3);
            if (sound3.isAttached()) {
                f32 wallVolume = contact->mDepth * 10.0f;
                if (wallVolume > 1.0f) wallVolume = 1.0f;
                sound3.setVolume(0, wallVolume);
            }
        }
    }
    return isAccepted;
}

bool ObjGoroIwa::onHit(ContactInfo* contact)
{
    sead::Vector3f middle2;
    f32 x;
    if (!mIsDead) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            ActorProfile* profile = actor->mProfile;
            if (profile && profile->mId == cActorId_ObjGoroIwa) {
                ObjGoroIwa* objGoroIwa = sead::DynamicCast<ObjGoroIwa>(actor);
                if (objGoroIwa) {
                    objGoroIwa->breakApart();
                    breakApart();
                    f32 x22 = mPosition.x;
                    middle2.x = x22 + (objGoroIwa->mPosition.x - x22) * 0.5f;
                    f32 y = mPosition.y;
                    middle2.y = y + (objGoroIwa->mPosition.y - y) * 0.5f;
                    f32 z = mPosition.z;
                    middle2.z = z + (objGoroIwa->mPosition.z - z) * 0.5f;
                    playSEAt("SE_GoroIwa_BREAK_HIT_ROCK", &middle2, NULL);
                    return true;
                }
            }
        }
        if (contact->mOtherAttr) {
            s32 actorId = getActorId();
            if (actorId == cActorId_ObjGoroIwa) {
                HitKind hitKind = contact->mOtherAttr->mHitKind;
                if (hitKind == cHitKind_Hammer || hitKind == cHitKind_Bomb) {
                    breakApart();
                    playSE(sead::SafeString("SE_GoroIwa_BREAK"), NULL);
                    return true;
                }
            }
        }
        if (!mHit->add(mHitAttr, contact) || !startHookShotReturn(contact)) return false;
        return true;
    }
    return false;
}

void ObjGoroIwa::calc()
{
    bool isVisible;
    f32 x;
    mStartDelay--;
    if (mIsOutOfRange) {
        mIsOutOfRange = false;
        isVisible = mIsVisible;
        mModel->setVisible(isVisible);
        mCollider->mIsEnabled = isVisible;
        mShadow->setVisible(isVisible);
        if (mIsVisible) startTwinkle();
    }
    mHit->clear();
    if (mCollider->mIsEnabled) {
        checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x160C, NULL, NULL);
        s32 hitCooldown = mHitCooldown;
        if (hitCooldown != 0) {
            mHitCooldown = hitCooldown - 1;
        } else {
            HitInfo* hit = mHit;
            if (hit->mKindMask != 0) {
                HitKind kind = hit->mKind;
                if (kind == cHitKind_Sword) {
                    sPlayerMgr->startSwordRecoil(&mPosition, false, 0.4f);
                    mHitCooldown = 0x16;
                } else if (kind == cHitKind_Net) {
                    sPlayerMgr->startNetRecoil(&mPosition, 0.4f);
                    mHitCooldown = 0x16;
                }
            }
        }
    }
    mStateMachine.execute();
    if (!mIsStopped) {
        move();
        ActorModel* model = mModel;
        if (model->mIsVisible) {
            model->mFlags |= 0x40000000;
            makeRotation(&model->mMatrix, &mRotation);
            ActorModel* model2 = mModel;
            model2->mFlags |= 0x40000000;
            model2->mMatrix.m[0][3] = mPosition.x;
            model2->mMatrix.m[1][3] = mPosition.y;
            model2->mMatrix.m[2][3] = mPosition.z;
            mModel->updateMatrix();
            if (mTwinkleState == 2) {
                ActorModel* model3 = mModel;
                model3->mFlags |= 0x40000000;
                xlink::EventELink* event = mTwinkleEffect.mEvent;
                if (event && event->mId == mTwinkleEffect.mId) event->setMatrix(&model3->mMatrix);
            }
        }
        if (mShadow->isVisible()) mShadow->followActor();
    }
}

// A boulder falls and collides only every other frame; new boulders take turns with the frame they start on.
void ObjGoroIwa::move()
{
    s32 b1054[3];
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z4;
    f32 z5;
    f32 y;
    f32 z;
    mPrevRollPosition = mPosition;
    s32 actorId = getActorId();
    if (actorId == cActorId_ObjGoroIwa) {
        s32 v = !mMovesThisFrame ? 1 : 0;
        mMovesThisFrame = v;
        if (v != 0) goto L1B;
    }
    mLastMovePosition = mPosition;
L1B:;
    ObjGoroIwaParam* rollParam = mRollParam;
    f32 x = mVelocity.y - rollParam->mGravity;
    f32 x2 = -rollParam->mMaxFallSpeed;
    if (x < x2) x = x2;
    mVelocity.y = x;
    mPosition.x += mVelocity.x;
    mPosition.z += mVelocity.z;
    f32 x3 = mPendingFall + x;
    mPendingFall = x3;
    if (mMovesThisFrame) {
        mPosition.y += x3;
        mPendingFall = 0.0f;
        mIsWallHit = false;
    }
    if (mShape) {
        f32 x4 = sObjGoroIwaEmptyBox.mMin.x;
        y = sObjGoroIwaEmptyBox.mMin.y;
        z = sObjGoroIwaEmptyBox.mMin.z;
        f32 x5 = sObjGoroIwaEmptyBox.mMax.x;
        f32 y2 = sObjGoroIwaEmptyBox.mMax.y;
        vector.z = sObjGoroIwaEmptyBox.mMax.z;
        vector2.x = x4;
        vector2.y = y;
        vector2.z = z;
        vector.x = x5;
        vector.y = y2;
        vector3 = *&sead::Vector3f::zero;
        sead::Vector3f* vector3f = &mProfile->mShapeTable.getShape(0)->mSize;
        sead::Matrix34f* matrix34f = &mModel->mMatrix;
        mShape->setTransform(vector3f, matrix34f, &mPosition);
        if (mCollisionBody) {
            f32 x10 = mPosition.y - 0.5f;
            sead::Vector3f* vector3f2 = &mBodyShape->mPosition;
            f32 z2 = mPosition.z;
            vector3f2->x = mPosition.x;
            vector3f2->y = x10;
            vector3f2->z = z2;
            mBodyShape->update();
            mCollisionBody->mIsEnabled = false;
        }
        if (!mCollider->mIsEnabled) {
            s8 state = mStateMachine.mState;
            if (state != 4 && state != 1) goto L10D;
            if (!mMovesThisFrame || moveAndCollide(&vector3, &mShapeOffset, 0xDDF, mRadius) == 0) goto L105;
            f32 x15 = vector2.x;
            f32 x16 = vector3.x;
            if (x15 > x16) x15 = x16;
            vector2.x = x15;
            f32 y3 = vector2.y;
            f32 y4 = vector3.y;
            if (y3 > y4) y3 = y4;
            vector2.y = y3;
            f32 z3 = vector2.z;
            z4 = vector3.z;
            if (z3 > z4) z3 = z4;
            vector2.z = z3;
            f32 x17 = vector.x;
            if (x17 > x16) x16 = x17;
            vector.x = x16;
            f32 y5 = vector.y;
            if (y5 > y4) y4 = y5;
            vector.y = y4;
            z5 = vector.z;
            if (!(z5 > z4)) goto LCA;
        } else {
            bool v6 = checkHitInRoom(&vector3, mShape, NULL, 0x22, NULL, NULL);
            if (v6) {
                vector3.y = 0.0f;
                f32 x22 = vector2.x;
                f32 x23 = vector3.x;
                if (x22 > x23) x22 = x23;
                vector2.x = x22;
                f32 y6 = vector2.y;
                if (y6 > 0.0f) y6 = 0.0f;
                vector2.y = y6;
                f32 z6 = vector2.z;
                f32 z7 = vector3.z;
                if (z6 > z7) z6 = z7;
                vector2.z = z6;
                f32 x24 = vector.x;
                if (x24 > x23) x23 = x24;
                vector.x = x23;
                f32 y7 = vector.y;
                if (!(y7 > 0.0f)) y7 = 0.0f;
                vector.y = y7;
                f32 z8 = vector.z;
                if (z8 > z7) z7 = z8;
                vector.z = z7;
            }
            field<f32>(b1054, 0x0) = 0.0f;
            field<f32>(b1054, 0x4) = 0.0f;
            field<f32>(b1054, 0x8) = 0.0f;
            if (!mMovesThisFrame || moveAndCollide((sead::Vector3f*)b1054, &mShapeOffset, 0xDDF, mRadius) == 0) goto L105;
            f32 x25 = vector2.x;
            f32 x26 = field<f32>(b1054, 0x0);
            if (x25 > x26) x25 = x26;
            vector2.x = x25;
            f32 y8 = vector2.y;
            f32 x27 = field<f32>(b1054, 0x4);
            if (y8 > x27) y8 = x27;
            vector2.y = y8;
            f32 z9 = vector2.z;
            z4 = field<f32>(b1054, 0x8);
            if (z9 > z4) z9 = z4;
            vector2.z = z9;
            f32 x28 = vector.x;
            if (x28 > x26) x26 = x28;
            vector.x = x26;
            f32 y9 = vector.y;
            if (y9 > x27) x27 = y9;
            vector.y = x27;
            z5 = vector.z;
            if (!(z5 > z4)) goto LCA;
        }
        z4 = z5;
    LCA:;
        vector.z = z4;
    L105:;
        mPosition.setAdd(mPosition, vector2);
        mPosition.setAdd(mPosition, vector);
    L10D:;
        mShape->setTransform(vector3f, matrix34f, &mPosition);
    }
}

void ObjGoroIwa::executeFall()
{
    f32 x;
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer == 0x2C && mIsVisible && !mIsOutOfRange) ((EventPlayerHost&)*this).playValley();
    ActorModel* model = mModel;
    f32 shrinkRate = mShrinkRate * (f32)(s32)timer;
    f32 modelScale = mModelScale;
    if (!(shrinkRate <= 0.0f)) modelScale = shrinkRate >= 1.0f ? 0.1f : modelScale + (0.1f - modelScale) * shrinkRate;
    model->mFlags |= 0x40000000;
    model->mScale.x = modelScale;
    model->mScale.y = modelScale;
    model->mScale.z = modelScale;
    if (shrinkRate >= 1.0f) {
        if (mPointIndex == 0) {
            restart();
            return;
        }
        mStateMachine.change(cState_Wait);
    }
    if (!mModel->mIsVisible) return;
    updateRoll();
}

void ObjGoroIwa::executeFree()
{
    s32 wallAngle;
    sead::Vector3f goalVelocity;
    f32 newAcceleration;
    if (mIsWallHit) {
        s32 actorId = getActorId();
        if (actorId == cActorId_ObjGoroIwa) {
            s32 moveAngle = angleOf(mVelocity);
            wallAngle = moveAngle - angleOf(mWallNormal);
            if ((u32)absAngle(&wallAngle) >= 0x60000000) {
                if (mModel->mIsVisible) {
                    breakApart();
                    playSE(sead::SafeString("SE_GoroIwa_BREAK"), NULL);
                }
                restart();
                return;
            }
        }
    }
    s32 actorId2 = getActorId();
    if (actorId2 == cActorId_ObjGoroNeedle) {
        f32 maxAcceleration = mRollParam->mMaxAcceleration;
        f32 acceleration = mAcceleration;
        f32 step = (maxAcceleration - acceleration) * 0.1f;
        if (!(step > 0.0f)) step = -step;
        if (step < 0.001f) {
            step = 0.001f;
        } else if (step > 3.40282347e38f) {
            step = 3.40282347e38f;
        }
        if (!(acceleration < maxAcceleration)) {
            if (!(acceleration > maxAcceleration)) goto L5F;
            newAcceleration = acceleration - step;
            if (!(newAcceleration <= maxAcceleration) && !(newAcceleration > acceleration)) goto L5E;
        } else {
            newAcceleration = acceleration + step;
            if (!(maxAcceleration <= newAcceleration) && !(acceleration > newAcceleration)) goto L5E;
        }
        mAcceleration = maxAcceleration;
        goto L5F;
    L5E:;
        mAcceleration = newAcceleration;
    L5F:;
        goalVelocity.setMul(mRailDirection, mRollParam->mMaxSpeed);
        f32 acceleration2 = mAcceleration;
        chaseRate(&mVelocity, goalVelocity, 0.1f, acceleration2, acceleration2);
    }
    if (!touchesLava()) {
        s32 flags = mContactFlags.mFlags;
        if ((flags & 0x400) != 0 || (flags & 0x800) != 0 || mPosition.y <= -10.0f) mStateMachine.change(cState_Fall);
    } else {
        mStateMachine.change(cState_Lava);
    }
    updateRoll();
}

void ObjGoroIwa::executeLava()
{
    if (mPosition.y < mLavaY - 2.5f) {
        if (mPointIndex == 0) {
            restart();
        } else {
            mStateMachine.change(cState_Wait);
        }
    } else if (mPosition.y >= mPrevPosition.y && mPosition.y > mLavaY + 1.0f) {
        mStateMachine.change(cState_Free);
    }
}

void ObjGoroIwa::executeWait()
{
    s32 counter = mCounter;
    if (counter != 0) {
        mCounter = counter - 1;
        if (counter != 1) return;
    }
    s32 pointIndex = mPointIndex + 1;
    mPointIndex = pointIndex;
    Rail* rail = mRail;
    s32 ptrNum = rail->mPoints.mPtrNum;
    if (pointIndex == ptrNum) {
        restart();
        return;
    }
    RailPoint** p = rail->mPoints.ptrs();
    if (p && (u32)ptrNum > (u32)pointIndex) {
        RailPoint* point = p[pointIndex];
        if (point) {
            mCounter = point->mArgs[1];
            return;
        }
    }
    mIsDead = true;
}

static inline void set(sead::Vector3f* vector, f32 x, f32 y, f32 z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

static Rail* railOf(s32 index)
{
    if (!sMapMgr->hasRails()) return NULL;
    const sead::PtrArrayImpl* rails = sMapMgr->getRails();
    return (u32)rails->mPtrNum > (u32)index ? (Rail*)rails->mPtrs[index] : NULL;
}

static bool isOnOtherFloor(s32 floor)
{
    const f32 cUpperFloorY = 5.0f;
    if (floor == 1) return sPlayerMgr->mPlayerPosition->y < cUpperFloorY;
    if (floor == 2) return sPlayerMgr->mPlayerPosition->y >= cUpperFloorY;
    return false;
}

ObjGoroIwa::ObjGoroIwa(ActorParam* param)
    : Actor(param),
      mModel(NULL),
      mShadow(NULL),
      mCollider(new Collider()),
      mShape(createShape(0)),
      mHit(new HitInfo()),
      mBodyShape(NULL),
      mCollisionBody(NULL),
      mRadius(0.0f),
      mRailAngle(0),
      mHitCooldown(0),
      mPointIndex(1),
      mAcceleration(0.0f),
      mPendingFall(0.0f),
      mCounter(0),
      mTwinkleState(0),
      mStartDelay(param->mArgs[2]),
      mLavaY(0.0f),
      mModelScale(1.0f),
      mShrinkRate(1.0f / 45.0f),
      mIsGoingDown(false),
      mIsVisible(true),
      mIsOutOfRange(false),
      mMovesThisFrame(true),
      mIsWallHit(false),
      mIsStopped(false),
      mIsStill(false),
      mWaitsForPlayer(false)
{
    set(&mShapeOffset, 0.0f, 0.0f, 0.0f);
    mHitDelegate = ObjGoroIwaDelegate(this, &ObjGoroIwa::onHit);
    mMoveDelegate = ObjGoroIwaDelegate(this, &ObjGoroIwa::onMoveContact);
    set(&mPrevRollPosition, 0.0f, 0.0f, 0.0f);
    set(&mLastMovePosition, 0.0f, 0.0f, 0.0f);
    set(&mGroundNormal, 0.0f, 1.0f, 0.0f);
    set(&mWallNormal, 0.0f, 0.0f, 1.0f);
    set(&mRailDirection, 0.0f, 0.0f, 1.0f);
    set(&mSegmentStart, 0.0f, 0.0f, 0.0f);
    set(&mSegmentEnd, 0.0f, 0.0f, 0.0f);
    mTwinkleEffect.mEvent = NULL;

    if ((u16)param->mArgs[1] == 1 && isFlagOn(0) || isOnOtherFloor((s32)param->mFloatArg)) {
        mIsDead = true;
        return;
    }

    mTwinkleState = (u16)param->mArgs[1] == 1;
    mModel = createModel(0, param->mArgs[1], 0, true, 0, 0);
    if (mModel == NULL) {
        mIsDead = true;
        return;
    }
    mModel->setPriority(0x74);
    mModel->mFlags |= 0x40000000;
    makeMatrixY(&mModel->mMatrix, mAngle, &mPosition);
    if (getActorId() != cActorId_ObjGoroIwa) mModelScale = 2.0f;
    set(&mModel->mScale, mModelScale, mModelScale, mModelScale);
    mModel->mFlags |= 0x40000000;

    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    mShape->mFlags |= 0x100000;
    mDefaultHitAttr = mHitAttr = getHitAttr(0);
    s32 ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, NULL, 0xFFFF);
    set(&mShapeOffset, 0.0f, 0.0f, 0.0f);
    mRadius = getShapeHalfSize(0, 1);

    s32 railIndex = param->mRails[0];
    s32 pointIndex = param->mRails[1];
    if (railIndex < 0 || pointIndex < 0) {
        mIsDead = true;
        return;
    }
    mRail = railOf(railIndex);
    const RailPoint* point = mRail != NULL ? pointOf(mRail, pointIndex) : NULL;
    if (point == NULL || point->mIsLast) {
        mIsDead = true;
        return;
    }

    mViewDistanceSq = 196.0f;
    s32 kind = 0;
    s32 actorId = getActorId();
    if (actorId == cActorId_ObjGoroIwa) {
        kind = mRail->mArgs[0];
        mShape->mAttribute = 0xA0;
        mShape->mFlags &= ~0x1F00;
        ActorStageWork* stageWork = sActorMgr->mStageWork;
        mMovesThisFrame = stageWork->mMovesNextGoroIwa;
        stageWork->mMovesNextGoroIwa = !stageWork->mMovesNextGoroIwa;
    } else if (actorId == cActorId_ObjGoroIron) {
        kind = 2;
        mShape->mAttribute = 0xE0;
        mShape->mFlags &= ~0x1F00;
    } else if (actorId == cActorId_ObjGoroNeedle) {
        kind = 3;
        createCollisionBody();
        mShape->mAttribute = 0xE0;
        mShape->mFlags &= ~0x1F00;
    }
    mRollParam = &sObjGoroIwaParams[kind];

    sead::Vector3f start = point->mPosition;
    start.y += mRadius;
    mPrevPosition = start;
    mPosition = start;
    mShape->mFlags |= 0x2000;
    mShape->mPosition = mPosition;
    mShape->update();
    mSegmentStart = start;
    mPointIndex = pointIndex + 1;
    mShadow = createShadow(0);
    if (mShadow == NULL) {
        mIsDead = true;
        return;
    }
    mShadow->followActor();
    mRotation = sIdentityQuat;

    mStateMachine.initialize(this, 7);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.registerState(cState_RailTrail, "cState_RailTrail", &ObjGoroIwa::enterRailTrail, &ObjGoroIwa::executeRailTrail, NULL);
    mStateMachine.registerState(cState_Free, "cState_Free", &ObjGoroIwa::enterFree, &ObjGoroIwa::executeFree, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjGoroIwa::enterWait, &ObjGoroIwa::executeWait, &ObjGoroIwa::exitWait);
    mStateMachine.registerState(cState_Wait2, "cState_Wait2", &ObjGoroIwa::enterWait2, &ObjGoroIwa::executeWait2, &ObjGoroIwa::exitWait2);
    mStateMachine.registerState(cState_Invisible, "cState_Invisible", &ObjGoroIwa::enterInvisible, &ObjGoroIwa::executeInvisible, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjGoroIwa::enterFall, &ObjGoroIwa::executeFall, &ObjGoroIwa::exitFall);
    mStateMachine.registerState(cState_Lava, "cState_Lava", &ObjGoroIwa::enterLava, &ObjGoroIwa::executeLava, NULL);
    if (point->mArgs[1] != 0) {
        mSegmentEnd = start;
        mPointIndex--;
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_RailTrail);
        mVelocity.setMul(mRailDirection, mRollParam->mStartSpeed);
    }

    mCalcsOutOfRange = true;
    mPrevRollPosition = mPosition;
    mLastMovePosition = mPosition;
    if ((u16)param->mArgs[3] != 0) {
        mWaitsForPlayer = true;
        set(&mVelocity, 0.0f, 0.0f, 0.0f);
    }
    mStartDelay = param->mArgs[2];
    if (mStartDelay != 0) {
        const RailPoint* firstPoint = pointOf(mRail, 0);
        if (firstPoint == NULL) {  // the wrong way around, so the way from the first point is never taken off
            f32 x = firstPoint->mPosition.x - mPosition.x;
            f32 z = firstPoint->mPosition.z - mPosition.z;
            mStartDelay -= (s32)(__builtin_sqrtf(x * x + z * z) / mRollParam->mMaxSpeed);
        }
    }
}

ObjGoroIwa::~ObjGoroIwa()
{

}
