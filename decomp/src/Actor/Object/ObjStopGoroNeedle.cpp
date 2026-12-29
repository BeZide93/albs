#include "Actor/Object/ObjStopGoroNeedle.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/HookShotReturn.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojCubeBreak.hpp"
#include "Actor/Object/ObjGoroIwa.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays5.hpp"
#include "Types.hpp"

extern u8 data_006A2BFC[];
extern s32 data_006A2C04;
extern s32 data_006A2C08;
extern s32 data_006A2C5C;
extern s32 data_006A2C60;

void ObjStopGoroNeedle::updateRotation()
{
    sead::Quatf turn;
    sead::Vector3f axis;
    sead::Vector3f movement;
    sead::Quatf rotation;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    movement.setSub(mPosition, mLastMovePosition);
    f32 x5 = mRadius * 0.05f;
    crossProduct(&axis, &mGroundNormal, &movement);
    if (axis.normalize() == 0.0f) {
        f32 x13 = sIdentityQuat.x;
        y = sIdentityQuat.y;
        z = sIdentityQuat.z;
        turn.w = sIdentityQuat.w;
        turn.x = x13;
        turn.y = y;
        turn.z = z;
    } else {
        makeQuat(&turn, &axis, x5);
    }
    multiplyQuat(&rotation, &turn, &mRotation);
    f32 z2 = rotation.z;
    w = rotation.w;
    f32 x22 = rotation.x;
    f32 y2 = rotation.y;
    mRotation.z = z2;
    mRotation.w = w;
    mRotation.x = x22;
    mRotation.y = y2;
    f32 x23 = mRotation.x;
    f32 length = __builtin_sqrtf(w * w + x23 * x23 + y2 * y2 + z2 * z2);
    if (length > 0.0f) {
        f32 inverseLength = 1.0f / length;
        f32 x26 = mRotation.y * inverseLength;
        f32 x27 = mRotation.z * inverseLength;
        mRotation.w = w * inverseLength;
        mRotation.z = x27;
        mRotation.x = x23 * inverseLength;
        mRotation.y = x26;
    }
}

void ObjStopGoroNeedle::enterFall()
{

}

void ObjStopGoroNeedle::enterLava()
{
    s32 lavaEffect[3];
    sead::Vector3f effectPosition;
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
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)lavaEffect), effects, "Lava");
        event = ((xlink::HandleELink*)lavaEffect)->mEvent;
        id = (xlink::EventELink*)((xlink::HandleELink*)lavaEffect)->mId;
    }
    f32 x5 = mPosition.x;
    z = mPosition.z;
    f32 lavaY = mLavaY;
    if (event && (u32)event->mId == (u32)(s32)id) {
        effectPosition.x = x5;
        effectPosition.y = lavaY;
        effectPosition.z = z;
        event->setPosition(&effectPosition);
    }
    playSE(sead::SafeString("SE_OBJ_FALL_LAVA"), NULL);
}

void ObjStopGoroNeedle::enterStop()
{
    Collider* collider = mCollider;
    u8 layer = collider->mAttr.mLayer;
    u16 v = collider->mAttr.unk12;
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
    mCollider->mAttr.unk12 = v;
}

bool ObjStopGoroNeedle::onMoveContact(ContactInfo* contact)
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
    s32 result = onContact(contact);
    if ((lsl(1, contact->mAttribute & 0x1F) & 7) != 0 || contact->mNormal.y > 0.707f) {
        mVelocity.y = 0.0f;
        mGroundNormal = contact->mNormal;
        if (contact->mDepth > 0.19f) {
            SoundHandle sound;
            playSE(sead::SafeString("SE_GoroIwa_LAND"), &sound);
            if (sound.isAttached()) {
                f32 volume = contact->mDepth * 5.0f;
                if (volume > 1.0f) volume = 1.0f;
                sound.setVolume(0, volume);
            }
        }
    }
    if (touchesLava()) mLavaY = contact->mPosition.y;
    if (contact->mNormal.y < 0.1f) {
        mWallNormal = contact->mNormal;
        if (0x3D75C28F < bits(contact->mDepth)) {
            SoundHandle sound2;
            playSEAt("SE_GoroIwa_HIT_WALL", &contact->mPosition, &sound2);
            if (sound2.isAttached()) {
                f32 x16 = contact->mDepth * 10.0f;
                if (x16 > 1.0f) x16 = 1.0f;
                sound2.setVolume(0, x16);
            }
        }
    }
    return result;
}

bool ObjStopGoroNeedle::onHit(ContactInfo* contact)
{
    sead::Vector3f velocity;
    f32 x;
    s32 result;
    if (!mIsDead) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            ActorProfile* profile = actor->mProfile;
            if (profile && profile->mId == cActorId_ObjGoroNeedle && (u8)mStateMachine.mState == cState_Stop) {
                ObjGoroIwa* objGoroIwa = sead::DynamicCast<ObjGoroIwa>(actor);
                if (objGoroIwa) {
                    f32 x6 = objGoroIwa->mVelocity.x;
                    f32 y = objGoroIwa->mVelocity.y;
                    f32 z = objGoroIwa->mVelocity.z;
                    velocity.x = x6;
                    velocity.y = y;
                    velocity.z = z;
                    if (x6 * x6 + z * z < 0.00001f) {
                        velocity.setSub(mPosition, objGoroIwa->mPosition);
                        velocity.normalize();
                        velocity.setMul(velocity, 0.06f);
                    }
                    mRollDirection = velocity;
                    mRollDirection.y = 0.0f;
                    mRollDirection.normalize();
                    mVelocity.setMul(velocity, 0.3f);
                    mVelocity.y = 0.0f;
                    velocity.setMul(velocity, -0.5f);
                    objGoroIwa->mVelocity = velocity;
                    objGoroIwa->mAcceleration = 0.0f;
                    setFlag(0, true);
                    mStateMachine.change(cState_Move);
                    result = 1;
                    return result;
                }
            }
        }
        if (!mHit->add(mHitAttr, contact) || !startHookShotReturn(contact)) return false;
        result = 1;
        return result;
    }
    return false;
}

void ObjStopGoroNeedle::calc()
{
    f32 x;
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
    move();
    updateRotation();
    ActorModel* model = mModel;
    if (model && model->mIsVisible) {
        model->mFlags |= 0x40000000;
        makeRotation(&model->mMatrix, &mRotation);
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        model2->mScale.x = 2.0f;
        model2->mScale.y = 2.0f;
        model2->mScale.z = 2.0f;
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x40000000;
        model3->mMatrix.m[0][3] = mPosition.x;
        model3->mMatrix.m[1][3] = mPosition.y;
        model3->mMatrix.m[2][3] = mPosition.z;
        mModel->updateMatrix();
    }
    Shadow* shadow = mShadow;
    if (!shadow || !shadow->isVisible()) return;
    mShadow->followActor();
}

void ObjStopGoroNeedle::move()
{
    sead::Vector3f push;
    sead::Vector3f contactPush;
    sead::Vector3f minPush;
    sead::Vector3f maxPush;
    f32 y;
    mLastMovePosition = mPosition;
    f32 velocityY = mVelocity.y - 0.05f;
    if (velocityY < -0.25f) velocityY = -0.25f;
    mVelocity.y = velocityY;
    mPosition.setAdd(mPosition, mVelocity);
    if (mShape) {
        y = sObjStopGoroNeedleNoPush[0].y;
        f32 z = sObjStopGoroNeedleNoPush[0].z;
        f32 x6 = sObjStopGoroNeedleNoPush[1].x;
        f32 y2 = sObjStopGoroNeedleNoPush[1].y;
        f32 z2 = sObjStopGoroNeedleNoPush[1].z;
        minPush.x = sObjStopGoroNeedleNoPush[0].x;
        minPush.y = y;
        minPush.z = z;
        maxPush.x = x6;
        maxPush.y = y2;
        maxPush.z = z2;
        contactPush = *&sead::Vector3f::zero;
        ActorShapeParam* shape = mProfile->mShapeTable.getShape(0);
        mShape->setTransform(&shape->mSize, &mModel->mMatrix, &mPosition);
        if (mCollisionBody) {
            f32 x11 = mPosition.y - 0.5f;
            sead::Vector3f* vector3f = &mBodyShape->mPosition;
            f32 z3 = mPosition.z;
            vector3f->x = mPosition.x;
            vector3f->y = x11;
            vector3f->z = z3;
            mBodyShape->update();
        }
        if (mCollider->mIsEnabled) {
            if (checkHitInRoom(&contactPush, mShape, NULL, 0x22, NULL, NULL)) {
                contactPush.y = 0.0f;
                f32 x20 = minPush.x;
                f32 x21 = contactPush.x;
                if (x20 > x21) x20 = x21;
                minPush.x = x20;
                f32 y3 = minPush.y;
                if (y3 > 0.0f) y3 = 0.0f;
                minPush.y = y3;
                f32 z4 = minPush.z;
                f32 z5 = contactPush.z;
                if (z4 > z5) z4 = z5;
                minPush.z = z4;
                f32 x22 = maxPush.x;
                if (x22 > x21) x21 = x22;
                maxPush.x = x21;
                f32 y4 = maxPush.y;
                if (!(y4 > 0.0f)) y4 = 0.0f;
                maxPush.y = y4;
                f32 z6 = maxPush.z;
                if (z6 > z5) z5 = z6;
                maxPush.z = z5;
            }
            push.x = 0.0f;
            push.y = 0.0f;
            push.z = 0.0f;
            if (moveAndCollide(&push, &mShapeOffset, 0xDDF, mRadius) != 0) {
                f32 x27 = minPush.x;
                f32 x28 = push.x;
                if (x27 > x28) x27 = x28;
                minPush.x = x27;
                f32 y5 = minPush.y;
                f32 y6 = push.y;
                if (y5 > y6) y5 = y6;
                minPush.y = y5;
                f32 z7 = minPush.z;
                f32 z8 = push.z;
                if (z7 > z8) z7 = z8;
                minPush.z = z7;
                f32 x29 = maxPush.x;
                if (x29 > x28) x28 = x29;
                maxPush.x = x28;
                f32 y7 = maxPush.y;
                if (y7 > y6) y6 = y7;
                maxPush.y = y6;
                f32 z9 = maxPush.z;
                if (z9 > z8) z8 = z9;
                maxPush.z = z8;
            }
            mPosition.setAdd(mPosition, minPush);
            mPosition.setAdd(mPosition, maxPush);
        }
        ActorShapeParam* shape2 = mProfile->mShapeTable.getShape(0);
        mShape->setTransform(&shape2->mSize, &mModel->mMatrix, &mPosition);
    }
}

void ObjStopGoroNeedle::executeFall()
{
    f32 x;
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer == 0x2C) ((EventPlayerHost&)*this).playValley();
    ActorModel* model = mModel;
    f32 progress = (f32)(s32)timer * 0.022222223f;
    f32 scale = 1.0f;
    if (!(progress <= 0.0f)) scale = progress >= 1.0f ? 0.1f : scale + -0.9f * progress;
    model->mFlags |= 0x40000000;
    model->mScale.x = scale;
    model->mScale.y = scale;
    model->mScale.z = scale;
    if (progress >= 1.0f) mIsDead = true;
}

void ObjStopGoroNeedle::executeLava()
{
    if ((f32)(s32)mStateMachine.mTimer * 0.01f >= 2.5f) mIsDead = true;
}

void ObjStopGoroNeedle::executeMove()
{
    sead::Vector3f rollVelocity;
    s32 nextState;
    f32 x = mVelocity.x;
    f32 z = mVelocity.z;
    f32 x2 = x * x + z * z;
    if (x2 < 0.0036f) {
        f32 maxStep = 0.05f;
        if (x2 + maxStep >= 0.06f) maxStep = 0.06f - x2;
        rollVelocity.setMul(mRollDirection, 0.06f);
        chaseRate(&mVelocity, rollVelocity, 0.1f, maxStep, maxStep);
    }
    if (touchesLava()) {
        nextState = 3;
    } else {
        s32 flags = mContactFlags.mFlags;
        if ((flags & 0x400) == 0 && (flags & 0x800) == 0 && mPosition.y > -10.0f) {
            playSE2(sead::SafeString("SE_IronBall_ROLL_L"), NULL);
            return;
        }
        nextState = 2;
    }
    mStateMachine.change(nextState);
}

void ObjStopGoroNeedle::executeStop()
{

}

ObjStopGoroNeedle::ObjStopGoroNeedle(ActorParam* param)
    : Actor(param)
{
    s32 b103c;
    s32 b3c;
    f32 x;
    f32 z;
    f32 y;
    ObjStopGoroNeedle* objStopGoroNeedle;
    mModel = NULL;
    mShadow = NULL;
    mCollider = new Collider();
    mShape = createShape(0);
    mHit = new HitInfo();
    mBodyShape = NULL;
    mCollisionBody = NULL;
    mShapeOffset.x = 0.0f;
    mShapeOffset.y = 0.0f;
    mShapeOffset.z = 0.0f;
    mRadius = 0.0f;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A2BFC);
    mHitDelegate.mOwner = this;
    mMoveDelegate.mOwner = NULL;
    s32 v4 = data_006A2C5C;
    s32 v5 = data_006A2C60;
    mMoveDelegate.mFunction[0] = v4;
    mMoveDelegate.mFunction[1] = v5;
    mStateMachine.mOwner = NULL;
    unk47C = 1.0f;
    mLastMovePosition.x = 0.0f;
    mLastMovePosition.y = 0.0f;
    mLastMovePosition.z = 0.0f;
    mGroundNormal.x = 0.0f;
    mGroundNormal.y = 1.0f;
    mGroundNormal.z = 0.0f;
    mWallNormal.x = 0.0f;
    mWallNormal.y = 0.0f;
    mWallNormal.z = 1.0f;
    mRollDirection.x = 0.0f;
    mRollDirection.y = 0.0f;
    mRollDirection.z = 1.0f;
    unk4C0 = 0;
    mHitCooldown = 0;
    mLavaY = 0.0f;
    if (isFlagOn(0)) {
        objStopGoroNeedle = this;
        mIsDead = true;
    } else {
        ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
        mModel = actorModel;
        if (actorModel) {
            actorModel->setPriority(0x74);
            ActorModel* model = mModel;
            model->mFlags |= 0x40000000;
            makeMatrixY(&model->mMatrix, mAngle, &mPosition);
        }
        s32 v12 = data_006A2C04;
        s32 v13 = data_006A2C08;
        mMoveDelegate.mOwner = this;
        mMoveDelegate.mFunction[0] = v12;
        mMoveDelegate.mFunction[1] = v13;
        mContactDelegate = (ContactDelegate*)&mMoveDelegate;
        HitAttr* hitAttr = getHitAttr(0);
        mHitAttr = hitAttr;
        mDefaultHitAttr = hitAttr;
        b3c = mId;
        initCollider(mCollider, mShape, mHitAttr, &b3c, mRoom, NULL, 0xFFFF);
        f32 radius = getShapeHalfSize(0, 1);
        mRadius = radius;
        z = mPosition.z;
        f32 centerY = mPosition.y + radius;
        mPrevPosition.x = mPosition.x;
        mPrevPosition.y = centerY;
        mPrevPosition.z = z;
        mPosition.y = centerY;
        CollisionShape* shape = mShape;
        shape->mAttribute = 0xE0;
        shape->mFlags &= ~0x1F00;
        CollisionShape* shape2 = mShape;
        shape2->mFlags |= 0x2000;
        CollisionShape* shape3 = mShape;
        shape3->mPosition = mPosition;
        mShape->update();
        mBodyShape = createShape(1);
        CollisionBody* p3 = new CollisionBody();
        CollisionShape* bodyShape = mBodyShape;
        mCollisionBody = p3;
        CollisionShape* collisionShape = bodyShape;
        s32 v20 = 0;
        if ((u32)(s32)collisionShape != (u32)v20) {
            collisionShape = (CollisionShape*)p3;
            v20 = 0;
        }
        if ((u32)(s32)collisionShape == (u32)v20) {
            mIsDead = true;
        } else {
            bodyShape->mAttribute = 0xE4;
            mCollisionBody->mShape = mBodyShape;
            mCollisionBody->update();
            b103c = mId;
            mCollisionBody->setOwner(&b103c);
            mCollisionBody->mRoom = (u16)mRoom;
            sCollisionMgr->addBody(mCollisionBody, 2);
            Shadow* shadow = createShadow(0);
            mShadow = shadow;
            if (shadow) shadow->followActor();
            f32 x51 = sIdentityQuat.x;
            y = sIdentityQuat.y;
            f32 z2 = sIdentityQuat.z;
            mRotation.w = sIdentityQuat.w;
            mRotation.x = x51;
            mRotation.y = y;
            mRotation.z = z2;
            mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
            mEventPlayer.mStateNum = 4;
            mStateMachine.initialize(this, 4);
            mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjStopGoroNeedle::enterStop, &ObjStopGoroNeedle::executeStop, NULL);
            mStateMachine.registerState(cState_Move, "cState_Move", &ObjStopGoroNeedle::enterMove, &ObjStopGoroNeedle::executeMove, NULL);
            mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjStopGoroNeedle::enterFall, &ObjStopGoroNeedle::executeFall, NULL);
            mStateMachine.registerState(cState_Lava, "cState_Lava", &ObjStopGoroNeedle::enterLava, &ObjStopGoroNeedle::executeLava, NULL);
            mStateMachine.change(cState_Stop);
        }
        objStopGoroNeedle = this;
    }
}

ObjStopGoroNeedle::~ObjStopGoroNeedle()
{

}
