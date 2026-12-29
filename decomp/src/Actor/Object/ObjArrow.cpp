#include "Actor/Object/ObjArrow.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ArrowReaction.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MojSignboard.hpp"
#include "Actor/Object/ObjArrow_40C.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/Course.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "Types.hpp"

extern s32 data_006A0AD0;
extern s32 data_006A0AD4;
extern s32 data_006A0B50;
extern s32 data_006A0B54;
extern u8 data_006A0B60[];

bool ObjArrow::onMaterialContact(ContactInfo* contact)
{
    s32 isBlocked[1];
    s32 reaction;
    s32 isCode1 = 0;
    s32 attribute = field<s32>(contact, 0x20);
    s32 material = (u32)(attribute & 0x7E0) >> 5;
    mEventPlayer.setMaterial(material);
    if ((lsl(1, attribute & 0x1F) & 2) != 0) isCode1 = 1;
    switch (material) {
    case 0:
        reaction = 4;
        goto L3B;
    case 1: case 2: case 3: case 6: case 8: case 10: case 15: case 24:
        if (isCode1 == 0) goto L3A;
        break;
    case 4:
        if (isCode1 == 0) goto L30;
        break;
    case 5: case 7: case 9: case 21: case 23:
        reaction = 3;
        goto L3B;
    case 11: case 13:
        reaction = 2;
        goto L3B;
    case 12: case 14: case 16: case 17: case 18: case 19: case 20:
        goto L30;
    case 22: default:
        goto L3A;
    }
    reaction = 5;
    goto L3B;
L30:;
    reaction = 1;
    goto L3B;
L3A:;
    reaction = 0;
L3B:;
    field<u8>(isBlocked, 0x0) = 0;
    react((bool*)isBlocked, (ArrowReaction)reaction, contact);
    return field<s8>(isBlocked, 0x0);
}

void ObjArrow::enterFall()
{
    s32 newEffect[2];
    if (mHasHitEffect) {
        if (!mEventPlayer.mEffects) {
            mHitEffect.mEvent = NULL;
            mHitEffect.mId = 0;
        } else {
            xlink::EventELink* event = mHitEffect.mEvent;
            if (event && event->mId == mHitEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), mEventPlayer.mEffects, "ReactInvalid");
            mHitEffect = (*(xlink::HandleELink*)newEffect);
        }
        xlink::EventELink* event2 = mHitEffect.mEvent;
        if (event2 && event2->mId == mHitEffect.mId) event2->setPosition(&mPosition);
    }
    mFallTimer.mDuration = 0x3C;
    mFallTimer.mRate = 0.016666668f;
    mFallTimer.mTime = 0;
    mSpinSpeed = 24.0f;
    stopSE(sead::SafeString("SE_Arrow_FLY"), 0);
    mShadow->setVisible(false);
}

void ObjArrow::enterMove()
{
    s16 kind = mArgs[0];
    if (kind == 0 || kind == 4) {
        makeVector(&mVelocity, mAngle, 0.030000001f);
        mVelocity.y = 0.0f;
    }
    SoundHandle flySound;
    playSE(sead::SafeString("SE_Arrow_FLY"), &flySound);
    if (flySound.isAttached() && kind != 0 && kind != 4) {
        if (kind == 1) {
            flySound.setVolume(0, 0.7f);
            flySound.setPitch_0025B824(1.1f);
            playSE(sead::SafeString("SE_EN_AW_SHOT"), NULL);
        } else {
            flySound.setVolume(0, 0.15f);
            flySound.setPitch_0025B824(1.1f);
            playSE(sead::SafeString("SE_OBJ_AW_SHOT"), NULL);
        }
    }
}

void ObjArrow::enterWait()
{
    mCollider.mIsEnabled = false;
    mShadow->setVisible(false);
    EasedValue* pushOut = mPushOut;
    pushOut->mFrom = 0.0f;
    pushOut->mTo = 1.0f;
    pushOut->mStep = 0.06666667f;
    pushOut->mValue = 0.0f;
    pushOut->mProgress = 0.0f;
    EasedValue* pushOut2 = mPushOut;
    pushOut2->mValue = pushOut2->mFrom;
    pushOut2->mProgress = 0.0f;
    mWaitPosition = mPosition;
}

void ObjArrow::executeEraseFall()
{
    u32 time2;
    u32 time = mEraseTimer.mTime;
    u32 duration = mEraseTimer.mDuration;
    if (time >= duration) mIsDead = true;
    if ((s32)mStateMachine.mTimer == 1 && mCollider.mIsEnabled) mCollider.mIsEnabled = false;
    if (time < duration) {
        time2 = (s32)time + 1;
        mEraseTimer.mTime = time2;
    } else {
        time2 = mEraseTimer.mTime;
    }
    mModel->mAlpha = (f32)(s32)(duration - time2) * 0.125f;
    if (mEraseTimer.mTime >= mEraseTimer.mDuration) mIsDead = true;
    updateFall();
    updateModel();
}

void ObjArrow::enterStick()
{
    s32 newEffect[2];
    if (mHasHitEffect) {
        if (!mEventPlayer.mEffects) {
            mHitEffect.mEvent = NULL;
            mHitEffect.mId = 0;
        } else {
            xlink::EventELink* event = mHitEffect.mEvent;
            if (event && event->mId == mHitEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), mEventPlayer.mEffects, "ReactInvalid");
            mHitEffect = (*(xlink::HandleELink*)newEffect);
        }
        xlink::EventELink* event2 = mHitEffect.mEvent;
        if (event2 && event2->mId == mHitEffect.mId) event2->setPosition(&mPosition);
    }
    mShadow->setVisible(false);
    mStickAngle = mAngle;
    mModelOffsetZ -= 0.35f;
    stopSE(sead::SafeString("SE_Arrow_FLY"), 0);
    playSE(sead::SafeString("SE_Arrow_STICK"), NULL);
}

void ObjArrow::executeEraseStick()
{
    if ((s32)mStateMachine.mTimer == 1 && mCollider.mIsEnabled) mCollider.mIsEnabled = false;
    u32 time = mEraseTimer.mTime;
    u32 duration = mEraseTimer.mDuration;
    u32 lastTime = time;
    if (lastTime < duration) time = (s32)time + 1;
    s32 framesLeft = duration - time;
    if (lastTime < duration) mEraseTimer.mTime = time;
    mModel->mAlpha = (f32)framesLeft * 0.125f;
    if (mEraseTimer.mTime >= mEraseTimer.mDuration) mIsDead = true;
    updateModel();
}

void ObjArrow::updateStickVibration()
{
    u32 timer = mStateMachine.mTimer;
    s32 stickAngle = mStickAngle;
    if ((s32)timer <= 0x2A) {
        s32 v = (s32)(((s64)0x55555556 * (s32)timer) >> 32);
        s32 swing = v - (v >> 0x1F);
        f32 swingRate = (f32)(s32)(swing - (swing << 2) + timer) * 0.33333334f;
        s32 amplitude = toInt((f32)(s32)(0x2A - timer) * 0.023809524f * 11930464.0f * 40.0f);
        s32 rising = toInt((f32)amplitude * swingRate);
        s32 falling = toInt((1.0f - swingRate) * (f32)amplitude);
        stickAngle = (s32)(swing - (swing + ((u32)swing >> 0x1F) & ~1)) == 0 ? (swingRate > 0.5f ? stickAngle + falling : stickAngle + rising) : (swingRate <= 0.5f ? stickAngle - rising : stickAngle - falling);
    }
    mAngle = stickAngle;
}

void ObjArrow::updateShape(sead::Vector3f* position)
{
    sead::Vector3f center;
    sead::Vector3f tail;
    sead::Vector3f head;
    sead::Vector3f vector;
    sead::Vector3f sum;
    f32 x;
    f32 y;
    f32 z = mShapeSize.z;
    makeVector(&tail, mAngle, -0.1f - z);
    tail.y = 0.0f;
    makeVector(&head, mAngle, z + -0.1f);
    head.y = 0.0f;
    tail.setAdd(tail, *position);
    head.setAdd(head, *position);
    y = tail.y;
    sead::Vector3f* vector3f = &mShape->mStart;
    f32 z2 = tail.z;
    f32 x17 = head.x;
    f32 y2 = head.y;
    f32 z3 = head.z;
    f32 x18 = mShapeSize.x;
    vector3f->x = tail.x;
    vector3f->y = y;
    vector3f->z = z2;
    field<f32>(vector3f, 0xC) = x17;
    field<f32>(vector3f, 0x10) = y2;
    field<f32>(vector3f, 0x14) = z3;
    field<f32>(vector3f, 0x18) = x18;
    CollisionShapeCapsule* shape = mShape;
    sum.setAdd(tail, head);
    vector = sum;
    center.setDiv(vector, 2.0f);
    shape->mPosition = center;
}

void ObjArrow::executeEraseMove()
{
    if ((s32)mStateMachine.mTimer == 1 && mCollider.mIsEnabled) mCollider.mIsEnabled = false;
    mPosition.setAdd(mPosition, mVelocity);
    u32 time = mEraseTimer.mTime;
    u32 duration = mEraseTimer.mDuration;
    if (time < duration) {
        time = (s32)time + 1;
        mEraseTimer.mTime = time;
    }
    if (time >= duration) mIsDead = true;
    updateModel();
}

void ObjArrow::updateModel()
{
    sead::Matrix34f matrix;
    sead::Matrix33f rotation;
    sead::Vector3f position;
    position = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &position);
    f32 modelOffsetZ = mModelOffsetZ;
    ActorModel* model2 = mModel;
    matrix.m[0][0] = model2->mMatrix.m[0][0];
    matrix.m[0][1] = model2->mMatrix.m[0][1];
    matrix.m[0][2] = model2->mMatrix.m[0][2];
    matrix.m[0][3] = model2->mMatrix.m[0][1] * 0.0f + model2->mMatrix.m[0][2] * modelOffsetZ + (model2->mMatrix.m[0][3] + model2->mMatrix.m[0][0] * 0.0f);
    matrix.m[1][0] = model2->mMatrix.m[1][0];
    matrix.m[1][1] = model2->mMatrix.m[1][1];
    matrix.m[1][2] = model2->mMatrix.m[1][2];
    matrix.m[1][3] = model2->mMatrix.m[1][1] * 0.0f + model2->mMatrix.m[1][2] * modelOffsetZ + (model2->mMatrix.m[1][3] + model2->mMatrix.m[1][0] * 0.0f);
    matrix.m[2][0] = model2->mMatrix.m[2][0];
    matrix.m[2][1] = model2->mMatrix.m[2][1];
    matrix.m[2][2] = model2->mMatrix.m[2][2];
    matrix.m[2][3] = model2->mMatrix.m[2][1] * 0.0f + model2->mMatrix.m[2][2] * modelOffsetZ + (model2->mMatrix.m[2][3] + model2->mMatrix.m[2][0] * 0.0f);
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    copyMatrix(&model3->mMatrix, &matrix);
    updateShape(&position);
    mShape->update();
    mModel->updateMatrix();
    makeRotationXYZ(&rotation, 0, mAngle, 0);
    mShadow->setRotation(&rotation);
    mShadow->followActor();
}

void ObjArrow::enterEraseFall()
{
    mShadow->setVisible(false);
    mEraseTimer.mDuration = 8;
    mEraseTimer.mRate = 0.125f;
    mEraseTimer.mTime = 0;
    stopSE(sead::SafeString("SE_Arrow_FLY"), 0);
}

void ObjArrow::enterEraseMove()
{
    mEraseTimer.mDuration = 8;
    mEraseTimer.mRate = 0.125f;
    mEraseTimer.mTime = 0;
}

void ObjArrow::enterEraseStick()
{
    s32 newEffect[2];
    if (mHasHitEffect) {
        if (!mEventPlayer.mEffects) {
            mHitEffect.mEvent = NULL;
            mHitEffect.mId = 0;
        } else {
            xlink::EventELink* event = mHitEffect.mEvent;
            if (event && event->mId == mHitEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), mEventPlayer.mEffects, "ReactInvalid");
            mHitEffect = (*(xlink::HandleELink*)newEffect);
        }
        xlink::EventELink* event2 = mHitEffect.mEvent;
        if (event2 && event2->mId == mHitEffect.mId) event2->setPosition(&mPosition);
    }
    mShadow->setVisible(false);
    mEraseTimer.mDuration = 8;
    mEraseTimer.mRate = 0.125f;
    mEraseTimer.mTime = 0;
    stopSE(sead::SafeString("SE_Arrow_FLY"), 0);
    playSE(sead::SafeString("SE_Arrow_STICK"), NULL);
}

bool ObjArrow::isInRange()
{
    bool result = Actor::isInRange();
    if (!result) mIsDead = true;
    return result;
}

// What the arrow does with what it touched: isBlocked becomes true when it can't go on.
void ObjArrow::react(bool* isBlocked, ArrowReaction reaction, ContactInfo* contact)
{
    sead::Vector3f newPosition;
    sead::Vector3f vector;
    sead::Vector3f pushBack;
    sead::Vector3f direction;
    f32 y;
    f32 z;
    f32 x;
    s32 v = 1;
    mWallMaterial = (u32)(contact->mAttribute & 0x7E0) >> 5;
    *isBlocked = v;
    if (reaction == cArrowReaction_Delete) {
        mIsDead = v;
    } else {
        if (reaction == cArrowReaction_Stick) {
            direction = mVelocity;
            direction.normalize();
            pushBack.setMul(direction, contact->mDepth);
            vector = pushBack;
            newPosition.setSub(mPosition, vector);
            f32 x12 = newPosition.x;
            y = newPosition.y;
            z = newPosition.z;
            mPosition.x = x12;
            mPosition.y = y;
            mPosition.z = z;
            mStickPosition.x = x12;
            mStickPosition.y = y;
            mStickPosition.z = z;
            mStateMachine.change(cState_Stick);
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            return;
        }
        v = 0;
        if (reaction == cArrowReaction_PassThrough) {
            *isBlocked = v;
        } else {
            if (reaction == cArrowReaction_Erase) {
                mStateMachine.change(cState_EraseMove);
                return;
            }
            if (reaction == cArrowReaction_Reflect) {
                startReflect(&contact->mNormal);
                mStateMachine.change(cState_Fall);
                stopSE(sead::SafeString("SE_Arrow_FLY"), 0);
                SoundHandle sound;
                playSE(sead::SafeString("SE_Arrow_REFLECT"), &sound);
                if (sound.isAttached()) {
                    s16 kind = mArgs[0];
                    if (kind != 0 && kind != 4) {
                        if (kind == 1) {
                            sound.setVolume(0, 0.7f);
                        } else {
                            sound.setVolume(0, 0.3f);
                        }
                    }
                }
                return;
            }
            if (reaction == cArrowReaction_EraseStick) {
                mStateMachine.change(cState_EraseStick);
                mVelocity.x = 0.0f;
                mVelocity.y = 0.0f;
                mVelocity.z = 0.0f;
            }
        }
    }
}

void ObjArrow::updateFall()
{
    f32 spinSpeed = mSpinSpeed * 0.982f;
    mSpinSpeed = spinSpeed;
    s32 angle = mAngle;
    f32 x2 = spinSpeed * 11930465.0f;
    mAngle = !mIsSpinReversed ? (s32)(s64)(x2) + angle : angle - (s32)(s64)(x2);
    f32 velocityY = mVelocity.y - 0.1f;
    mVelocity.y = velocityY;
    if (velocityY < -0.3f) velocityY = -0.3f;
    mVelocity.y = velocityY;
    mVelocity.setAdd(mVelocity, mAcceleration);
    mPosition.setAdd(mPosition, mVelocity);
}

void ObjArrow::startReflect(sead::Vector3f* normal)
{
    sead::Vector3f newAcceleration;
    sead::Vector3f newVelocity;
    sead::Vector3f slowed;
    sead::Vector3f pushBack2;
    sead::Vector3f wallNormal;
    sead::Vector3f direction;
    sead::Vector3f reflected;
    sead::Vector3f pushBack;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z;
    f32 x = normal->x;
    f32 y = normal->y;
    wallNormal.z = normal->z;
    wallNormal.x = x;
    wallNormal.y = y;
    wallNormal.y = 0.0f;
    wallNormal.normalize();
    direction = mVelocity;
    direction.y = 0.0f;
    direction.normalize();
    f32 x10 = direction.x;
    f32 x11 = wallNormal.x;
    f32 y2 = direction.y;
    f32 y3 = wallNormal.y;
    z = direction.z;
    f32 z2 = wallNormal.z;
    f32 turnRate = (1.0f - (x10 * x11 + y2 * y3 + z * z2)) * 0.5f;
    if (turnRate < 0.0f) {
        turnRate = 0.0f;
    } else if (turnRate > 1.0f) {
        turnRate = 1.0f;
    }
    f32 power = 0.96f + turnRate * 0.04f;
    if (power < 0.0f) {
        power = 0.0f;
    } else if (power > 1.0f) {
        power = 1.0f;
    }
    f32 x14 = power;
    f32 normalSpeed = x11 * x10 + y3 * y2 + z2 * z;
    if (!(normalSpeed > 0.0f)) normalSpeed = -normalSpeed;
    pushBack.setMul(wallNormal, normalSpeed * 2.0f);
    vector2 = pushBack;
    pushBack2.setAdd(vector2, direction);
    reflected = pushBack2;
    reflected.normalize();
    mIsSpinReversed = direction.z * wallNormal.x - direction.x * wallNormal.z <= 0.0f ? 0 : 1;
    slowed.setMul(reflected, x14);
    vector = slowed;
    newVelocity.setMul(vector, 0.043f);
    f32 z3 = newVelocity.z;
    mVelocity.x = newVelocity.x;
    mVelocity.z = z3;
    mVelocity.y = 1.3f;
    f32 x33 = mVelocity.x;
    mAcceleration.z = z3;
    mAcceleration.x = x33;
    mAcceleration.y = 0.0f;
    newAcceleration.setMul(mAcceleration, 0.006f);
    mAcceleration = newAcceleration;
}

bool ObjArrow::onContact(ContactInfo* contact)
{
    sead::Vector3f isBlocked2;
    s32 isBlocked[1];
    sead::Vector3f pushBack;
    f32 y;
    s32 reaction;
    s32 actorId2;
    f32 x;
    s8 state = mStateMachine.mState;
    if (state != 5 || !(mVelocity.y < 0.0f)) {
        if (state != 2 && state != 3 && state != 4 && state != 5 && state != 6) {
            u16 attribute = contact->mAttribute;
            if ((attribute & 0x1F) == 6) {
                s32 material = (u32)(attribute & 0x7E0) >> 5;
                if (material == 0xF || material == 0x18) return false;
            }
            s32 v2 = attribute & 0x1F;
            s32 v3 = 4;
            if (v2 == v3) {
                v2 = attribute & 0x7E0;
                v3 = 0x160;
            }
            if (v2 != v3) {
                s32 otherId = contact->mOtherId;
                mHitActorId = otherId;
                Actor* actor = sActorMgr->mTable.findById(otherId);
                if ((contact->mOtherFlags & 32) != 0) mHasHitEffect = false;
                if (mHasHitEffect) mEventPlayer.setMaterial((u32)(contact->mAttribute & 0x7E0) >> 5);
                if (actor) {
                    s32 actorId = actor->getActorId();
                    if (actorId == cActorId_MojLavaUp && (contact->mAttribute & 0x7E0) == 0x1A0) {
                        if (!mWasInLava) goto L96;
                        goto LA6;
                    }
                }
                field<u8>(isBlocked, 0x0) = 0;
                switch ((u32)(contact->mOtherFlags & 0x700) >> 8) {
                case 1:
                    reaction = 0;
                    break;
                case 2:
                    reaction = 3;
                    break;
                case 3:
                    reaction = 1;
                    break;
                case 4:
                    reaction = 2;
                    break;
                case 5:
                    reaction = 5;
                    break;
                case 0: default:
                    if (!actor) return false;
                    actorId2 = actor->getActorId();
                    if (actorId2 == cActorId_ObjSandPillar || actorId2 == cActorId_MassHammerStopDark || actorId2 == cActorId_MassHammerStopLight || actorId2 == cActorId_MojSignboard || actorId2 == cActorId_MojSignboardRental || actorId2 == cActorId_MojDoorKey) {
                        mStateMachine.change(cState_EraseStick);
                        return true;
                    }
                    mHitActorPosition = actor->mPosition;
                    return onMaterialContact(contact);
                }
                react((bool*)isBlocked, (ArrowReaction)reaction, contact);
                return field<s8>(isBlocked, 0x0);
            }
            if (mWasInLava) goto LA6;
        L96:;
            mLavaNormal = contact->mNormal;
            mLavaPosition = contact->mPosition;
        LA6:;
            mIsInLava = true;
            return false;
        }
    } else {
        y = contact->mNormal.y;
        f32 normalY = y;
        if (!(y > 0.0f)) y = -y;
        if (y >= 0.1f) {
            if (!(normalY < 0.0f)) {
                mStateMachine.change(cState_EraseFall);
            } else {
                mShadow->setVisible(false);
                mIsDead = true;
            }
        } else {
            f32 x18 = mAcceleration.x;
            f32 z = mAcceleration.z;
            f32 accelerationSize = __builtin_sqrtf(x18 * x18 + z * z);
            f32 x20 = mVelocity.x;
            f32 z2 = mVelocity.z;
            f32 speed = __builtin_sqrtf(x20 * x20 + z2 * z2);
            f32 x22 = contact->mNormal.z * accelerationSize;
            mAcceleration.x = contact->mNormal.x * accelerationSize;
            mAcceleration.z = x22;
            f32 x23 = contact->mNormal.z * speed;
            mVelocity.x = contact->mNormal.x * speed;
            mVelocity.z = x23;
            pushBack.setMul(contact->mNormal, contact->mDepth);
            isBlocked2 = pushBack;
            mPosition.setAdd(mPosition, isBlocked2);
        }
    }
    return false;
}

void ObjArrow::checkCollision()
{
    s32 query2[15];
    s32 query[15];
    s32 blankQuery[11];
    sead::Vector3f backOffset;
    s32 r5;
    f32 x;
    s32 y;
    s32 z;
    makeVector(&backOffset, mAngle, 0.15f);
    backOffset.y = 0.0f;
    f32 x5 = -backOffset.x;
    f32 x6 = -backOffset.z;
    backOffset.x = x5;
    backOffset.z = x6;
    backOffset.y = 0.1f;
    field<s32>(blankQuery, 0x0) = 0;
    field<s32>(blankQuery, 0x4) = 0;
    field<s32>(blankQuery, 0x8) = 0;
    field<s32>(blankQuery, 0x10) = (u32)-1 >> 16 | r5 & (-0x10000);
    field<s32>(blankQuery, 0xC) = 0;
    field<s32>(blankQuery, 0x14) = 0xFF;
    field<s32>(blankQuery, 0x18) = 0;
    field<s32>(blankQuery, 0x1C) = 0;
    field<s32>(blankQuery, 0x20) = 0;
    field<f32>(blankQuery, 0x24) = 0.0f;
    field<u8>(blankQuery, 0x28) = 0;
    field<u8>(blankQuery, 0x29) = 1;
    memcpy(query, blankQuery, 0x2A);
    field<f32>(query, 0x2C) = 0.1f;
    s32 x7 = bits(sead::Vector3f::zero.x);
    y = bits(sead::Vector3f::zero.y);
    z = bits(sead::Vector3f::zero.z);
    field<s32>(query, 0x1C) = (s32)&mPosition;
    field<s32>(query, 0x20) = (s32)&mPrevPosition;
    field<s32>(query, 0x0) = (s32)&mPosition;
    field<s32>(query, 0x30) = x7;
    field<s32>(query, 0x34) = y;
    field<s32>(query, 0x38) = z;
    field<f32>(query, 0x30) = x5;
    field<f32>(query, 0x34) = 0.1f;
    field<f32>(query, 0x38) = x6;
    field<s32>(query, 0x4) = (s32)&mListenerDelegate;
    s32 id = mId;
    field<s32>(query, 0x14) = 0xDDF;
    field<s32>(query, 0xC) = id;
    field<u16>(query, 0x10) = (u16)mRoom;
    field<s32>(query, 0x18) = (s32)mHitAttr;
    sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f);
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 3 && state != 4 && state != 5 && state != 6) {
        field<s16>(blankQuery, 0x10) = -1;
        field<s32>(blankQuery, 0x0) = 0;
        field<s32>(blankQuery, 0x4) = 0;
        field<s32>(blankQuery, 0x8) = 0;
        field<s32>(blankQuery, 0xC) = 0;
        field<s32>(blankQuery, 0x14) = 0xFF;
        field<s32>(blankQuery, 0x18) = 0;
        field<s32>(blankQuery, 0x1C) = 0;
        field<s32>(blankQuery, 0x20) = 0;
        field<f32>(blankQuery, 0x24) = 0.0f;
        field<u8>(blankQuery, 0x28) = 0;
        field<u8>(blankQuery, 0x29) = 1;
        memcpy(query2, blankQuery, 0x2A);
        field<f32>(query2, 0x2C) = 0.1f;
        s32 x12 = bits(sead::Vector3f::zero.x);
        s32 y2 = bits(sead::Vector3f::zero.y);
        s32 z2 = bits(sead::Vector3f::zero.z);
        field<s32>(query2, 0x1C) = (s32)&mPosition;
        field<s32>(query2, 0x20) = (s32)&mPrevPosition;
        field<s32>(query2, 0x0) = (s32)&mPosition;
        field<s32>(query2, 0x30) = x12;
        field<s32>(query2, 0x34) = y2;
        field<s32>(query2, 0x38) = z2;
        field<f32>(query2, 0x30) = 0.0f;
        field<f32>(query2, 0x34) = 0.1f;
        field<f32>(query2, 0x38) = 0.0f;
        field<s32>(query2, 0x4) = (s32)&mListenerDelegate;
        s32 id2 = mId;
        field<s32>(query2, 0x14) = 0xDDF;
        field<s32>(query2, 0xC) = id2;
        field<u16>(query2, 0x10) = (u16)mRoom;
        field<s32>(query2, 0x18) = (s32)mHitAttr;
        sCollisionMgr->checkSphere((SphereSweepQuery*)query2, 0xFF, 2.0f, 4.0f);
    }
}

void ObjArrow::calc()
{
    sead::Vector3f inward;
    sead::Vector3f upCross;
    s32 newEffect[2];
    sead::Vector3f sideCross;
    sead::Vector3f front;
    sead::Matrix34f effectMatrix;
    sead::Vector3f up;
    sead::Vector3f side;
    sead::Vector3f effectUp;
    f32 x;
    if (!mIsDead) {
        s32 id = 0;
        mWasInLava = mIsInLava;
        mIsInLava = id;
        mStateMachine.execute();
        if (!mWasInLava && mIsInLava) {
            xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
            xlink::EventELink* event = (xlink::EventELink*)id;
            if (effects) {
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), effects, "IntoLavaUpSide");
                event = ((xlink::HandleELink*)newEffect)->mEvent;
                id = ((xlink::HandleELink*)newEffect)->mId;
            }
            inward.setMul(mLavaNormal, -1.0f);
            f32 x13 = inward.x;
            f32 y = inward.y;
            f32 z = inward.z;
            front.x = x13;
            front.y = y;
            front.z = z;
            if (event && event->mId == id) {
                up.x = 0.0f;
                up.y = 1.0f;
                up.z = 0.0f;
                f32 dot = x13 * 0.0f + y * 1.0f + z * 0.0f;
                if (!(dot > 0.0f)) dot = -dot;
                if (dot > 0.999f) {
                    up.x = 1.0f;
                    up.y = 0.0f;
                }
                crossProduct(&sideCross, &up, &front);
                side = sideCross;
                side.normalize();
                crossProduct(&upCross, &front, &side);
                effectUp = upCross;
                effectUp.normalize();
                effectMatrix.m[0][0] = side.x;
                effectMatrix.m[1][0] = side.y;
                effectMatrix.m[2][0] = side.z;
                effectMatrix.m[0][1] = effectUp.x;
                effectMatrix.m[1][1] = effectUp.y;
                effectMatrix.m[2][1] = effectUp.z;
                effectMatrix.m[0][2] = front.x;
                effectMatrix.m[1][2] = front.y;
                effectMatrix.m[2][2] = front.z;
                effectMatrix.m[0][3] = mLavaPosition.x;
                effectMatrix.m[1][3] = mLavaPosition.y;
                effectMatrix.m[2][3] = mLavaPosition.z;
                event->setMatrix(&effectMatrix, 1.0f);
            }
        }
        u32 time = mFallTimer.mTime;
        if (time < mFallTimer.mDuration) mFallTimer.mTime = (s32)time + 1;
        if (!mModel->mIsVisible) mIsDead = true;
    }
}

bool ObjArrow::onHit(ContactInfo* contact)
{
    s32 isBlocked[1];
    s32 reaction;
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 3 && state != 4 && state != 5 && state != 6) {
        if ((lsl(1, contact->mAttribute & 0x1F) & 0xD80) == 0) {
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            if ((contact->mOtherFlags & 32) != 0) mHasHitEffect = false;
            if (mHasHitEffect) mEventPlayer.setMaterial((u32)(contact->mAttribute & 0x7E0) >> 5);
            field<u8>(isBlocked, 0x0) = 0;
            switch ((u32)(contact->mOtherFlags & 0x700) >> 8) {
            case 1:
                reaction = 0;
                break;
            case 2:
                reaction = 3;
                break;
            case 3:
                reaction = 1;
                break;
            case 4:
                reaction = 2;
                break;
            case 5:
                reaction = 5;
                break;
            case 0: default:
                if ((u16)mArgs[0] == 1 && contact->mOtherId == mParentId) return false;
                if (actor) {
                    s32 actorId = actor->getActorId();
                    if (actorId == cActorId_ObjSandPillar || actorId == cActorId_MassHammerStopDark || actorId == cActorId_MassHammerStopLight || actorId == cActorId_MojSignboard || actorId == cActorId_MojSignboardRental || actorId == cActorId_MojDoorKey) {
                        mStateMachine.change(cState_EraseStick);
                        return true;
                    }
                }
                return onMaterialContact(contact);
            }
            react((bool*)isBlocked, (ArrowReaction)reaction, contact);
            return field<s8>(isBlocked, 0x0);
        }
        return true;
    }
    return false;
}

void ObjArrow::executeFall()
{
    sead::Vector3f shrunkShadowScale;
    sead::Vector3f shadowScale;
    f32 x;
    if (mFallTimer.mTime >= mFallTimer.mDuration) mIsDead = true;
    if ((s32)mStateMachine.mTimer == 16) mShadow->setVisible(true);
    u32 time = mFallTimer.mTime;
    if (time <= 0xF) {
        shadowScale.x = 1.0f;
        shadowScale.z = 1.0f;
        shadowScale.y = 5.0f;
        mShadow->setScale(&shadowScale);
    } else {
        f32 scaleRate = 1.0f - (f32)(u32)((s32)time - 0xF) * 0.022222223f;
        if (scaleRate < 0.001f) {
            scaleRate = 0.001f;
        } else if (scaleRate > 1.0f) {
            scaleRate = 1.0f;
        }
        shrunkShadowScale.x = scaleRate;
        shrunkShadowScale.y = 1.0f;
        shrunkShadowScale.z = scaleRate;
        shrunkShadowScale.y = 5.0f;
        mShadow->setScale(&shrunkShadowScale);
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        model->mScale.x = scaleRate;
        model->mScale.y = 1.0f;
        model->mScale.z = scaleRate;
    }
    updateFall();
    if (mStateMachine.mTimer >= 0xF0) {
        mIsDead = true;
    } else {
        if (mVelocity.y < 0.0f) checkCollision();
        if (!mIsDead) updateModel();
    }
}

void ObjArrow::executeMove()
{
    s32 b54[16];
    f32 x;
    s16 kind = mArgs[0];
    if (kind == 0 || kind == 4) {
        makeVector((sead::Vector3f*)((s32)b54 + 0x34), mAngle, 0.3f);
        field<f32>(b54, 0x38) = 0.0f;
        s32 v3 = field<s32>(b54, 0x3C);
        field<s32>(b54, 0x0) = field<s32>(b54, 0x34);
        field<f32>(b54, 0x4) = 0.0f;
        field<s32>(b54, 0x8) = v3;
        ((sead::Vector3f*)((s32)b54 + 0x28))->setSub(*(sead::Vector3f*)b54, mVelocity);
        copy<3>((void*)((s32)b54 + 0x18), (void*)((s32)b54 + 0x28));
        ((sead::Vector3f*)((s32)b54 + 0x24))->setMul(*(sead::Vector3f*)((s32)b54 + 0x18), 0.3f);
        copy<3>((void*)((s32)b54 + 0xC), (void*)((s32)b54 + 0x24));
        mVelocity.setAdd(mVelocity, *(sead::Vector3f*)((s32)b54 + 0xC));
    }
    mPosition.setAdd(mPosition, mVelocity);
    if ((u16)mArgs[0] == 0) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
        f32 offsetX = mPosition.x - playerPosition->x;
        f32 offsetZ = mPosition.z - playerPosition->z;
        if (offsetX * offsetX + offsetZ * offsetZ < 25.0f) {
            sead::Vector3f* prevCarryMove = sPlayerMgr2->getPrevCarryMove();
            mPosition.y += prevCarryMove->y;
        }
    }
    u32 timer = mStateMachine.mTimer;
    if (timer >= 0xF0) {
        mIsDead = true;
    } else {
        if (!mSkipsCollision) {
            checkCollision();
        } else if ((s32)timer > 2) {
            mSkipsCollision = false;
            checkCollision();
        }
        if (!mIsDead) updateModel();
    }
}

void ObjArrow::executeWait()
{
    sead::Vector3f newPosition;
    sead::Vector3f offset;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f direction;
    sead::Vector3f pushed;
    EasedValue* pushOut = mPushOut;
    pushOut->mValue = stepEaseOut(&pushOut->mProgress, pushOut->mFrom, pushOut->mTo, pushOut->mStep);
    makeVector(&direction, mAngle, 0.15f);
    direction.y = 0.0f;
    pushed.setMul(direction, mPushOut->mValue);
    vector = pushed;
    offset.setMul(vector, 1.25f);
    vector2 = offset;
    newPosition.setAdd(mWaitPosition, vector2);
    mPosition = newPosition;
    if ((s32)mStateMachine.mTimer == 0x3C) {
        mStateMachine.change(cState_Move);
        mCollider.mIsEnabled = true;
        mShadow->setVisible(true);
    }
    updateModel();
}

ObjArrow::ObjArrow(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f backOffset2;
    s32 createArg[15];
    s32 ownerId;
    sead::Vector3f backOffset;
    H3dModel* models;
    ObjArrow* objArrow;
    CollisionShapeCapsule* shape;
    s32 v26;
    s32 v27;
    Course course;
    CollisionShapeCapsule* shape2;
    s32 v2 = data_006A0AD0;
    s32 v = data_006A0AD4;
    mListenerDelegate.mListener = &((ObjArrow_40C&)*this);
    mListenerDelegate.mFunction[0] = v2;
    mListenerDelegate.mFunction[1] = v;
    mStateMachine.mOwner = NULL;
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A0B60);
    mModel = NULL;
    mShadow = NULL;
    mShape = NULL;
    mHitActorId = 0;
    mHitActorPosition = *&sead::Vector3f::zero;
    mStickPosition = *&sead::Vector3f::zero;
    mIsSpinReversed = false;
    mFallTimer.mTime = 0;
    mFallTimer.mDuration = 0;
    mFallTimer.mRate = 1.0f;
    mAcceleration = *&sead::Vector3f::zero;
    mHitEffect.mEvent = NULL;
    mSpinSpeed = 0.0f;
    mModelOffsetZ = 0.0f;
    mStickAngle = 0;
    mPushOut = NULL;
    mEraseTimer.mTime = 0;
    mEraseTimer.mDuration = 0;
    mEraseTimer.mRate = 1.0f;
    mWaitPosition = *&sead::Vector3f::zero;
    mHasHitEffect = true;
    mShapeSize = *&sead::Vector3f::zero;
    mWasInLava = false;
    mIsInLava = false;
    mLavaNormal = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mLavaPosition.z = sead::Vector3f::zero.z;
    mLavaPosition.x = x;
    mLavaPosition.y = y;
    mSkipsCollision = false;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjArrow::enterWait, &ObjArrow::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &ObjArrow::enterMove, &ObjArrow::executeMove, NULL);
    mStateMachine.registerState(cState_EraseMove, "cState_EraseMove", &ObjArrow::enterEraseMove, &ObjArrow::executeEraseMove, NULL);
    mStateMachine.registerState(cState_EraseStick, "cState_EraseStick", &ObjArrow::enterEraseStick, &ObjArrow::executeEraseStick, NULL);
    mStateMachine.registerState(cState_Stick, "cState_Stick", &ObjArrow::enterStick, &ObjArrow::executeStick, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjArrow::enterFall, &ObjArrow::executeFall, NULL);
    mStateMachine.registerState(cState_EraseFall, "cState_EraseFall", &ObjArrow::enterEraseFall, &ObjArrow::executeEraseFall, NULL);
    s16 kind = param->mArgs[0];
    void* pushOut = operator new(0x1C);
    if (pushOut) {
        field<f32>(pushOut, 0x8) = 0.06666667f;
        field<f32>(pushOut, 0x0) = 0.0f;
        field<f32>(pushOut, 0x4) = 1.0f;
        field<f32>(pushOut, 0xC) = 0.0f;
        field<f32>(pushOut, 0x10) = 0.0f;
        field<s32>(pushOut, 0x14) = 0;
        field<s32>(pushOut, 0x18) = 0;
    }
    mPushOut = (EasedValue*)pushOut;
    mShapeSize = sObjArrowShapeSize;
    CollisionShape* collisionShape = createShape(0);
    s32 v5 = kind;
    s32 v6 = 0;
    mShape = sead::DynamicCast<CollisionShapeCapsule>(collisionShape);
    if (v5 != v6) {
        v5 = kind;
        v6 = 4;
    }
    if (v5 == v6) {
        mShadow = createShadow(0);
        if (kind == 0) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            mPosition.y = playerPosition->y + 0.8f;
        }
        makeVector(&backOffset, mAngle, 0.3f);
        backOffset.y = 0.0f;
        mPosition.setSub(mPosition, backOffset);
        makeVector(&mVelocity, mAngle, 0.3f);
        mVelocity.y = 0.0f;
        PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
        if (kind != 4) {
            models = modelResources->mModels[11];
        } else {
            HitAttr* hitAttr = getHitAttr(1);
            mHitAttr = hitAttr;
            mDefaultHitAttr = hitAttr;
            models = (H3dModel*)modelResources->getItemModel(0, (u8)(u16)param->mArgs[1], 0);
        }
    } else {
        if (kind != 1) {
            if (kind != 2 && kind != 3) goto L239;
            mShadow = createShadow(0);
            makeVector(&mVelocity, mAngle, 0.2f);
            mVelocity.y = 0.0f;
            HitAttr* hitAttr5 = getHitAttr(1);
            mHitAttr = hitAttr5;
            mDefaultHitAttr = hitAttr5;
            new (((ModelCreateArg*)createArg)) ModelCreateArg((ModelData*)sPlayerObjectMgr->mModelResources->mModels[11]);
            mModel = createActorModel(((ModelCreateArg*)createArg));
            if (kind == 2) {
                mSkipsCollision = true;
                goto L1F6;
            }
            makeVector(&backOffset2, mAngle, 0.15f);
            backOffset2.y = 0.0f;
            mPosition.setSub(mPosition, backOffset2);
            mStateMachine.change(cState_Wait);
            goto L239;
        }
        mShadow = createShadow(1);
        mShapeSize = sObjArrowEnemyShapeSize;
        mModelOffsetZ = -0.3f;
        f32 floatArg = param->mFloatArg;
        s32 angle = mAngle;
        if (floatArg == 0.0f) floatArg = 0.2f;
        makeVector(&mVelocity, angle, floatArg);
        mVelocity.y = 0.0f;
        HitAttr* hitAttr3 = getHitAttr(1);
        mHitAttr = hitAttr3;
        mDefaultHitAttr = hitAttr3;
        s32 parentId = param->mParentId;
        if (parentId == 0) {
            models = sPlayerObjectMgr->mModelResources->mModels[11];
        } else {
            Actor* actor6 = sActorMgr->mTable.findById(parentId);
            if (!actor6) {
                mIsDead = true;
                goto L264;
            }
            ActorProfile* profile = actor6->mProfile;
            if (!profile) {
                objArrow = this;
                mIsDead = true;
                return;
            }
            ModelResource* modelResources2 = profile->mModelResources[0];
            if (!modelResources2) goto L1F6;
            s16 modelIndex = param->mArgs[1];
            models = (u32)modelResources2->mModels.mPtrNum > (u32)modelIndex ? (H3dModel*)modelResources2->mModels.unsafeAt(modelIndex) : NULL;
        }
    }
    new (((ModelCreateArg*)createArg)) ModelCreateArg((ModelData*)models);
    mModel = createActorModel(((ModelCreateArg*)createArg));
L1F6:;
    mStateMachine.change(cState_Move);
L239:;
    shape = mShape;
    field<u16>(((ModelCreateArg*)createArg), 0x4) = 0xE0;
    shape->mAttribute = 0xE0;
    shape2 = mShape;
    shape2->mFlags |= 0x2000;
    v26 = data_006A0B50;
    v27 = data_006A0B54;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v26;
    mHitDelegate.mFunction[1] = v27;
    ownerId = mId;
    initCollider(&mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
    makeVector(&mCollider.mAttr.mAttackDirection, param->mAngleY, 1.0f);
    mCollider.mAttr.mAttackDirection.y = 0.0f;
    course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) mCollider.mAttr.mDamage = 2;
    updateModel();
L264:;
    objArrow = this;
}

ObjArrow::~ObjArrow()
{

}
