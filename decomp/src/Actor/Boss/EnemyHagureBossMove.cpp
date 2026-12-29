#include "Actor/Boss/EnemyHagureBossMove.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Actor/Boss/EnemyHagureBossDelegate.hpp"
#include "Actor/Boss/EnemyHagureBossHitSide.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/RotationTrackerTypes.hpp"
#include "Actor/TransformTracker.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

extern s32 data_006969C0;
extern s32 data_006969C4;
extern s32 data_006969C8;
extern s32 data_006969CC;
extern s32 data_006969D0;
extern s32 data_006969D4;
extern s32 data_006969D8;
extern s32 data_006969DC;
extern s32 data_006969E0;
extern s32 data_006969E4;
extern s32 data_006969E8;
extern s32 data_006969EC;
extern s32 data_006969F0;
extern s32 data_006969F4;
extern s32 data_00696B30;
extern s32 data_00696B34;
extern s32 data_00696B40;
extern s32 data_00696B44;
extern s32 data_00696B48;
extern s32 data_00696B4C;
extern u8 data_006EB0BC[];
extern u8 data_006F4938[];

void EnemyHagureBoss::onSwordContact(ContactInfo* contact)
{
    mSwordContact->add(contact);
}

void EnemyHagureBoss::onMoveContact(ContactInfo* contact)
{
    onCollide(contact);
}

void EnemyHagureBoss::executeFind()
{
    sead::Vector3f vector;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    vector.z = sead::Vector3f::zero.z;
    vector.x = x;
    vector.y = y;
    vector.setSub(*Actor::getPlayerPosition(), mPosition);
    updateAlpha(false);
    f32 animFrameMax3 = getAnimFrameMax();
    approachIn(&mTurnSpeed, sEnemyHagureBossFindTurnEndSpeed, toInt(animFrameMax3 - 1.0f));
    s32 v4 = angleOf(vector);
    chaseRate(&mAngle, v4, sEnemyHagureBossFindTurnMinStep, mTurnSpeed, 1.0f);
    if (isAnimEnd()) mStateMachine.change(cState_Move);
}

void EnemyHagureBoss::executeMove()
{
    f32 x;
    if (mPhase != 0) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        x = playerPosition->x - mPosition.x;
        f32 x2 = playerPosition->z - mPosition.z;
        if (x * x + x2 * x2 > 64.0f) {
            mStateMachine.change(cState_WarpS);
            return;
        }
    }
    if (Actor::isPlayerScaled() || sPlayerMgr->isPlayerState(0x67)) {
        mStateMachine.change(cState_Seek);
        return;
    }
    if (mPhase == 0) {
        if (getAnim() != 2 && getAnim() != 0x1E) {
            changeAnim(2, 0, 0);
            mShieldBody->mIsEnabled = true;
        }
        updateAlpha(false);
        mGuardFrames = 0x3C;
        mSpeed = 0.0f;
    }
    approachPlayer(false);
    if (getAnim() == 2 || getAnim() == 0x1E) {
        updateAlpha(false);
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        f32 x19 = playerPosition2->x - mPosition.x;
        f32 x20 = playerPosition2->z - mPosition.z;
        if (x19 * x19 + x20 * x20 < 6.25f) {
            mStateMachine.change(cState_Warp);
            return;
        }
        if (isAnimFrame(getAnimFrameMax()) && mGuardFrames == 0) {
            if (mPhase == 3) {
                changeAnim(1, 0xC, 0);
                return;
            }
            changeAnim(0, -1, 0);
        }
    } else {
        updateAlpha(false);
        if (mPhase == 3) {
            if (isFacingPlayer(sEnemyHagureBossAttack3Margin, false)) {
                sead::Vector3f* playerPosition3 = Actor::getPlayerPosition();
                f32 x44 = playerPosition3->x - mPosition.x;
                f32 x45 = playerPosition3->z - mPosition.z;
                if (x44 * x44 + x45 * x45 < 25.0f) {
                    if (!mSpinsNext) {
                        mStateMachine.change(cState_Attack3);
                        return;
                    }
                    mStateMachine.change(cState_Attack4);
                }
            }
        } else if (isFacingPlayer(0, false)) {
            if (mPhase < 3) {
                mHitCounter.mDuration = 0xA;
                mHitCounter.mRate = 0.1f;
                mHitCounter.mTime = 0;
            }
            if (mPhase == 2) {
                mStateMachine.change(cState_Attack2);
                return;
            }
            mStateMachine.change(cState_Attack);
        }
    }
}

void EnemyHagureBoss::executeSeek()
{
    s32 b20;
    s32 b1c;
    u32 time;
    s32 v10;
    s32 v11;
    if (mSeekStep != 0) {
        updateAlpha(true);
        u8 seekStep = mSeekStep;
        if (seekStep != 0 && seekStep != 3 && !Actor::isPlayerScaled()) {
            mStateTimer.mDuration = 0x12C;
            mStateTimer.mRate = 0.0033333334f;
            mStateTimer.mTime = 0;
            playAnim(16, 0xA, 0);
            mSeekStep = 3;
            return;
        }
    }
    u8 seekStep2 = mSeekStep;
    if (seekStep2 == 0) {
        time = mStateTimer.mTime;
        if (time >= mStateTimer.mDuration) {
            changeAnim(0xE, 0xA, 0);
            mSeekStep = 1;
            return;
        }
    } else {
        if (seekStep2 == 1) {
            if (getAnimFrame() >= 60.0f) mAngle = sEnemyHagureBossSeekTurnSpeed + mAngle;
            if (!isAnimEnd()) return;
            changeAnim(0xF, 0xA, 0);
            mSeekStep = 2;
        } else if (seekStep2 != 2) {
            if (seekStep2 != 3) return;
            goto L1E;
        }
        v10 = sEnemyHagureBossSeekTurnSpeed + mAngle;
        mAngle = v10;
        b20 = v10 + (s32)(s32)0x80000000;
        v11 = absAngle(&b20);
        if ((u32)v11 > (u32)sEnemyHagureBossSeekTurnSpeed) {
            b1c = mAngle + (s32)(s32)0x80000000;
            s32 v14 = absAngle(&b1c);
            s32 sEnemyHagureBossSeekTurnSpeed2 = sEnemyHagureBossSeekTurnSpeed;
            if ((u32)v14 > (u32)(sEnemyHagureBossSeekTurnSpeed2 << 1)) return;
            chaseRate(&mAngle, (s32)(s32)0x80000000, 0, sEnemyHagureBossSeekTurnSpeed2, 0.1f);
            return;
        }
        playAnim(16, 0xA, 0);
        mAngle = (s32)(s32)0x80000000;
        mStateTimer.mDuration = 0x12C;
        mStateTimer.mRate = 0.0033333334f;
        mStateTimer.mTime = 0;
        mSeekStep = 3;
    L1E:;
        if (!Actor::isPlayerScaled()) {
            mShieldBody->mIsEnabled = false;
            if (isFacingPlayer(sEnemyHagureBossSeekViewMargin, true)) {
                mStateMachine.change(cState_Find);
                return;
            }
        }
        if (isAnimEnd()) playAnim(16, 0, 0);
        time = mStateTimer.mTime;
        if (time >= mStateTimer.mDuration) {
            mStateMachine.change(cState_Move);
            return;
        }
    }
    mStateTimer.mTime = (s32)time + 1;
    return;
}

void EnemyHagureBoss::executeWarp()
{
    sead::Vector3f vector;
    f32 x;
    f32 speed;
    f32 x15;
    f32 x16;
    s32 v;
    u8 step = mStep;
    if (step == 0) {
        f32 alpha = mAlpha;
        x = alpha + (mTargetAlpha - alpha) * 0.1f;
        mAlpha = x;
        f32 targetAlpha = mTargetAlpha;
        if (x > targetAlpha + 0.1f) return;
        mAlpha = targetAlpha;
        u8 phase = mPhase;
        if (phase == 4) {
            if (mHasLostHead) goto L2C;
        } else if (phase != 3 || mHasLostShield) {
            goto L2C;
        }
        mTargetAlpha = 1.0f;
    L2C:;
        mStep = 1;
    } else if (step != 1) {
        goto L73;
    }
    vector.setSub(*Actor::getPlayerPosition(), mPosition);
    v = angleOf(vector);
    chaseRate(&mAngle, v, sEnemyHagureBossWarpTurnMinStep, sEnemyHagureBossWarpTurnMaxStep, 0.1f);
    speed = mSpeed;
    mSpeed = speed + (0.2f - speed) * 0.5f;
    moveForward(mMoveAngle);
    x15 = mWarpTarget.x - mPosition.x;
    x16 = mWarpTarget.z - mPosition.z;
    if (x15 * x15 + x16 * x16 > 1.0f) {
        u32 time = mStateTimer.mTime;
        if (time < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time + 1;
            return;
        }
    }
    if (mPhase < 3 && mStateFlag) {
        mStateMachine.change(cState_Blaze);
        return;
    }
    if (getAnim() != 0x14) changeAnim(0x14, -1, 0);
    mStep++;
L73:;
    if (mStep == 2) {
        f32 speed2 = mSpeed;
        mSpeed = speed2 + -speed2 * 0.5f;
        moveForward(mMoveAngle);
        u8 phase2 = mPhase;
        if (phase2 != 4) {
            if (phase2 != 3 || mHasLostShield) {
                mStateMachine.change(cState_Move);
                return;
            }
            setLife(toInt((f32)mStartLife * 0.75f - 1.0f));
            mStateMachine.change(cState_OffShieldDemo);
            return;
        }
        if (!mHasLostHead) {
            setLife(toInt((f32)mStartLife * 0.32f - 1.0f));
            mStateMachine.change(cState_SeparationDemo);
        }
    }
}

EnemyHagureBoss::EnemyHagureBoss(ActorParam* param)
    : EnemyBase(param, &sEnemyHagureBossParam), mEvent(this, true)
{
    s32 b98[3];
    s32 b8c;
    s32 string[19];
    f32 x;
    sead::Heap* heap2;
    sead::Heap* heap6;
    f32 y;
    f32 z;
    mTouchDelegate.mOwner = NULL;
    s32 v = data_00696B44;
    mTouchDelegate.mFunction[0] = data_00696B40;
    mTouchDelegate.mFunction[1] = v;
    mAnimHeap.mHeap = NULL;
    mMaterialAnimHeap.mHeap = NULL;
    s32 v2 = data_006969C0;
    s32 v3 = data_006969C4;
    mEvent.mDieFunction[0] = v2;
    mEvent.mDieFunction[1] = v3;
    mSwordContact = new GuardContact();
    mStateMachine.mOwner = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mOffset = 0.0f;
    mShieldModel = NULL;
    mSwordModel = NULL;
    mShieldBody = NULL;
    s32 v6 = data_006969C8;
    s32 v5 = data_006969CC;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v6;
    mOwnCollisionDelegate.mFunction[1] = v5;
    s32 v7 = data_006969D0;
    mOwnHitFilterDelegate.mFunction[1] = data_006969D4;
    mOwnHitFilterDelegate.mOwner = this;
    mOwnHitFilterDelegate.mFunction[0] = v7;
    mSwordTip = mPosition;
    mSwordBase = *&sead::Vector3f::zero;
    mShieldPosition = mPosition;
    mFrontPosition = mPosition;
    mCameraTarget = mPosition;
    mWarpTarget = mPosition;
    mSwordShape = (CollisionShapeCapsule*)createShape(1);
    mSwordCollider = new Collider();
    mShieldShape = (CollisionShapeOrientedBox*)createShape(2);
    mShieldCollider = new Collider();
    mHeadPosition = mPosition;
    mShakeOffset = *&sead::Vector3f::zero;
    mEntryCameraTarget = *&sead::Vector3f::zero;
    mSpeed = 0.0f;
    mAlpha = 0.0f;
    mTargetAlpha = 0.0f;
    mWeaponAlpha = 0.0f;
    mBodyShadowScale = 0.0f;
    mShakeAmplitude = 0.0f;
    mArmShakeAmplitude = 0.0f;
    mRightWristJoint = 0;
    mLeftWristJoint = 0;
    mWarpRail = -1;
    mStartLife = 0;
    mGuardFrames = 0;
    field<u16>(this, 0xB52) = 0;
    mHitCounter.mTime = 0;
    mHitCounter.mDuration = 0;
    mHitCounter.mRate = 1.0f;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mFireTimer.mTime = 0;
    mFireTimer.mDuration = 0;
    mFireTimer.mRate = 1.0f;
    mSeekStep = 4;
    mMoveAngle = 0;
    mTurnSpeed = 0;
    mSpinAngle = 0;
    mShakePhase = 0;
    mArmShakePhase = 0;
    mHitSide = cHagureBossHitSide_None;
    mStep = 0;
    mPhase = 0;
    mAttack3Count = 0;
    mStateFlag = false;
    mIsTurning = false;
    mHasLostShield = false;
    mHasLostHead = false;
    mHasBlocked = false;
    s32 flagNums = param->mFlagNums[0];
    if (flagNums != 0) flagNums = 1;
    mWaitsForFlag = flagNums;
    mBreathesFire = false;
    mIsDefeated = false;
    mHasExploded = false;
    mSpinsNext = false;
    void* p5 = operator new(0x90);
    if (p5) {
        field<s32>(p5, 0x4) = (s32)this;
        field<u8>(p5, 0x74) = 1;
        field<u8>(p5, 0x75) = 1;
        field<f32>(p5, 0x8) = 1.0f;
        field<f32>(p5, 0xC) = 0.0f;
        field<f32>(p5, 0x10) = 0.0f;
        field<f32>(p5, 0x14) = 0.0f;
        field<f32>(p5, 0x18) = 1.0f;
        field<f32>(p5, 0x1C) = 0.0f;
        field<f32>(p5, 0x20) = 0.0f;
        field<f32>(p5, 0x24) = 0.0f;
        field<f32>(p5, 0x28) = 1.0f;
        field<f32>(p5, 0x2C) = 1.0f;
        field<f32>(p5, 0x30) = 0.0f;
        field<f32>(p5, 0x34) = 0.0f;
        field<f32>(p5, 0x38) = 0.0f;
        field<f32>(p5, 0x3C) = 1.0f;
        field<f32>(p5, 0x40) = 0.0f;
        field<f32>(p5, 0x44) = 0.0f;
        field<f32>(p5, 0x48) = 0.0f;
        field<f32>(p5, 0x4C) = 1.0f;
        field<f32>(p5, 0x50) = 1.0f;
        field<f32>(p5, 0x54) = 0.0f;
        field<f32>(p5, 0x58) = 0.0f;
        field<f32>(p5, 0x5C) = 0.0f;
        field<f32>(p5, 0x60) = 1.0f;
        field<f32>(p5, 0x64) = 0.0f;
        field<f32>(p5, 0x68) = 0.0f;
        field<f32>(p5, 0x6C) = 0.0f;
        field<f32>(p5, 0x70) = 1.0f;
        field<s32>(p5, 0x0) = (s32)data_006EB0BC;
        copy<3>((u8*)p5 + 0x78, (void*)&sead::Vector3f::zero);
        copy<3>((u8*)p5 + 0x84, (void*)&sead::Vector3f::zero);
    }
    mShieldTracker = (TransformTracker*)p5;
    s32 v16 = data_006969D8;
    field<s32>(b98, 0x8) = (s32)&mSwordContactDelegate;
    mSwordContactDelegate.mFunction[1] = data_006969DC;
    mSwordContactDelegate.mFunction[0] = v16;
    mSwordContactDelegate.mOwner = this;
    mPhase = 0;
    for (s32 i = 0; (u32)i < 5; i++) {
        s32 v17 = (s32)((u8*)this + i * 8);
        xlink::EventELink* eventELink = (xlink::EventELink*)field<s32>(v17, 0xBA4);
        if (eventELink && eventELink->mId == field<s32>(v17, 0xBA8)) {
            s32 v18 = eventELink->mFlags & ~4;
            eventELink->mFlags = v18;
            eventELink->mFlags = v18 & ~64;
            eventELink->mFlags |= 8;
            eventELink->killEmitterSet();
        }
        xlink::EventELink* eventELink2 = (xlink::EventELink*)field<s32>(v17, 0xBCC);
        if (eventELink2 && eventELink2->mId == field<s32>(v17, 0xBD0)) {
            s32 v21 = eventELink2->mFlags & ~4;
            eventELink2->mFlags = v21;
            eventELink2->mFlags = v21 & ~64;
            eventELink2->mFlags = v21 & ~64 | 8;
            eventELink2->killEmitterSet();
        }
    }
    mEnemyFlags &= ~2;
    field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x0) = (s32)&mParts;
    mParts.showShadows(false);
    mShieldShadow = new Shadow(this, 0);
    mSwordShadow = new Shadow(this, 0);
    Shadow* shieldShadow = mShieldShadow;
    shieldShadow->mScale.x = 0.01f;
    shieldShadow->mScale.y = 0.01f;
    shieldShadow->mScale.z = 0.01f;
    shieldShadow->updateScale2();
    Shadow* swordShadow = mSwordShadow;
    swordShadow->mScale.x = 0.01f;
    swordShadow->mScale.y = 0.01f;
    swordShadow->mScale.z = 0.01f;
    swordShadow->updateScale2();
    copy<3>((u8*)this + 0xAD8, &mPosition);
    mSwordShadowPosition = mPosition;
    ((EnemyParts*)field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x0))->addShadow(mShieldShadow);
    ((EnemyParts*)field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x0))->addShadow(mSwordShadow);
    s32 v36 = mModel->findJoint("arm_l3");
    if (v36 - 0xFF00 != 0xFF) {
        H3dBoneTransform* transforms = mModel->mSkeletonState->mTransforms;
        transforms[v36].mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    mEvent.mCameraMode = cBossCameraMode_Models;
    mStartLife = mLife;
    mRotationTracker = (RotationTracker*)mShieldTracker;
    mAnimHeap.create(false);
    sead::Heap* heap = mAnimHeap.mHeap;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    createAnim(0x21);
    for (s32 j = 0; j < 0x21; j++) {
        addAnim(j, sEnemyHagureBossAnimNames[j]);
    }
    startAnim();
    sead::Heap* heap3 = heap2;
    if ((u32)(s32)heap3 != (u32)1) sHeapMgr->setCurrentHeap(heap3);
    mMaterialAnimHeap.create(false);
    sead::Heap* heap5 = mMaterialAnimHeap.mHeap;
    if (!heap5) {
        heap6 = (sead::Heap*)1;
    } else {
        heap6 = sHeapMgr->setCurrentHeap(heap5);
    }
    createMaterialAnim(1);
    addMaterialAnim(0, "end_st");
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    sead::Heap* heap7 = heap6;
    if ((u32)(s32)heap6 != (u32)1) sHeapMgr->setCurrentHeap(heap7);
    updateModel(NULL, 0);
    s32 v62 = findModelIndex(0, sEnemyHagureBossModelNames[1]);
    field<s32>(b98, 0x4) = 0;
    ActorModel* actorModel = createActorModel(mProfile, sEnemyHagureBossParam.mModelFlags, sEnemyHagureBossParam.mModelIndex, v62, 0, field<s32>(b98, 0x4));
    mShieldModel = actorModel;
    addModel(actorModel, 0xB, -1.0f);
    s32 v67 = findModelIndex(0, sEnemyHagureBossModelNames[2]);
    field<s32>(b98, 0x4) = 0;
    ActorModel* actorModel2 = createActorModel(mProfile, sEnemyHagureBossParam.mModelFlags, sEnemyHagureBossParam.mModelIndex, v67, 0, field<s32>(b98, 0x4));
    mSwordModel = actorModel2;
    addModel(actorModel2, 0xB, -1.0f);
    mBodyShape->mAttribute = 0x247;
    CollisionShape* attackShape = mAttackShape;
    if (attackShape) attackShape->mFlags |= 0x40008;
    if (mPhase < 3) {
        mHitCounter.mDuration = 0xA;
        mHitCounter.mRate = 0.1f;
        mHitCounter.mTime = 0;
    }
    mTargetAlpha = 0.45f;
    if (checkChance(0x32)) mSpinsNext = true;
    y = mSwordTip.y;
    CollisionShapeCapsule* swordShape = mSwordShape;
    z = mSwordTip.z;
    f32 x119 = mSwordBase.x;
    f32 y2 = mSwordBase.y;
    f32 z2 = mSwordBase.z;
    swordShape->mStart.x = mSwordTip.x;
    swordShape->mStart.z = z;
    swordShape->mStart.y = y;
    swordShape->mEnd.x = x119;
    swordShape->mEnd.y = y2;
    swordShape->mEnd.z = z2;
    swordShape->mRadius = 0.6f;
    swordShape->update();
    mSwordHitAttr = getHitAttr(1);
    void* p10 = operator new(16);
    if (p10) {
        field<s32>(p10, 0x4) = 0;
        s32 v76 = data_00696B4C;
        field<s32>(p10, 0x8) = data_00696B48;
        field<s32>(p10, 0xC) = v76;
        field<s32>(p10, 0x0) = (s32)data_006F4938;
    }
    ((sead::FormatFixedSafeString<64>*)string)->mBufferSize = (s32)&mSwordHitDelegate;
    mSwordHitDelegate = (EnemyHagureBossDelegate*)p10;
    mSwordHitShape = swordShape;
    swordShape->mAttribute = 0xA0;
    s32 v77 = field<s32>(b98, 0x8);
    ((sead::FormatFixedSafeString<64>*)string)->mStringTop = (const char*)mId;
    s16 v78 = mRoom;
    field<s32>(b98, 0x4) = v77;
    field<s32>(b98, 0x8) = 0xFFFF;
    initCollider(mSwordCollider, mSwordShape, mSwordHitAttr, (s32*)&((sead::FormatFixedSafeString<64>*)string)->mStringTop, v78, (ContactDelegate*)field<s32>(b98, 0x4), field<s32>(b98, 0x8));
    ((EnemyParts*)field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x0))->addBody(mSwordCollider);
    CollisionShapeCapsule* swordShape2 = mSwordShape;
    s32 v83 = swordShape2->mFlags | 0x40008;
    swordShape2->mFlags = v83;
    mSwordShape->mFlags = v83 | 0x100000;
    s32 v84 = data_006969E0;
    s32 v85 = field<s32>(((sead::FormatFixedSafeString<64>*)string)->mBufferSize, 0x0);
    s32 v86 = data_006969E4;
    field<s32>(v85, 0x4) = (s32)this;
    field<s32>(v85, 0x8) = v84;
    field<s32>(v85, 0xC) = v86;
    mHitFilter = (EnemyBaseDelegate*)&mOwnHitFilterDelegate;
    updateWeapons();
    disablePush();
    mShieldBody = new CollisionBody();
    new (((sead::FormatFixedSafeString<64>*)string)) sead::FormatFixedSafeString<64>("Actor/HagureBoss.kcl");
    mShieldBody->loadModel((*(sead::FormatFixedSafeString<64>*)string));
    mShieldBody->mIsEnabled = false;
    updateShield();
    field<s32>(b98, 0x4) = mId;
    mShieldBody->setOwner((s32*)((s32)b98 + 4));
    mShieldBody->mRoom = (u16)mRoom;
    s32 v97 = data_006969E8;
    s32 v98 = data_006969EC;
    mTouchDelegate.mOwner = this;
    mTouchDelegate.mFunction[0] = v97;
    mTouchDelegate.mFunction[1] = v98;
    mShieldBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;
    sCollisionMgr->addBody(mShieldBody, 3);
    s32 v101 = data_006969F0;
    s32 v102 = data_006969F4;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v101;
    mOwnCollisionDelegate.mFunction[1] = v102;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0x13;
    mStateMachine.initialize(this, 19);
    mStateMachine.registerState(cState_DosunWait, "cState_DosunWait", &EnemyHagureBoss::enterDosunWait, &EnemyHagureBoss::executeDosunWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyHagureBoss::enterMove, &EnemyHagureBoss::executeMove, NULL);
    mStateMachine.registerState(cState_Seek, "cState_Seek", &EnemyHagureBoss::enterSeek, &EnemyHagureBoss::executeSeek, NULL);
    mStateMachine.registerState(cState_Find, "cState_Find", &EnemyHagureBoss::enterFind, &EnemyHagureBoss::executeFind, NULL);
    mStateMachine.registerState(cState_BackStep, "cState_BackStep", &EnemyHagureBoss::enterBackStep, &EnemyHagureBoss::executeBackStep, NULL);
    mStateMachine.registerState(cState_Warp, "cState_Warp", &EnemyHagureBoss::enterWarp, &EnemyHagureBoss::executeWarp, NULL);
    mStateMachine.registerState(cState_WarpS, "cState_WarpS", &EnemyHagureBoss::enterWarpS, &EnemyHagureBoss::executeWarpS, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyHagureBoss::enterAttack, &EnemyHagureBoss::executeAttack, NULL);
    mStateMachine.registerState(cState_Attack2, "cState_Attack2", &EnemyHagureBoss::enterAttack2, &EnemyHagureBoss::executeAttack2, NULL);
    mStateMachine.registerState(cState_Attack3, "cState_Attack3", &EnemyHagureBoss::enterAttack3, &EnemyHagureBoss::executeAttack3, NULL);
    mStateMachine.registerState(cState_Attack4, "cState_Attack4", &EnemyHagureBoss::enterAttack4, &EnemyHagureBoss::executeAttack4, NULL);
    mStateMachine.registerState(cState_Attack5, "cState_Attack5", &EnemyHagureBoss::enterAttack5, &EnemyHagureBoss::executeAttack5, NULL);
    mStateMachine.registerState(cState_Attack6, "cState_Attack6", &EnemyHagureBoss::enterAttack6, &EnemyHagureBoss::executeAttack6, NULL);
    mStateMachine.registerState(cState_Blaze, "cState_Blaze", &EnemyHagureBoss::enterBlaze, &EnemyHagureBoss::executeBlaze, NULL);
    mStateMachine.registerState(cState_OffShieldDemo, "cState_OffShieldDemo", &EnemyHagureBoss::enterOffShieldDemo, &EnemyHagureBoss::executeOffShieldDemo, NULL);
    mStateMachine.registerState(cState_SeparationDemo, "cState_SeparationDemo", &EnemyHagureBoss::enterSeparationDemo, &EnemyHagureBoss::executeSeparationDemo, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyHagureBoss::enterReaction, &EnemyHagureBoss::executeReaction, NULL);
    mStateMachine.registerState(17, "cState_ReactionWait", &EnemyHagureBoss::enterReactionWait, &EnemyHagureBoss::executeReactionWait, NULL);
    mStateMachine.registerState(18, "cState_Die", &EnemyHagureBoss::enterDie, &EnemyHagureBoss::executeDie, NULL);
    mEnemyFlags = mEnemyFlags & ~0x80020 | 0x860000;
    mIceReaction = 5;
    setFreezeFrames(-1, -1);
    CollisionShape* attackShape2 = mAttackShape;
    attackShape2->mFlags |= 0x100000;
    mShadowScale = mBodyShadowScale;
    mSwordHitShape->mAttribute = 0xA0;
    mRightWristJoint = mModel->findJoint("wrist_r");
    mLeftWristJoint = mModel->findJoint("wrist_l");
    CollisionShapeOrientedBox* shieldShape = mShieldShape;
    shieldShape->mPosition = mShieldPosition;
    shieldShape->update();
    void* p12 = operator new(16);
    if (p12) {
        field<s32>(p12, 0x4) = 0;
        s32 v110 = data_00696B48;
        s32 v111 = data_00696B4C;
        field<s32>(p12, 0x0) = (s32)data_006F4938;
        field<s32>(p12, 0x8) = v110;
        field<s32>(p12, 0xC) = v111;
    }
    mShieldHitDelegate = (EnemyHagureBossDelegate*)p12;
    mShieldHitShape = shieldShape;
    shieldShape->mAttribute = 0xA0;
    b8c = mId;
    s16 room = mRoom;
    field<s32>(b98, 0x8) = 0xFFFF;
    field<s32>(b98, 0x4) = 0;
    initCollider(mShieldCollider, mShieldShape, mSwordHitAttr, &b8c, room, (ContactDelegate*)field<s32>(b98, 0x4), field<s32>(b98, 0x8));
    mShieldCollider->mIsEnabled = false;
    EnemyHagureBossDelegate* shieldHitDelegate = mShieldHitDelegate;
    s32 v114 = data_00696B30;
    s32 v115 = data_00696B34;
    shieldHitDelegate->mOwner = this;
    shieldHitDelegate->mFunction[0] = v114;
    shieldHitDelegate->mFunction[1] = v115;
    endAttack();
    setMoveKind(1);
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    if (!mWaitsForFlag) {
        mStateMachine.change(cState_Move);
    } else {
        mStateMachine.change(cState_DosunWait);
    }
    mWarpPoints[0] = mPosition;
    mWarpPoints[1] = mPosition;
    mWarpPoints[2] = mPosition;
    mWarpPoints[3] = mPosition;
    f32 x172 = mPosition.x;
    f32 y3 = mPosition.y;
    mWarpPoints[4].z = mPosition.z;
    mWarpPoints[4].x = x172;
    mWarpPoints[4].y = y3;
    s32 rails = param->mRails[0];
    mWarpRail = rails;
    if (rails >= 0) {
        MapMgr* sMapMgr2 = sMapMgr;
        if ((sMapMgr2->hasRails() ^ 1) == 0) {
            sead::PtrArrayImpl* rails2 = sMapMgr2->getRails();
            if ((u32)rails2->mPtrNum > (u32)rails) {
                void* ptrs = rails2->mPtrs[rails];
                if (ptrs) {
                    for (s32 k = 0; (u32)k < 5; k++) {
                        s32 v124 = field<s32>(ptrs, 0x28);
                        if (v124 != 0) {
                            s32 v125 = field<s32>(ptrs, 0x20);
                            s32 v126 = k;
                            if ((u32)v125 > (u32)v126) {
                                s32 v127 = field<s32>(v124, k * 4);
                                if (v127 != 0) {
                                    s32 v128 = field<s32>(v127, 0x1C);
                                    s32 v129 = (s32)((u8*)this + k * 12);
                                    s32 v130 = field<s32>(v127, 0x20);
                                    field<s32>(v129, 0xA9C) = field<s32>(v127, 0x18);
                                    field<s32>(v129, 0xAA0) = v128;
                                    field<s32>(v129, 0xAA4) = v130;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
