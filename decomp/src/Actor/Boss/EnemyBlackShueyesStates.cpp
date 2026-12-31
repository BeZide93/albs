#include "Actor/Boss/EnemyBlackShueyesStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

extern s32 data_00695550;
extern s32 data_00695554;
extern s32 data_00695558;
extern s32 data_0069555C;
extern u8 data_00695560[];
extern s32 data_00695568;
extern s32 data_0069556C;
extern u8 data_00695570[];
extern u8 data_006957E0[];

void EnemyBlackShueyes::executeDie()
{
    chaseRate(&mAngle, 0, 0xB60B60, 0x7FFFFFFF, 0.3f);
    s32 anim = getAnim();
    if (anim == 6 && isAnimEnd()) changeAnim(7, 8, 0);
    mTargetPosition.setAdd(mPosition, sBlackShueyesDieCameraOffset);
    s32 hasEnded = mBossEvent.updateDie();
    u32 explosionTime = mBossEvent.mExplosionTimer.mTime;
    u32 explosionDuration = mBossEvent.mExplosionTimer.mDuration;
    s32 enemyFlags = mEnemyFlags;
    s32 newFlags = explosionTime < explosionDuration ? enemyFlags | 1 : enemyFlags & ~1;
    mEnemyFlags = newFlags;
    mEnemyFlags = explosionTime < explosionDuration ? newFlags | 2 : newFlags & ~2;
    mParts.showShadows(explosionTime < explosionDuration ? 1 : 0);
    if (hasEnded != 0) mEnemyFlags |= 0x2000;
}

bool EnemyBlackShueyes::onAttackContact(ContactInfo* contact)
{
    bool isGuarded;
    if (mLife <= 0) {
        isGuarded = false;
    } else {
        isGuarded = onGuardContact(contact);
        if (isGuarded) {
            if ((u8)mStateMachine.mState == cState_BodyAttack) field<u8>(this, 0xC92) = 0;
            isGuarded = true;
        }
    }
    return isGuarded;
}

bool EnemyBlackShueyes::onPush(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Fire || hitKind == cHitKind_Tornado || hitKind == cHitKind_Bomb) return false;
    }
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_ObjBlackShueyesBall) return false;
    }
    return filterPush(contact);
}

void EnemyBlackShueyes::executeFall()
{
    f32 x;
    chaseRate(&mAngle, mTargetAngle, 0x5B05B0, 0x7FFFFFFF, 0.1f);
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer <= 0xF) {
        s32 framesLeft = toInt((f32)(s32)(0xF - timer));
        if (framesLeft <= 1) framesLeft = 1;
        f32 bodyScale = mBodyScale;
        f32 newScale = bodyScale + (1.43f - bodyScale) * (1.0f / (f32)framesLeft);
        mBodyScale = newScale;
        mModelScale.x = newScale;
        mModelScale.y = newScale;
        mModelScale.z = newScale;
    }
    if (!isOnGround()) {
        applyGravity(&mVelocity.y, false, 0.04f);
        return;
    }
    mVelocity.setMul(mVelocity, 0.85f);
    s32 enemyFlags = mEnemyFlags;
    if (enemyFlags << 0x18 >= 0) {
        mEnemyFlags = enemyFlags | 128;
        changeHitAttr(mDefaultHitAttr);
    }
    if (isAnimEnd()) {
        if (getAnim() == 8) {
            changeAnim(9, 2, 0);
            return;
        }
        mStateMachine.change(cState_Escape);
    }
}

void EnemyBlackShueyes::executeHide()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Appear);
}

void EnemyBlackShueyes::executeMove()
{
    sead::Vector3f nearPosition;
    sead::Vector3f nextPosition;
    f32 x;
    playSE2(sead::SafeString("SE_BlackShueyes_MOVE"), NULL);
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    turnTo(playerPosition, sBlackShueyesTurnStep, 0.1f);
    f32 positionX = mPosition.x;
    f32 z = mPosition.z;
    f32 dx = mTargetPosition.x - positionX;
    f32 dz = mTargetPosition.z - z;
    bool isSecondPhase = mIsSecondPhase;
    f32 acceleration = isSecondPhase ? 0.015f : 0.01f;
    f32 topSpeed = 0.3f;
    if (dx * dx + dz * dz >= 2.25f) {
        if (!isSecondPhase) topSpeed = 0.2f;
        f32 speed = mSpeed;
        if (speed < topSpeed) {
            mSpeed = speed + acceleration;
            if (!(speed + acceleration > topSpeed)) topSpeed = speed + acceleration;
            mSpeed = topSpeed;
        }
        nextPosition = mPosition;
        f32 speed2 = mSpeed;
        chaseRate(&nextPosition, mTargetPosition, 1.0f, speed2, speed2);
        mVelocity.setSub(nextPosition, mPosition);
        return;
    }
    f32 y = mPosition.y;
    nearPosition.x = positionX;
    nearPosition.y = y;
    nearPosition.z = z;
    f32 speed3 = mSpeed;
    if (speed3 < acceleration) speed3 = acceleration;
    s32 hasArrived = chaseRate(&nearPosition, mTargetPosition, topSpeed, acceleration, speed3);
    mVelocity.setSub(nearPosition, mPosition);
    if (hasArrived != 0) {
        mSpeed = 0.0f;
        u32 random = getRandom()->getU32(0x64);
        s32 moveCount = mMoveCount;
        if (moveCount >= 2 || random >= 0x3C) {
            mMoveCount = 0;
            u32 attackRandom = getRandom()->getU32(0x64);
            if (!mIsTriangleAttackNext && attackRandom >= 0x46) {
                mStateMachine.change(cState_BodyAttackSt);
                return;
            }
            mIsTriangleAttackNext = false;
            mStateMachine.change(cState_AttackSt);
            return;
        }
        mMoveCount = moveCount + 1;
        mStateMachine.change(cState_Wait);
    }
}

void EnemyBlackShueyes::executeWait()
{
    f32 x;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    turnTo(playerPosition, sBlackShueyesTurnStep, 0.1f);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 timer = mTimer - 1;
    mTimer = timer;
    if (timer == 0) mStateMachine.change(cState_Move);
}

EnemyBlackShueyes::EnemyBlackShueyes(ActorParam* param)
    : EnemyBase(param, &sEnemyBlackShueyesParam), mMainBalls(this, true), mSubBalls(this, false), mCameraEvent(new CameraEvent("\225\130\203\173\203\130\203\103\203\170\203\223\203\147\227\160" /* 氷ボスイベント用 */, mId, 0, true)), mBossEvent(this, true)
{
    PulseColor pulseColor;
    s32 modelCreateArg[15];
    f32 x;
    f32 y;
    f32 z;
    sead::Heap* heap2;
    mTriangleHeap.mHeap = NULL;
    mAnimHeap.mHeap = NULL;
    mBrakeTimer = 0;
    mBrakeStart = 0;
    mBrakeStep = 0;
    mShadowModel = NULL;
    mBoxShadow = NULL;
    mBoxModel = NULL;
    mBoxShape = NULL;
    mBoxHitAttr = NULL;
    mMoveRail = NULL;
    mEscapeRail = NULL;
    s32 v2 = data_00695550;
    s32 v3 = data_00695554;
    mBossEvent.mDieFunction[0] = v2;
    mBossEvent.mDieFunction[1] = v3;
    mStateMachine.mOwner = NULL;
    s32 v4 = data_00695558;
    s32 v5 = data_0069555C;
    mPushDelegate.mOwner = this;
    mPushDelegate.mFunction[0] = v4;
    mPushDelegate.mFunction[1] = v5;
    copy<2>((void*)mOwnAttackDelegate.mFunction, (void*)data_00695560);
    mOwnAttackDelegate.mOwner = this;
    s32 v6 = data_00695568;
    s32 v7 = data_0069556C;
    mBoxHitDelegate.mOwner = this;
    mBoxHitDelegate.mFunction[0] = v6;
    mBoxHitDelegate.mFunction[1] = v7;
    copy<2>((void*)mBodyDelegate.mFunction, (void*)data_00695570);
    mBodyDelegate.mOwner = this;
    mEmptyDelegate.mOwner = NULL;
    copy<2>((void*)mEmptyDelegate.mFunction, (void*)data_006957E0);
    mMeltEffect.mEvent = NULL;
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = 0.0f;
    mAttackTarget.x = 0.0f;
    mAttackTarget.y = 0.0f;
    mAttackTarget.z = 0.0f;
    mSpinSpeed = 0;
    mTargetAngle = 0;
    mBoxRadius = 2.5f;
    mSpeed = 0.0f;
    mBoxShadowScale = 1.8f;
    field<f32>(this, 0xC4C) = 0.0f;
    mBodyScale = 1.3f;
    mRailPoint = -1;
    mPrevRailPoint = -1;
    mTimer = 0;
    mJumpCount = 0;
    mRecoverLife = -1;
    mMoveCount = 0;
    mGoalPoint = -1;
    mShotCount = 0;
    mPulseLife = 64;
    mFastPulseLife = 32;
    mBounceTimer = 0;
    mFireInvincibleTimer = 0;
    mIdleAnim = 5;
    mRootJoint = (u32)-1 >> 16;
    mStep = 0;
    field<u8>(this, 0xC91) = 0;
    field<u8>(this, 0xC92) = 0;
    mTiltsWithGround = true;
    mHasShownRecoverEvent = false;
    mIsMelting = false;
    mIsSecondPhase = false;
    mIsTriangleAttackNext = true;
    mIsBounceBig = false;
    mIsTransforming = false;
    mIsSpinInterrupted = false;
    mIsDamageAnimB = false;
    mIsModelUpdated = false;
    mPitch = (s32)(s32)0xEAAAAAAA;
    mPitchSpeed = 0;
    setMoveKind(1);
    mPushFilter = (EnemyBaseDelegate*)&mPushDelegate;
    setAttackDelegate((ContactDelegate*)&mOwnAttackDelegate);
    mContactDelegate = (ContactDelegate*)&mBodyDelegate;
    mModelOffset.y = mCollisionRadius * 0.8f;
    mBoxModel = createModelByName("BlackShueyes_Box", 1, 1, false, 0, 0);
    f32 bodyScale = mBodyScale;
    mModelScale.x = bodyScale;
    mModelScale.y = bodyScale;
    mModelScale.z = bodyScale;
    mBoxModel->setScale(1.3f);
    mBoxHitAttr = getHitAttr(3);
    CollisionShape* attack2Shape = mAttack2Shape;
    if (attack2Shape) {
        mBoxRadius = field<f32>(attack2Shape, 0x64);
        mAttack2->mContactDelegate = (ContactDelegate*)&mOwnAttackDelegate;
        mAttack2->mAttr.set(mBoxHitAttr);
        s32 itemLevel = sPlayerMgr->getItemLevel(1);
        if ((u32)itemLevel < 3) {
            attack2Shape->mFlags |= 0x8000;
            mAttack2->mAttr.unk12 = 0x1100;
        }
        attack2Shape->mPosition = mPosition;
        attack2Shape->update();
    }
    CollisionShape* collisionShape = createShape(1);
    mBoxShape = collisionShape;
    collisionShape->mPosition = mPosition;
    mBoxShape->mAttribute = 0x120;
    mBoxShape->update();
    mEnemyFlags &= ~128;
    changeHitAttr(mBoxHitAttr);
    ModelData* modelData = sShadowMgr->getModel(7, mProfile->mModelResources[4]);
    Shadow* shadow = createShadow(1);
    mBoxShadow = shadow;
    if (shadow) {
        new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
        new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
        ((ModelCreateArg*)modelCreateArg)->mModelData = modelData;
        ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
        ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
        ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
        ((ModelCreateArg*)modelCreateArg)->unk1D = 1;
        ((ModelCreateArg*)modelCreateArg)->mFlags = 0;
        ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
        ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
        ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
        ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
        ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
        ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
        ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
        ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
        mShadowModel = actorModel;
        actorModel->setScale(1.3f);
        mShadowModel->mTiltBackRate = 0.0f;
        mShadowModel->mTiltFrontRate = 0.0f;
        mBoxShadow->mVolume->setModel(mShadowModel);
        updateBoxShadow();
    }
    mEnemyFlags &= ~2;
    mParts.showShadows(false);
    f32 x38 = param->mPosition.x;
    y = param->mPosition.y;
    z = param->mPosition.z;
    mPrevPosition.x = x38;
    f32 x39 = y + 3.0f;
    mPrevPosition.y = x39;
    mPrevPosition.z = z;
    mPosition.x = x38;
    mPosition.y = x39;
    mPosition.z = z;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0x15;
    mStateMachine.initialize(this, 21);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyBlackShueyes::enterHide, &EnemyBlackShueyes::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyBlackShueyes::enterAppear, &EnemyBlackShueyes::executeAppear, NULL);
    mStateMachine.registerState(cState_AppearCreateBox, "cState_AppearCreateBox", &EnemyBlackShueyes::enterAppearCreateBox, &EnemyBlackShueyes::executeAppearCreateBox, NULL);
    mStateMachine.registerState(cState_AppearCreateBall, "cState_AppearCreateBall", &EnemyBlackShueyes::enterAppearCreateBall, &EnemyBlackShueyes::executeAppearCreateBall, NULL);
    mStateMachine.registerState(cState_AppearWait, "cState_AppearWait", &EnemyBlackShueyes::enterAppearWait, &EnemyBlackShueyes::executeAppearWait, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyBlackShueyes::enterWait, &EnemyBlackShueyes::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyBlackShueyes::enterMove, &EnemyBlackShueyes::executeMove, NULL);
    mStateMachine.registerState(cState_BodyAttackSt, "cState_BodyAttackSt", &EnemyBlackShueyes::enterBodyAttackSt, &EnemyBlackShueyes::executeBodyAttackSt, &EnemyBlackShueyes::exitBodyAttackSt);
    mStateMachine.registerState(cState_BodyAttack, "cState_BodyAttack", &EnemyBlackShueyes::enterBodyAttack, &EnemyBlackShueyes::executeBodyAttack, &EnemyBlackShueyes::exitBodyAttack);
    mStateMachine.registerState(cState_BodyAttackEd, "cState_BodyAttackEd", &EnemyBlackShueyes::enterBodyAttackEd, &EnemyBlackShueyes::executeBodyAttackEd, &EnemyBlackShueyes::exitBodyAttackEd);
    mStateMachine.registerState(cState_AttackSt, "cState_AttackSt", &EnemyBlackShueyes::enterAttackSt, &EnemyBlackShueyes::executeAttackSt, &EnemyBlackShueyes::exitAttackSt);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyBlackShueyes::enterAttack, &EnemyBlackShueyes::executeAttack, &EnemyBlackShueyes::exitAttack);
    mStateMachine.registerState(cState_AttackEd, "cState_AttackEd", &EnemyBlackShueyes::enterAttackEd, &EnemyBlackShueyes::executeAttackEd, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyBlackShueyes::enterFall, &EnemyBlackShueyes::executeFall, &EnemyBlackShueyes::exitFall);
    mStateMachine.registerState(cState_Escape, "cState_Escape", &EnemyBlackShueyes::enterEscape, &EnemyBlackShueyes::executeEscape, NULL);
    mStateMachine.registerState(cState_FireEscape, "cState_FireEscape", &EnemyBlackShueyes::enterFireEscape, &EnemyBlackShueyes::executeFireEscape, NULL);
    mStateMachine.registerState(cState_RecoverMove, "cState_RecoverMove", &EnemyBlackShueyes::enterRecoverMove, &EnemyBlackShueyes::executeRecoverMove, NULL);
    mStateMachine.registerState(cState_RecoverIce, "cState_RecoverIce", &EnemyBlackShueyes::enterRecoverIce, &EnemyBlackShueyes::executeRecoverIce, NULL);
    mStateMachine.registerState(cState_RecoverCreate, "cState_RecoverCreate", &EnemyBlackShueyes::enterRecoverCreate, &EnemyBlackShueyes::executeRecoverCreate, &EnemyBlackShueyes::exitRecoverCreate);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyBlackShueyes::enterReaction, &EnemyBlackShueyes::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyBlackShueyes::enterDie, &EnemyBlackShueyes::executeDie, NULL);
    mStateMachine.change(cState_Hide);
    registerEventReceiver();
    mIsBoss = true;
    mEnemyFlags = mEnemyFlags & ~0x80000 | 0x80000;
    ActorModel* actorModel2 = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    mAnimHeap.create(false);
    sead::Heap* heap = mAnimHeap.mHeap;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    createAnim(0x14);
    for (s32 i = 0; i < 0x14; i++) {
        addAnim(i, sEnemyBlackShueyesAnimNames[i]);
        bindAnim(i, actorModel2);
    }
    startAnim();
    createMaterialAnim(4);
    for (s32 j = 0; j < 4; j++) {
        addMaterialAnim(j, sEnemyBlackShueyesMaterialAnimNames[j]);
        bindMaterialAnim(j, actorModel2);
    }
    startMaterialAnim();
    sead::Heap* heap3 = heap2;
    if ((u32)(s32)heap2 != (u32)1) sHeapMgr->setCurrentHeap(heap3);
    changeAnim(5, -1, 0);
    playMaterialAnim(3, 0);
    mStunAnim = 2;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    s32 v57 = actorModel2->findJoint("skl_root");
    s32 k = 0;
    if (v57 - 0xFF00 != 0xFF) mRootJoint = v57;
    do {
        s32 rails = param->mRails[k * 2];
        if (rails >= 0) {
            MapMgr* sMapMgr2 = sMapMgr;
            bool v59 = sMapMgr2->hasRails();
            if ((v59 ^ 1) == 0) {
                sead::PtrArrayImpl* rails2 = sMapMgr2->getRails();
                void* p2 = (u32)rails2->mPtrNum > (u32)rails ? rails2->mPtrs[rails] : NULL;
                if (p2) {
                    if (field<s32>(p2, 0x8) == 0) {
                        mMoveRail = (Rail*)p2;
                    } else {
                        mEscapeRail = (Rail*)p2;
                    }
                }
            }
        }
        k++;
    } while (k < 2);
    field<u8>(&pulseColor, 0x0) = 0xFF;
    field<u8>(&pulseColor, 0x1) = 0x50;
    field<u8>(&pulseColor, 0x2) = 0x5A;
    field<u8>(&pulseColor, 0x3) = 0xDC;
    setPulseColor(&pulseColor);
    s32 v61 = getLifeMax();
    mPulseLife = toUInt((f32)v61 * 0.4f);
    mFastPulseLife = toUInt((f32)v61 * 0.2f);
    updateBoxModel();
}
