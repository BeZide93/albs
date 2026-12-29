#include "Actor/Object/ObjBombL.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorModelKind.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjBombS.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Field/Course.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "Types.hpp"

extern u8 data_006A0BC4[];
extern s32 data_006A0BCC;
extern s32 data_006A0BD0;
extern s32 data_006A0BD4;
extern s32 data_006A0BD8;
extern s32 data_006A0BDC;
extern s32 data_006A0BE0;
extern s32 data_006A0BE4;
extern s32 data_006A0BE8;
extern u8 data_006D778C[];

void ObjBombL::onRoomLeave(s32 kind, s32 roomParity)
{
    if (getActorModelKind(getActorId()) == 0 && (u8)mStateMachine.mState == cState_Follow) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && sPlayerMgr2->isChangingRoomNextStage()) {
            moveNearPlayer();
            return;
        }
    }
    ActorBase::onRoomLeave(kind, roomParity);
}

bool ObjBombL::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (mHitInfo->add(mHitAttr, contact) && (otherAttr->mDamage != 0 || hitKind == cHitKind_HookShot || hitKind == cHitKind_Lantern || hitKind == cHitKind_Boomerang)) {
            mIsHit = true;
            return true;
        }
    }
    return true;
}

s32 ObjBombL::startAction(ActionInfo* info)
{
    s32 action;
    info->mPosition = mPosition;
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 3) {
        action = 0;
    } else {
        mStateMachine.change(cState_Follow);
        action = 0x15;
    }
    return action;
}

void ObjBombL::executeBirth()
{
    u32 time = mTimer.mTime;
    u32 duration = mTimer.mDuration;
    if (time < duration) mTimer.mTime = (s32)time + 1;
    CollisionShape* shape = mBlockCollider.mShape;
    if (shape) {
        f32 radius = field<f32>(shape, 0x64);
        s32 framesLeft = duration - mTimer.mTime;
        if (framesLeft <= 1) framesLeft = 1;
        f32 newRadius = radius + (mBlockRadius - radius) * (1.0f / (f32)framesLeft);
        field<f32>(shape, 0x64) = newRadius;
        f32 diameter = newRadius * 2.0f;
        field<f32>(shape, 0x60) = diameter;
        field<f32>(shape, 0x58) = diameter;
        mBlockCollider.mIsEnabled = true;
    }
    mRestPosition = mPosition;
    updateMove();
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Fixed);
    }
}

void ObjBombL::updateShapes()
{
    f32 z;
    f32 x;
    f32 y;
    CollisionShape* interactShape = mInteractShape;
    CollisionShapeCylinder* collisionShapeCylinder = sead::DynamicCast<CollisionShapeCylinder>(interactShape);
    if (collisionShapeCylinder) {
        z = mPosition.z;
        x = mPosition.y + mBodyHalfHeight;
        collisionShapeCylinder->mPosition.x = mPosition.x;
        collisionShapeCylinder->mPosition.y = x;
        collisionShapeCylinder->mPosition.z = z;
        collisionShapeCylinder->update();
    }
    CollisionShape* shape = mExplosionCollider.mShape;
    if (shape) {
        f32 explosionHalfHeight = mExplosionHalfHeight;
        y = mPosition.y;
        f32 z2 = mPosition.z;
        shape->mPosition.x = mPosition.x;
        shape->mPosition.y = y + explosionHalfHeight;
        shape->mPosition.z = z2;
        shape->update();
    }
    CollisionShape* shape2 = mBlockCollider.mShape;
    if (shape2) {
        f32 blockHalfHeight = mBlockHalfHeight;
        f32 y2 = mPosition.y;
        f32 z3 = mPosition.z;
        shape2->mPosition.x = mPosition.x;
        shape2->mPosition.y = y2 + blockHalfHeight;
        shape2->mPosition.z = z3;
        shape2->update();
    }
    CollisionShape* bodyShape = mBodyShape;
    if (bodyShape) {
        f32 x14 = mPosition.y + mBodyHalfHeight;
        f32 z4 = mPosition.z;
        bodyShape->mPosition.x = mPosition.x;
        bodyShape->mPosition.y = x14;
        bodyShape->mPosition.z = z4;
        mBodyShape->update();
    }
    CollisionShape* weaponShape = mWeaponShape;
    if (weaponShape) {
        f32 x19 = mPosition.y + mBodyHalfHeight;
        f32 z5 = mPosition.z;
        weaponShape->mPosition.x = mPosition.x;
        weaponShape->mPosition.y = x19;
        weaponShape->mPosition.z = z5;
        mWeaponShape->update();
    }
    mHitInfo->clear();
    mIsHit = false;
    checkHitInRoom(mBodyShape, (ContactDelegate*)&mHitDelegate, 0xC, (ContactDelegate*)&mHitFilterDelegate, NULL);
    if (mHitInfo->mKindMask != 0 && mIsHit) mStateMachine.change(cState_PreExplose);
    mHitInfo->clear();
    mIsHit = false;
    checkHitInRoom(mWeaponShape, (ContactDelegate*)&mHitDelegate, 0x1F00, (ContactDelegate*)&mHitFilterDelegate, NULL);
    if (mHitInfo->mKindMask != 0 && mIsHit) mStateMachine.change(cState_PreExplose);
}

void ObjBombL::executeFollow()
{
    sead::Vector3f toPlayer;
    f32 x;
    f32 y;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer.y = 0.0f;
    f32 x5 = toPlayer.x;
    f32 z = toPlayer.z;
    f32 distance = __builtin_sqrtf(x5 * x5 + z * z);
    if (distance <= 10.0f && !Actor::isPlayerScaled()) {
        if (distance <= 2.5f) {
            f32 speed = mSpeed;
            f32 newSpeed = speed + -speed * 0.25f;
            mSpeed = newSpeed;
            f32 x8 = toPlayer.x;
            y = toPlayer.y;
            f32 z2 = toPlayer.z;
            f32 length = __builtin_sqrtf(x8 * x8 + y * y + z2 * z2);
            if (0.0f < length) {
                f32 rate = newSpeed / length;
                toPlayer.x = x8 * rate;
                toPlayer.y = y * rate;
                toPlayer.z = z2 * rate;
            }
        } else {
            f32 speed2 = mSpeed;
            f32 newSpeed2 = speed2 + ((distance > 3.5f ? 0.1f : 0.07f * (distance - 2.5f) / 1.0f + 0.03f) - speed2) * 0.25f;
            mSpeed = newSpeed2;
            toPlayer.setMul(toPlayer, newSpeed2 * (1.0f / distance));
        }
        mVelocity.x = toPlayer.x;
        mVelocity.z = toPlayer.z;
    } else {
        mStateMachine.change(cState_Wait);
    }
    updateMove();
}

void ObjBombL::executeFixed()
{
    mRestPosition = mPosition;
    if (mBlockCollider.mShape) mBlockCollider.mIsEnabled = true;
    updateMove();
}

void ObjBombL::updateMove()
{
    sead::Vector3f groundNormal;
    sead::Vector3f sphereOffset;
    f32 y;
    f32 animSpeed;
    s32 angleToPlayer_ = getAngleToPlayer();
    Animator* animator = mAnimator;
    s32 anim = animator->mTracks->mAnim;
    if (anim == 1) {
        f32 speed = mSpeed;
        f32 frame = animator->mTracks->mFrame;
        if (speed >= 0.01f || frame >= 1.0f) {
            animSpeed = 0.5f * (speed - 0.03f) / 0.07f + 0.5f;
        } else {
            animSpeed = 0.0f;
            AnimTrack* tracks = animator->mTracks;
            if (frame != 0.0f) {
                tracks->mFrame = 0.0f;
                tracks->mIsFrameSet = true;
            }
        }
        mAnimator->mTracks->mSpeed = animSpeed;
        if (animSpeed > 0.0f) chaseRate(&mAngle, angleToPlayer_, 0, toInt((f32)sObjBombLTurnSpeed * animSpeed), 0.25f);
        if (frame < 2.0f) mHasPlayedMoveSound = false;
        if (mSpeed > 0.0f && !mHasPlayedMoveSound && mAnimator->mTracks->mFrame >= 4.0f) {
            SoundHandle moveSound;
            playSE(sead::SafeString("SE_BombL_MOVE"), &moveSound);
            if (moveSound.isAttached()) moveSound.setVolume(0, mSpeed * 10.0f);
            mHasPlayedMoveSound = true;
        }
    } else if (anim == 3) {
        AnimTrack* tracks2 = animator->mTracks;
        if (!tracks2->mIsLoop) {
            f32 frame2 = tracks2->mFrame;
            if (!(tracks2->mSpeed >= 0.0f)) {
                if (!(frame2 <= 0.0f)) goto L88;
            } else if (frame2 != tracks2->mEndFrame) {
                goto L88;
            }
            AnimRequest walkRequest(1, 4, false);
            mAnimator->play(&walkRequest);
        }
    L88:;
        u32 time = mTurnTimer.mTime;
        u32 duration = mTurnTimer.mDuration;
        u32 lastTime = time;
        if (lastTime < duration) time = (s32)time + 1;
        s32 framesLeft = duration - time;
        if (lastTime < duration) mTurnTimer.mTime = time;
        approachIn(&mAngle, angleToPlayer_, framesLeft);
    }
    updateShapes();
    if (!isOnGround()) {
        f32 velocityY = mVelocity.y - 0.0125f;
        if (velocityY < -0.25f) velocityY = -0.25f;
        mVelocity.y = velocityY;
    } else {
        if (mIsInDungeon && mGroundY - mPosition.y > 2.0f) {
            s8 state = mStateMachine.mState;
            if (state == 4 || state == 3) mStateMachine.change(cState_PreExplose);
        }
        y = mPosition.y;
        mGroundY = y;
        mPosition.y = y - 1.1920929e-7f;
        mVelocity.y = 0.0f;
    }
    mPosition.setAdd(mPosition, mVelocity);
    mPosition.setAdd(mPosition, mFloorMove);
    sphereOffset.x = 0.0f;
    sphereOffset.y = 0.8f;
    sphereOffset.z = 0.0f;
    mContactNormal.x = 0.0f;
    mContactNormal.y = 0.0f;
    mContactNormal.z = 0.0f;
    mFloorMove.x = 0.0f;
    mFloorMove.y = 0.0f;
    mFloorMove.z = 0.0f;
    if (moveAndCollide(&sphereOffset, 0xD9F, 0.8f) == 0) {
        if (!isInWater()) {
            if (isFallenOut()) mIsDead = true;
            return;
        }
    } else if (!isInWater()) {
        if (!isOnGround()) return;
        groundNormal = mContactNormal;
        groundNormal.normalize();
        mVelocity.setMulAdd(-(mVelocity.z * groundNormal.z + (mVelocity.x * groundNormal.x + mVelocity.y * groundNormal.y)), groundNormal, mVelocity);
        if ((u8)mStateMachine.mState == cState_Wait) {
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
        }
        return;
    }
    mStateMachine.change(cState_WaterDrop);
}

void ObjBombL::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 time = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = time;
    if (events) events->update(true, (f32)(u32)time);
    updateModel();
}

void ObjBombL::updateModel()
{
    sead::Vector3f scale;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    scale = mBaseScale;
    scale.setMul(scale, *mProfile->mBaseScale);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = scale;
    mModel->updateMatrix();
    mShadow->followActor();
    mShadow->updateScale();
}

void ObjBombL::enterWaterDrop()
{
    mShadow->setVisible(false);
    mFallMotion.startWaterDrop();
}

void ObjBombL::enterPreExplose()
{
    AnimRequest request(0, 0xA, false);
    mMaterialAnimator->play(&request);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    AnimRequest request2(0, 4, false);
    mAnimator->play(&request2);
    mAnimator->mTracks->mSpeed = 1.0f;
    stopSE(sead::SafeString("SE_BombL_BORN"), 0);
    playSE(sead::SafeString("SE_BombL_FUSE_START"), NULL);
}

// A bomb that got left behind when the player changes rooms is put 2.5 units behind the player.
void ObjBombL::moveNearPlayer()
{
    sead::Vector3f newPosition;
    sead::Vector3f fromPlayer;
    f32 x;
    fromPlayer.setSub(mPosition, *Actor::getPlayerPosition());
    f32 x5 = fromPlayer.x;
    f32 y = fromPlayer.y;
    f32 z = fromPlayer.z;
    if (x5 * x5 + y * y + z * z > 6.25f) {
        s32 playerAngle = *sPlayerMgr->mPlayerAngle;
        f32* sinCos = &sSinCosTable[((u32)playerAngle >> 0x18) * 4];
        f32 p2 = sinCos[2];
        f32 p3 = sinCos[3];
        newPosition.x = -(*sinCos + sinCos[1] * ((f32)(u32)(playerAngle & 0xFFFFFF) * 5.9604645e-8f));
        newPosition.y = 0.0f;
        newPosition.z = -(p2 + p3 * ((f32)(u32)(playerAngle & 0xFFFFFF) * 5.9604645e-8f));
        newPosition.setMul(newPosition, 2.5f);
        newPosition.setAdd(newPosition, *Actor::getPlayerPosition());
        mPrevPosition = newPosition;
        mPosition = newPosition;
    }
}

bool ObjBombL::onMoveContact(ContactInfo* contact)
{
    mContactNormal.setAdd(mContactNormal, contact->mNormal);
    return onContact(contact);
}

bool ObjBombL::filterHit(ContactInfo* contact)
{
    if (contact->mOtherAttr) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_EnemyBee) {
                s32 actorId2 = actor->getActorId();
                if (actorId2 != cActorId_ObjBombS) return true;
                ObjBombS* objBombS = sead::DynamicCast<ObjBombS>(actor);
                if (!objBombS) return true;
                s8 state = objBombS->mStateMachine.mState;
                if (state != 0 && state != 4 && state != 1) return true;
            }
            return false;
        }
    }
    return true;
}

bool ObjBombL::onExplosionContact(ContactInfo* contact)
{
    bool result;
    if (contact->mHasCorrection == 1) {
        result = isPlayerId(&contact->mOtherId);
        if (!result) return result;
    }
    result = true;
    return result;
}

void ObjBombL::executeHide()
{
    s32 param[178];
    f32 x;
    ((ActorParam*)param)->mProfile = (ActorProfile*)data_006D778C;
    ((ActorParam*)param)->mPosition.x = flt((s32)this);
    ((ActorParam*)param)->mPosition.y = 0.0f;
    ActorTable* actorTable = &sActorMgr->mTable;
    ActorBase** found = actorTable->findNextIf(((ActorParam*)param), actorTable->mActors);
    if (found == sActorMgr->mTable.mEnd || !found) {
        f32 id = flt(mId);
        f32 angle = flt(mAngle);
        ((ActorParam*)param)->mAngleY = 0;
        ((ActorParam*)param)->mAngleZ = 0;
        ((ActorParam*)param)->mAngleX = 0;
        ((ActorParam*)param)->mPlacementType = 0;
        ((ActorParam*)param)->mParentId = 0;
        field<s32>(((ActorParam*)param), 0x2C0) = 0;
        ((ActorParam*)param)->reset();
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjBombL);
        ((ActorParam*)param)->mRoom = -1;
        (f32&)((ActorParam*)param)->mAngleY = angle;
        ((ActorParam*)param)->mPosition = mPosition;
        (f32&)((ActorParam*)param)->mParentId = id;
        sActorMgr->requestSpawn(((ActorParam*)param));
    }
}

void ObjBombL::executeWait()
{
    mRestPosition = mPosition;
    updateMove();
}

ObjBombL::ObjBombL(ActorParam* param)
    : InteractActor(param), mShadow(createShadow(0))
{
    s32 request[177];
    f32 x;
    mModel = NULL;
    mMaterialAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    unk4B4.mDuration = 0xFFFF;
    unk4B4.mRate = 0.000015259022f;
    unk4B4.mTime = 0;
    mTurnTimer.mDuration = 0xFFFF;
    mTurnTimer.mRate = 0.000015259022f;
    mTurnTimer.mTime = 0;
    unk4D0 = 0;
    mRestPosition = param->mPosition;
    mBaseScale = param->mScale;
    mContactNormal = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mFloorMove.z = sead::Vector3f::zero.z;
    mFloorMove.x = x5;
    mFloorMove.y = y;
    mGravity = 0.0125f;
    mBodyHalfHeight = 0.0f;
    mExplosionHalfHeight = 0.0f;
    mSpeed = 0.0f;
    mGroundY = mStartPosition.y;
    mFallMotion.mActor = this;
    mFallMotion.mVelocity = &mVelocity;
    mFallMotion.mScale = &mBaseScale;
    mFallMotion.mFramesLeft = 0;
    mFallMotion.mHasSound = true;
    mFallMotion.mHasFallSound = false;
    mFallMotion.mIsLarge = false;
    mFallMotion.mPlaysValley = true;
    mBodyShape = NULL;
    mWeaponShape = NULL;
    mHitInfo = new HitInfo();
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A0BC4);
    mHitDelegate.mOwner = this;
    s32 v4 = data_006A0BCC;
    s32 v3 = data_006A0BD0;
    mHitFilterDelegate.mOwner = this;
    mHitFilterDelegate.mFunction[0] = v4;
    mHitFilterDelegate.mFunction[1] = v3;
    s32 v6 = data_006A0BD4;
    s32 v5 = data_006A0BD8;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v6;
    mMoveDelegate.mFunction[1] = v5;
    s32 v8 = data_006A0BDC;
    s32 v7 = data_006A0BE0;
    mExplosionDelegate.mOwner = this;
    mExplosionDelegate.mFunction[0] = v8;
    mExplosionDelegate.mFunction[1] = v7;
    s32 v9 = data_006A0BE4;
    field<s32>(((ActorParam*)request), 0x5C) = (s32)&mBlockDelegate;
    mBlockDelegate.mFunction[1] = data_006A0BE8;
    mBlockDelegate.mOwner = this;
    mBlockDelegate.mFunction[0] = v9;
    StageMgr* sStageMgr2 = sStageMgr;
    mIsInDungeon = (u32)(sStageMgr2->mLocation.mCourse - 9) <= 0xC ? 1 : 0;
    Course course = sStageMgr2->mLocation.mCourse;
    mIsCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle ? 1 : 0;
    mIsHit = false;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    ((ActorParam*)request)->mPosition.x = 0.0f;
    ((ActorParam*)request)->mPosition.y = 0.0f;
    ((ActorParam*)request)->mProfile = (ActorProfile*)1;
    mModel = createModel(1, 0, 0, (s32)((ActorParam*)request)->mProfile, bits(((ActorParam*)request)->mPosition.x), bits(((ActorParam*)request)->mPosition.y));
    mAnimator = new Animator(4, sEmptyString, 1);
    for (s32 i = 0; i < 4; i++) {
        mAnimator->loadResource_00169688(i, sObjBombLAnimNames[i], mProfile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    new (((ActorParam*)request)) AnimRequest(1, 0xA, false);
    mAnimator->play((AnimRequest*)((ActorParam*)request));
    mAnimator->mTracks->mSpeed = 0.0f;
    mMaterialAnimator = new Animator(2, sEmptyString, 1);
    for (s32 j = 0; j < 2; j++) {
        mMaterialAnimator->loadResource(j, sObjBombLMaterialAnimNames[j], mProfile->mModelResources[0]);
    }
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    new (((ActorParam*)request)) AnimRequest(0, 0xA, false);
    mMaterialAnimator->play((AnimRequest*)((ActorParam*)request));
    mMaterialAnimator->mTracks->mSpeed = 0.0f;
    mShadow->setVisible(true);
    updateModel();
    createInteractShape(0);
    mBodyShape = createShape(0);
    mBodyHalfHeight = getShapeHalfSize(0, 1);
    registerInteractCollider();
    mWeaponShape = createShape(3);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.initialize(this, 8);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &ObjBombL::enterHide, &ObjBombL::executeHide, NULL);
    mStateMachine.registerState(cState_Fixed, "cState_Fixed", &ObjBombL::enterFixed, &ObjBombL::executeFixed, NULL);
    mStateMachine.registerState(cState_Birth, "cState_Birth", &ObjBombL::enterBirth, &ObjBombL::executeBirth, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjBombL::enterWait, &ObjBombL::executeWait, NULL);
    mStateMachine.registerState(cState_Follow, "cState_Follow", &ObjBombL::enterFollow, &ObjBombL::executeFollow, &ObjBombL::exitFollow);
    mStateMachine.registerState(cState_WaterDrop, "cState_WaterDrop", &ObjBombL::enterWaterDrop, &ObjBombL::executeWaterDrop, NULL);
    mStateMachine.registerState(cState_PreExplose, "cState_PreExplose", &ObjBombL::enterPreExplose, &ObjBombL::executePreExplose, NULL);
    mStateMachine.registerState(cState_Explose, "cState_Explose", &ObjBombL::enterExplose, &ObjBombL::executeExplose, NULL);
    unk4B4.mDuration = 0x4650;
    unk4B4.mRate = 0.000055555556f;
    unk4B4.mTime = 0;
    CollisionShape* collisionShape = createShape(1);
    mExplosionHalfHeight = getShapeHalfSize(1, 1);
    getHitAttr(0);
    ((ActorParam*)request)->mPosition.z = flt(mId);
    s16 room = mRoom;
    (s32&)((ActorParam*)request)->mPosition.y = 0xFFFF;
    ((ActorParam*)request)->mProfile = (ActorProfile*)room;
    ((ActorParam*)request)->mPosition.x = flt((s32)&mExplosionDelegate);
    initCollider(&mExplosionCollider, collisionShape, mHitAttr, (s32*)&((ActorParam*)request)->mPosition.z, (s32)((ActorParam*)request)->mProfile, (ContactDelegate*)bits(((ActorParam*)request)->mPosition.x), bits(((ActorParam*)request)->mPosition.y));
    mExplosionCollider.mIsEnabled = false;
    HitAttr* hitAttr4 = getHitAttr(2);
    ((ActorParam*)request)->mPosition.z = flt(mId);
    s16 room2 = mRoom;
    (s32&)((ActorParam*)request)->mPosition.y = 0xFFFF;
    ((ActorParam*)request)->mProfile = (ActorProfile*)room2;
    ((ActorParam*)request)->mPosition.x = flt((s32)&mExplosionDelegate);
    initCollider(&mExplosionCollider2, collisionShape, hitAttr4, (s32*)&((ActorParam*)request)->mPosition.z, (s32)((ActorParam*)request)->mProfile, (ContactDelegate*)bits(((ActorParam*)request)->mPosition.x), bits(((ActorParam*)request)->mPosition.y));
    mExplosionCollider2.mIsEnabled = false;
    if (mIsCrossBattle) {
        mExplosionCollider.mAttr.mDamage = 16;
        mExplosionCollider2.mAttr.mDamage = 16;
    }
    HitAttr* hitAttr6 = getHitAttr(1);
    CollisionShape* collisionShape2 = createShape(2);
    collisionShape2->mFlags |= 0x10000;
    mBlockRadius = field<f32>(collisionShape2, 0x64);
    mBlockHalfHeight = getShapeHalfSize(2, 1);
    f32 x72 = field<f32>(((ActorParam*)request), 0x5C);
    ((ActorParam*)request)->mPosition.z = flt(mId);
    ((ActorParam*)request)->mProfile = (ActorProfile*)mRoom;
    ((ActorParam*)request)->mPosition.x = x72;
    (s32&)((ActorParam*)request)->mPosition.y = 0xFFFF;
    initCollider(&mBlockCollider, collisionShape2, hitAttr6, (s32*)&((ActorParam*)request)->mPosition.z, (s32)((ActorParam*)request)->mProfile, (ContactDelegate*)bits(((ActorParam*)request)->mPosition.x), bits(((ActorParam*)request)->mPosition.y));
    mBlockCollider.mIsEnabled = false;
    updateShapes();
    if (mSerial < 0) {
        if ((u16)mArgs[0] == 0) {
            mStateMachine.change(cState_Birth);
        } else {
            mStateMachine.change(cState_Fixed);
        }
    } else {
        mStateMachine.change(cState_Hide);
        ((ActorParam*)request)->mProfile = (ActorProfile*)data_006D778C;
        ((ActorParam*)request)->mPosition.x = flt((s32)this);
        ((ActorParam*)request)->mPosition.y = 0.0f;
        ActorTable* actorTable = &sActorMgr->mTable;
        ActorBase** found = actorTable->findNextIf(((ActorParam*)request), actorTable->mActors);
        if (found == sActorMgr->mTable.mEnd || !found) {
            s32 angle = mAngle;
            ((ActorParam*)request)->mAngleY = 0;
            ((ActorParam*)request)->mAngleZ = 0;
            ((ActorParam*)request)->mAngleX = 0;
            ((ActorParam*)request)->mPlacementType = 0;
            ((ActorParam*)request)->mParentId = 0;
            field<s32>(((ActorParam*)request), 0x2C0) = 0;
            ((ActorParam*)request)->reset();
            ((ActorParam*)request)->mProfile = ActorProfile::get(cActorId_ObjBombL);
            ((ActorParam*)request)->mRoom = -1;
            ((ActorParam*)request)->mAngleY = angle;
            ((ActorParam*)request)->mPosition = mPosition;
            ((ActorParam*)request)->mParentId = mId;
            field<u16>(((ActorParam*)request), 0x30) = field<u16>(this, 0x34);
            field<s32>(((ActorParam*)request), 0x32) = field<s32>(this, 0x36);
            ((ActorParam*)request)->mArgs[0] = 1;
            sActorMgr->requestSpawn(((ActorParam*)request));
        }
    }
}

ObjBombL::~ObjBombL()
{
    u16 flag = mFlagNums[0];
    if (flag != 0) setFlag(0, false);
}

s32 ObjBombL::getAction(ActionInfo* info)
{
    s8 state = mStateMachine.mState;
    return state == 1 || state == 3 ? 0x15 : 0;
}
