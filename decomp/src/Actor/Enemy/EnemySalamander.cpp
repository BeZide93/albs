#include "Actor/Enemy/EnemyHitSlide.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemySalamander.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_00698DFC[];
extern s32 data_00698E04;
extern s32 data_00698E08;

void EnemySalamander::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
}

// Turns around if the point lies ahead.
void EnemySalamander::turnAwayFrom(f32 x, f32 y, f32 z)
{
    sead::Vector3f toPosition;
    s32 forward[8];
    s32 position[4];
    f32 x16;
    f32 x17;
    f32 x18;
    f32 x19;
    f32 x3;
    field<f32>(position, 0x0) = x;
    field<f32>(position, 0x4) = y;
    field<f32>(position, 0x8) = z;
    field<f32>(position, 0xC) = x3;
    field<f32>(forward, 0x10) = x16;
    field<f32>(forward, 0x14) = x17;
    field<f32>(forward, 0x18) = x18;
    field<f32>(forward, 0x1C) = x19;
    toPosition.setSub(*(sead::Vector3f*)position, mPosition);
    f32 x7 = toPosition.x;
    f32 y2 = toPosition.y;
    f32 z2 = toPosition.z;
    field<f32>(forward, 0x0) = 0.0f;
    field<f32>(forward, 0x4) = 0.0f;
    field<f32>(forward, 0x8) = 1.0f;
    makeVector((sead::Vector3f*)forward, mMoveAngle, 1.0f);
    field<f32>(forward, 0x4) = 0.0f;
    if (x7 * field<f32>(forward, 0x0) + y2 * 0.0f + z2 * field<f32>(forward, 0x8) > 0.0f) mMoveAngle += (s32)(s32)0x80000000;
}

void EnemySalamander::updateWobble()
{
    s32 wobbleFrames = mWobbleFrames;
    if (wobbleFrames > 0) {
        mWobbleFrames = wobbleFrames - 1;
        f32 scale = 1.0f;
        if (wobbleFrames - 1 < 0x18 && wobbleFrames - 1 > 0) {
            s32 wobbleAngle = ((s32)(wobbleFrames - ((s32)(wobbleFrames + ((u32)(wobbleFrames - 1 >> 0x1F) >> 0x1D)) - 1 & ~7)) - 1) * 0xFFFFFF << 5;
            f32* p = &sSinCosTable[((u32)wobbleAngle >> 0x18) * 4];
            scale = 1.0f + (*p + p[1] * ((f32)(u32)(wobbleAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.05f;
        }
        mModelScale.x = scale;
        mModelScale.y = 1.0f / scale;
        mModelScale.z = scale;
    }
}

EnemyBase* EnemySalamander::onFocusPrepare()
{
    mStateMachine.change(cState_PreAppeal);
    EnemyBase::onFocusPrepare();
    return this;
}

void EnemySalamander::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 kindOffset = (u8)reaction;
    s32 kindRange = 0x1E;
    if (kindOffset != kindRange) {
        kindOffset = (u8)reaction - 0xE;
        kindRange = 3;
    }
    if ((u32)kindOffset <= (u32)kindRange || reaction == cRT_DrinkPurple) {
        if (mLife > 0) {
            playAnim(8, -1, 0);
        } else {
            playAnim(9, -1, 0);
            setAnimSpeed(1.0f);
            playMaterialAnim(2, 0);
            setMaterialAnimFrame(0.0f);
            setMaterialAnimSpeed(1.0f);
            Animator* flameAnim = mFlameAnim;
            if (flameAnim) flameAnim->mTracks->mSpeed = 0.0f;
        }
        u32 time = mHitCounter.mTime;
        if (time < mHitCounter.mDuration) mHitCounter.mTime = (s32)time + 1;
    }
    if (mLife > 0 && !mIsBurning) {
        if (!isFrozen()) {
            changeMaterialAnim(0, false);
            setMaterialAnimFrame(getMaterialAnimFrameMax() - 1.0f);
            setMaterialAnimSpeed(1.0f);
            updateMaterialAnim(0);
        }
        Animator* flameAnim2 = mFlameAnim;
        if (flameAnim2) flameAnim2->mTracks->mSpeed = 0.0f;
    }
}

void EnemySalamander::onFocusEnd()
{
    mIsFocused = false;
    EnemyBase::onFocusEnd();
}

void EnemySalamander::onFocusStart()
{
    mIsFocused = true;
    EnemyBase::onFocusStart();
}

EnemyReactionKind EnemySalamander::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s8 kind = damage->mKind;
    if (reaction != cRT_AttackBack) {
        if ((kind == 5 || kind == 8) && mAttack->mAttr.mElement == 1) {
            if (sPlayerMgr) {
                s32 hitAngle = angleOf(mHit->mDirection);
                sPlayerMgr->damageWithFire(false, hitAngle, -mAttack->mAttr.mDamage, 0.6f);
            }
        } else if (kind == 0xB) {
            s32 state = (u8)mStateMachine.mState;
            if (state == 0) {
                playSE(sead::SafeString("SE_Salamander_FireExtinction"), NULL);
                state = (u8)mStateMachine.mState;
                if (state == 0) goto L42;
            }
            if ((u8)state != 2) return cRT_None;
        L42:;
            mHitSlide.start(8, 0.25f, 0.0f);
            mStateMachine.changeTo(cState_Wind);
            mHitCounter.mDuration = 5;
            mHitCounter.mRate = 0.2f;
            mHitCounter.mTime = 0;
        } else {
            if (kind == 2 && mAttack->mAttr.mElement == 1) {
                if ((u8)mStateMachine.mState == cState_Walk00) {
                    playSE(sead::SafeString("SE_Salamander_FireExtinction"), NULL);
                    mHitSlide.start(8, 0.25f, 0.0f);
                    mHitCounter.mDuration = 5;
                    mHitCounter.mRate = 0.2f;
                    mHitCounter.mTime = 0;
                }
                mIsBurning = false;
            } else {
                if (mAttack->mAttr.mElement == 1) {
                    mWobbleFrames = 0x18;
                    startInvalidEffect(mHit);
                    playSE(sead::SafeString("SE_PL_Sword_HIT_EN_BOUNCE"), NULL);
                    return cRT_None;
                }
                if (damage->mElement == 1 && kind != 0xF) {
                    if ((u8)mStateMachine.mState != cState_Walk01) return cRT_None;
                    mStateMachine.change(cState_Ignition);
                    return cRT_None;
                }
            }
            if ((u8)mStateMachine.mState != cState_PreBurn || mLife <= 0) {
                EnemyReactionKind weakerReaction = shiftKnockBack((EnemyReactionKind)(u8)reaction, -1, 1);
                mStatus |= 128;
                return weakerReaction;
            }
        }
    }
    return cRT_None;
}

void EnemySalamander::calc()
{
    s32 b28[2];
    if (mIsAppealing) mKeepsCameraFocus = true;
    bool isActive = updateDamage();
    if (isActive) {
        if (mDiesNext) {
            mDiesNext = false;
            mStateMachine.changeTo(cState_Die);
        }
        s8 state = mStateMachine.mState;
        if (state != 6 && state != 7 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        stopFall(&mVelocity.y);
        applyGravity(&mVelocity.y, true, getGravity());
        move();
        updateCollision();
        s8 state2 = mStateMachine.mState;
        if (state2 == 0 || state2 == 2) {
            b28[0] = mMoveAngle - mAngle;
            clampAngle((s32*)b28, (s32)(s32)0xEAAAAAAA, 0x15555555);
            chaseRate(&mJointCallback.mHipAngle, b28[0], 0xB60B6, 0x38E38E3, 0.05f);
            chaseRate(&mJointCallback.mTail1Angle, mJointCallback.mHipAngle, 0xB60B6, 0x38E38E3, 0.1f);
            chaseRate(&mJointCallback.mTail2Angle, mJointCallback.mTail1Angle, 0xB60B6, 0x38E38E3, 0.15f);
        }
        mFlameAnim->update();
        mFlameAnim->apply(mModel, 0);
        updateModel(NULL, 0);
        if ((mEnemyFlags & 128) != 0) {
            b28[0] = 0;
            b28[1] = 0;
            bool isSwordHit = checkHitInRoom(mBodyShape, NULL, 0x200, (ContactDelegate*)b28[0], (HitAttr*)b28[1]);
            if (isSwordHit) sPlayerMgr->startSwordRecoil(&mPosition, false, 0.6f);
            b28[0] = 0;
            b28[1] = 0;
            bool isHammerHit = checkHitInRoom(mBodyShape, NULL, 0x400, (ContactDelegate*)b28[0], (HitAttr*)b28[1]);
            if (isHammerHit) sPlayerMgr->startHammerRecoil(&mPosition, 0.6f);
        }
        updateWobble();
        ActorModel* actorModel = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
        actorModel->mFlags |= 0x90000;
    }
}

void EnemySalamander::executeDie()
{

}

// Turns by a quarter away from a wall that it has walked into.
void EnemySalamander::onCollide(ContactInfo* contact)
{
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.4f) {
        s32 normalAngle = angleOf(contact->mNormal);
        s32 moveAngle = mMoveAngle;
        s32 angleDiff = normalAngle - (moveAngle + (s32)(s32)0x80000000);
        if ((u32)(angleDiff + 0x3FFFFFFF) < 0x7FFFFFFF) {
            mMoveAngle = angleDiff >= 0 ? moveAngle + (s32)(s32)0xC0000000 : moveAngle + 0x40000000;
            mIsTurning = true;
        }
    }
    onContact(contact);
}

bool EnemySalamander::filterPush(ContactInfo* contact)
{
    f32 x;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        EnemySalamander* enemySalamander = sead::DynamicCast<EnemySalamander>(actor);
        if (enemySalamander) {
            turnAwayFrom(contact->mPosition.x, contact->mPosition.y, contact->mPosition.z);
            enemySalamander->turnAwayFrom(contact->mPosition.x, contact->mPosition.y, contact->mPosition.z);
        }
    }
    return true;
}

void EnemySalamander::executeBurn()
{
    Animator* flameAnim = mFlameAnim;
    if (flameAnim) {
        f32 frame = getAnimFrame();
        flameAnim->mTracks->mSpeed = frame / getAnimFrameMax();
    }
    if (isAnimEnd()) {
        s32 isFocused = mIsFocused;
        if (isFocused != 0) isFocused = 0xA;
        mStateMachine.change(isFocused);
    }
}

void EnemySalamander::executeWait()
{
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_PreBurn);
}

void EnemySalamander::executeWind()
{
    f32 x;
    if (mHitSlide.update()) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    }
    Animator* flameAnim = mFlameAnim;
    if (flameAnim) {
        f32 frame = getAnimFrame();
        flameAnim->mTracks->mSpeed = 1.0f - frame / getAnimFrameMax();
    }
    if (isAnimEnd()) mStateMachine.change(cState_Walk01);
}

EnemySalamander::EnemySalamander(ActorParam* param)
    : EnemyBase(param, &sEnemySalamanderParam)
{
    AnimRequest request;
    f32 x;
    sead::Heap* prevHeap;
    mHitSlide.mEnemy = this;
    mHitSlide.mTimer.mTime = 0;
    mHitSlide.mTimer.mDuration = 0;
    mHitSlide.mTimer.mRate = 1.0f;
    mHitSlide.mTurnTimer.mTime = 0;
    mHitSlide.mTurnTimer.mDuration = 0;
    mHitSlide.mTurnTimer.mRate = 1.0f;
    mHitSlide.mStartAngle = 0;
    mHitSlide.mEndVelocity.x = 0.0f;
    mHitSlide.mEndVelocity.y = 0.0f;
    mHitSlide.mEndVelocity.z = 0.0f;
    mHitSlide.mTurnsToPlayer = false;
    mStateMachine.mOwner = NULL;
    mAnimHeap.mHeap = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mHipJoint = -1;
    mJointCallback.mTail1Joint = -1;
    mJointCallback.mTail2Joint = -1;
    mJointCallback.mHipAngle = 0;
    mJointCallback.mTail1Angle = 0;
    mJointCallback.mTail2Angle = 0;
    mStateTimer.mDuration = (u32)-1 >> 16;
    mStateTimer.mRate = 0.000015259022f;
    mStateTimer.mTime = 0;
    mFireTimer.mDuration = (u32)-1 >> 16;
    mFireTimer.mRate = 0.000015259022f;
    mFireTimer.mTime = 0;
    mHitCounter.mDuration = (u32)-1 >> 16;
    mHitCounter.mRate = 0.000015259022f;
    mMoveAngle = 0;
    mHitCounter.mTime = 0;
    copy<2>((void*)mOwnCollisionDelegate.mFunction, (void*)data_00698DFC);
    mOwnCollisionDelegate.mOwner = this;
    s32 v = data_00698E04;
    mOwnPushFilterDelegate.mFunction[1] = data_00698E08;
    mOwnPushFilterDelegate.mFunction[0] = v;
    mOwnPushFilterDelegate.mOwner = this;
    mWobbleFrames = 0;
    mIsTurning = false;
    mIsBurning = true;
    mDiesNext = false;
    mHasWalked = false;
    mIsFocused = false;
    mIsAppealing = false;
    mAnimHeap.create(false);
    CollisionShape* bodyShape = mBodyShape;
    bodyShape->mFlags |= 0x2000;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    mPushFilter = (EnemyBaseDelegate*)&mOwnPushFilterDelegate;
    sead::Heap* heap = mAnimHeap.mHeap;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    createAnim(0xA);
    for (s32 i = 0; i < 0xA; i++) {
        addAnim(i, sEnemySalamanderAnimNames[i]);
    }
    startAnim();
    createMaterialAnim(3);
    for (s32 j = 0; j < 3; j++) {
        addMaterialAnim(j, sEnemySalamanderMaterialAnimNames[j]);
    }
    startMaterialAnim();
    mFlameAnim = new Animator(1, sEmptyString, 1);
    mFlameAnim->loadResource(0, "Salamander", mProfile->mModelResources[0]);
    mFlameAnim->bind(0, mModel);
    mFlameAnim->createBuffers(-1, -1, NULL);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mFlameAnim->play(&request);
    s32 tail1Joint = mModel->findJoint("tail1");
    if (tail1Joint != (s32)((u32)-1 >> 16)) {
        mJointCallback.mTail1Joint = tail1Joint;
        H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[tail1Joint];
        h3dBoneTransform->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    s32 tail2Joint = mModel->findJoint("tail2");
    if (tail2Joint != (s32)((u32)-1 >> 16)) {
        mJointCallback.mTail2Joint = tail2Joint;
        H3dBoneTransform* h3dBoneTransform2 = &mModel->mSkeletonState->mTransforms[tail2Joint];
        h3dBoneTransform2->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    s32 hipJoint = mModel->findJoint("hip");
    if (hipJoint != (s32)((u32)-1 >> 16)) {
        mJointCallback.mHipJoint = hipJoint;
        H3dBoneTransform* h3dBoneTransform3 = &mModel->mSkeletonState->mTransforms[hipJoint];
        h3dBoneTransform3->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    mMoveAngle = mAngle;
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x8000;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xB;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(cState_Walk00, "cState_Walk00", &EnemySalamander::enterWalk00, &EnemySalamander::executeWalk00, NULL);
    mStateMachine.registerState(cState_Wind, "cState_Wind", &EnemySalamander::enterWind, &EnemySalamander::executeWind, NULL);
    mStateMachine.registerState(cState_Walk01, "cState_Walk01", &EnemySalamander::enterWalk01, &EnemySalamander::executeWalk01, NULL);
    mStateMachine.registerState(cState_PreBurn, "cState_PreBurn", &EnemySalamander::enterPreBurn, &EnemySalamander::executePreBurn, NULL);
    mStateMachine.registerState(cState_Burn, "cState_Burn", &EnemySalamander::enterBurn, &EnemySalamander::executeBurn, NULL);
    mStateMachine.registerState(cState_Ignition, "cState_Ignition", &EnemySalamander::enterIgnition, &EnemySalamander::executeIgnition, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemySalamander::enterReaction, &EnemySalamander::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemySalamander::enterDie, &EnemySalamander::executeDie, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemySalamander::enterWait, &EnemySalamander::executeWait, NULL);
    mStateMachine.registerState(cState_PreAppeal, "cState_PreAppeal", &EnemySalamander::enterPreAppeal, &EnemySalamander::executePreAppeal, NULL);
    mStateMachine.registerState(cState_PostAppeal, "cState_PostAppeal", &EnemySalamander::enterPostAppeal, &EnemySalamander::executePostAppeal, NULL);
    mStateMachine.change(cState_Wait);
    updateModel(NULL, 0);
    mStunAnim = 7;
    mStunSwing = 8;
    mFloatsWhileStunned = false;
    sead::Heap* heap3 = prevHeap;
    mBodyMask &= ~8;
    if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(heap3);
}

EnemySalamander::~EnemySalamander()
{

}

void EnemyHitSlide::start(s32 frames, f32 speed, f32 endSpeed)
{
    sead::Vector3f direction;
    s32 v;
    F3 q1;
    q1 = mEnemy->takeHitWithoutReaction();
    f32 x = q1.v[0];
    f32 x2 = q1.v[1];
    f32 x3 = q1.v[2];
    direction.x = x;
    direction.y = x2;
    direction.z = x3;
    mEnemy->mVelocity.setMul(direction, speed);
    f32 x8 = endSpeed;
    mEndVelocity.setMul(direction, x8);
    if (frames == 0) x8 = 0.0f;
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = x8;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    mTurnTimer.mDuration = 4;
    mTurnTimer.mRate = 0.25f;
    mTurnTimer.mTime = 0;
    mStartAngle = mEnemy->mAngle;
}

// Returns whether it is over.
bool EnemyHitSlide::update()
{
    s32 b50[15];
    f32 turnRate;
    f32 y;
    f32 z;
    s32 playerAngle;
    f32 x;
    bool v = mEnemy->isOnWall();
    if (v) {
        sead::Vector3f* vector3f = &mEnemy->mVelocity;
        vector3f->setMul(*vector3f, 0.8f);
    }
    if (mTurnsToPlayer) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        ((sead::Vector3f*)b50)->setSub(*playerPosition, mEnemy->mPosition);
        f32 x8 = field<f32>(b50, 0x8);
        f32 x9 = field<f32>(b50, 0x0);
        if (x8 == 0.0f && x9 == 0.0f) {
            playerAngle = 0;
        } else if (!(x8 >= 0.0f)) {
            if (!(x9 >= 0.0f)) {
                if (!(x8 <= x9)) {
                    playerAngle = (s32)(s32)0xC0000000 - atanTable(x8 / x9);
                } else {
                    playerAngle = atanTable(x9 / x8) + (s32)(s32)0x80000000;
                }
            } else if (!(-x8 >= x9)) {
                playerAngle = atanTable(-x8 / x9) + 0x40000000;
            } else {
                playerAngle = (s32)(s32)0x80000000 - atanTable(x9 / -x8);
            }
        } else if (!(x9 >= 0.0f)) {
            if (!(x8 >= -x9)) {
                playerAngle = atanTable(x8 / -x9) + (s32)(s32)0xC0000000;
            } else {
                playerAngle = -atanTable(-x9 / x8);
            }
        } else if (!(x8 >= x9)) {
            playerAngle = 0x40000000 - atanTable(x8 / x9);
        } else {
            playerAngle = atanTable(x9 / x8);
        }
        u32 duration = mTurnTimer.mDuration;
        s32 v11 = playerAngle;
        if ((s32)duration != 0) {
            u32 time = mTurnTimer.mTime;
            if ((s32)time != 0) {
                turnRate = duration <= time ? 1.0f : (f32)(u32)time * mTurnTimer.mRate;
                goto L6C;
            }
        }
        turnRate = 0.0f;
    L6C:;
        lerpAngle(&mEnemy->mAngle, mStartAngle, v11, turnRate);
    }
    u32 time2 = mTimer.mTime;
    u32 duration2 = mTimer.mDuration;
    if (time2 >= duration2) {
        sead::Vector3f* velocity = &mEnemy->mVelocity;
        velocity->x = 0.0f;
        velocity->y = 0.0f;
        velocity->z = 0.0f;
        return true;
    }
    s32 framesLeft = duration2 - time2;
    if (framesLeft <= 1) framesLeft = 1;
    y = mEndVelocity.y;
    z = mEndVelocity.z;
    sead::Vector3f* vector3f2 = &mEnemy->mVelocity;
    field<f32>(b50, 0x20) = mEndVelocity.x;
    field<f32>(b50, 0x24) = y;
    field<f32>(b50, 0x28) = z;
    ((sead::Vector3f*)((s32)b50 + 0x2C))->setSub(*(sead::Vector3f*)((s32)b50 + 32), *vector3f2);
    copy<3>((void*)((s32)b50 + 16), (void*)((s32)b50 + 0x2C));
    ((sead::Vector3f*)((s32)b50 + 0x2C))->setMul(*(sead::Vector3f*)((s32)b50 + 16), 1.0f / (f32)framesLeft);
    copy<3>((void*)((s32)b50 + 4), (void*)((s32)b50 + 0x2C));
    vector3f2->setAdd(*vector3f2, *(sead::Vector3f*)((s32)b50 + 4));
    u32 time3 = mTimer.mTime;
    if (time3 < mTimer.mDuration) mTimer.mTime = (s32)time3 + 1;
    u32 time4 = mTurnTimer.mTime;
    if (time4 < mTurnTimer.mDuration) mTurnTimer.mTime = (s32)time4 + 1;
    return false;
}

F3 EnemyBase::takeHitWithoutReaction()
{
    s32 v;
    F3 q1;
    showHit(mHit, 0xC, 1, 1);
    disableAttack();
    HitInfo* hit = mHit;
    q1 = getHitDirection(&mPosition, hit, 16, hit->mLayer, &hit->mPosition, hit->mKind, (u32)hit->mSwordBits >> 0x1C);
    f32 hitDirection3 = q1.v[0];
    f32 hitDirection4 = q1.v[1];
    f32 hitDirection5 = q1.v[2];
    return pack(hitDirection3, hitDirection4, hitDirection5);
}

bool EnemyBase::changeMaterialAnim(s32 anim, bool isForced)
{
    Animator* materialAnim = mMaterialAnim;
    if (materialAnim) materialAnim = (Animator*)materialAnim->mTracks->mAnim;
    if ((u32)(s32)materialAnim != (u32)anim) {
        if (!isForced) {
            s32 status2 = mStatus;
            if (status2 << 0x14 < 0) return false;
        }
        AnimRequest animRequest(anim, 0xA, false);
        mMaterialAnim->play(&animRequest);
        EnemyReaction* reaction2 = mReaction;
        reaction2->mFlags &= ~1;
        return true;
    }
    if (!isForced) {
        s32 status = mStatus;
        if (status << 0x14 < 0) return false;
    }
    EnemyReaction* reaction = mReaction;
    reaction->mFlags &= ~1;
    return false;
}
