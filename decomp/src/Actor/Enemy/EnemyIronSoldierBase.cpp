#include "Actor/Enemy/EnemyIronSoldierBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyIronSoldierChainLink.hpp"
#include "Actor/Enemy/EnemyIronSoldierDelegate.hpp"
#include "Actor/Enemy/EnemyIronSoldierType.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersAreaCameraOffset.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_006970E0;
extern s32 data_006970E4;
extern s32 data_006970E8;
extern s32 data_006970EC;
extern s32 data_006970F0;
extern s32 data_006970F4;
extern f32 data_006971B0;
extern f32 data_006971B4;
extern s32 data_006971B8;
extern s32 data_006971BC;
extern s32 data_006971C8;
extern s32 data_006971CC;
extern u8 data_006F4B84[];

bool EnemyIronSoldierBase::isBallBlocked()
{
    s32 query[11];
    sead::Vector3f start;
    sead::Vector3f end;
    s32 correction[3];
    start = mBallPosition;
    s32 x = bits(sead::Vector3f::zero.x);
    s32 y = bits(sead::Vector3f::zero.y);
    field<s32>(correction, 0x8) = bits(sead::Vector3f::zero.z);
    field<s32>(correction, 0x0) = x;
    field<s32>(correction, 0x4) = y;
    makeVector(&end, mAngle, 0.5f);
    end.y = 0.0f;
    end.setAdd(end, start);
    start.y = mPosition.y + 0.5f;
    end.y = mPosition.y + 0.5f;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<s32>(query, 0x20) = (s32)&start;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x1C) = (s32)&end;
    field<s32>(query, 0xC) = mId;
    s32 isBlocked = 0;
    field<u16>(query, 0x10) = (u16)mRoom;
    field<s32>(query, 0x14) = 0x78;
    field<s32>(query, 0x0) = (s32)correction;
    if (sCollisionMgr->checkLine((SweepQuery*)query, 0xF)) isBlocked = 1;
    return isBlocked;
}

void EnemyIronSoldierBase::executeGuard()
{
    if (isAnimEnd()) mStateMachine.change(cState_FightAttack);
}

void EnemyIronSoldierBase::startSwingFire()
{
    s32 effect[3];
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyIronSoldierFire) return;
    mIdleFireEndFrames = 2;
    if (mBallIdleFire.isAlive()) mBallIdleFire.fade();
    if (!mBallFireLight.isAlive()) {
        if (!mEventPlayer.mEffects) {
            mBallFireLight.mEvent = NULL;
            mBallFireLight.mId = 0;
        } else {
            xlink::EventELink* event = mBallFireLight.mEvent;
            if (event && event->mId == mBallFireLight.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "PLFire");
            mBallFireLight = (*(xlink::HandleELink*)effect);
        }
        xlink::EventELink* event2 = mBallFireLight.mEvent;
        if (event2 && event2->mId == mBallFireLight.mId) event2->setPosition(&mBallPosition);
    }
    if (!mBallFire.isAlive()) {
        if (!mEventPlayer.mEffects) {
            mBallFire.mEvent = NULL;
            mBallFire.mId = 0;
        } else {
            xlink::EventELink* event3 = mBallFire.mEvent;
            if (event3 && event3->mId == mBallFire.mId) event3->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "IronFire");
            mBallFire = (*(xlink::HandleELink*)effect);
        }
        xlink::EventELink* event4 = mBallFire.mEvent;
        if (event4 && event4->mId == mBallFire.mId) event4->setPosition(&mBallPosition);
    }
    if ((u16)mArgs[1] == 0) {
        mEventPlayer.setVariation(0);
        return;
    }
    mEventPlayer.setVariation(1);
}

void EnemyIronSoldierBase::executeOpDemo()
{
    if (getAnimFrame() < 15.0f) approachIn(&mAngle, mTargetAngle, 0xF);
    if (isAnimFrame(10.0f)) startSwingFire();
    if (isAnimEnd()) {
        mIsInDemo = false;
        if (mDemoFrames == 0 || mWasFocused) mStateMachine.change(cState_FightMove);
    }
}

void EnemyIronSoldierBase::startIdleFire()
{
    s32 effect[3];
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyIronSoldierFire) return;
    mSwingFireEndFrames = 2;
    if (mBallFire.isAlive()) mBallFire.fade();
    if (!mBallIdleFireLight.isAlive()) {
        if (!mEventPlayer.mEffects) {
            mBallIdleFireLight.mEvent = NULL;
            mBallIdleFireLight.mId = 0;
        } else {
            xlink::EventELink* event = mBallIdleFireLight.mEvent;
            if (event && event->mId == mBallIdleFireLight.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "PLFireWait");
            mBallIdleFireLight = (*(xlink::HandleELink*)effect);
        }
        xlink::EventELink* event2 = mBallIdleFireLight.mEvent;
        if (event2 && event2->mId == mBallIdleFireLight.mId) event2->setPosition(&mBallPosition);
    }
    if (!mBallIdleFire.isAlive()) {
        if (!mEventPlayer.mEffects) {
            mBallIdleFire.mEvent = NULL;
            mBallIdleFire.mId = 0;
        } else {
            xlink::EventELink* event3 = mBallIdleFire.mEvent;
            if (event3 && event3->mId == mBallIdleFire.mId) event3->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "IronFireWait");
            mBallIdleFire = (*(xlink::HandleELink*)effect);
        }
        xlink::EventELink* event4 = mBallIdleFire.mEvent;
        if (event4 && event4->mId == mBallIdleFire.mId) event4->setPosition(&mBallPosition);
    }
    if ((u16)mArgs[1] == 0) {
        mEventPlayer.setVariation(0);
        return;
    }
    mEventPlayer.setVariation(1);
}

bool EnemyIronSoldierBase::onBallContact(ContactInfo* contact)
{
    if (mIsBallThrown && (u8)mStateMachine.mState == cState_FightAttack && mAttackStep == 2) {
        mEnemyFlags &= ~8;
        mAttackStep = 3;
    }
    return true;
}

void EnemyIronSoldierBase::postCalc(s32 result)
{
    if (!mBallFire.isAlive()) {
        if (mBallIdleFire.isAlive()) playSENum("SE_IronSoldier_FIRE_OFF", &mBallPosition, 0, NULL);
    } else {
        playSENum("SE_IronSoldier_FIRE", &mBallPosition, 0, NULL);
    }
    EnemyBase::postCalc(result);
}

void EnemyIronSoldierBase::enterDie()
{
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyIronSoldierFire) {
        if (mBallFireLight.isAlive()) mBallFireLight.fade();
        if (mBallFire.isAlive()) mBallFire.fade();
        if (mBallIdleFireLight.isAlive()) mBallIdleFireLight.fade();
        if (mBallIdleFire.isAlive()) mBallIdleFire.fade();
    }
    mIsSwinging = false;
    die(-1);
}

void EnemyIronSoldierBase::createBall()
{
    sead::Vector3f handleScale2;
    sead::Vector3f handleScale;
    s32 ownerId;
    ActorModel* actorModel;
    sead::Heap* prevHeap2;
    f32 x;
    s32 chainModelIndex;
    ActorModel* linkModel;
    sead::Heap* prevHeap;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyIronSoldierFire) {
        s32 handleModelIndex = findModelIndex(0, sEnemyIronSoldierModelNames[3]);
        actorModel = createActorModel(mProfile, sEnemyIronSoldierParam.mModelFlags, sEnemyIronSoldierParam.mModelIndex, handleModelIndex, 0, 0);
        mHandleModel = actorModel;
    } else {
        s32 greatHandleModelIndex = findModelIndex(0, sEnemyIronSoldierGreatModelNames[3]);
        actorModel = createActorModel(mProfile, sEnemyIronSoldierGreatParam.mModelFlags, sEnemyIronSoldierGreatParam.mModelIndex, greatHandleModelIndex, 0, 0);
        mHandleModel = actorModel;
    }
    handleScale.setMul(mModelScale, 1.0f);
    f32 x20 = handleScale.x;
    f32 y = handleScale.y;
    f32 z = handleScale.z;
    actorModel->mFlags |= 0x40000000;
    actorModel->mScale.x = x20;
    actorModel->mScale.y = y;
    actorModel->mScale.z = z;
    addModel(mHandleModel, 0xB, -1.0f);
    mBallHeap.create(false);
    sead::Heap* ballHeap = mBallHeap.mHeap;
    if (!ballHeap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(ballHeap);
    }
    s32 actorId2 = getActorId();
    if (actorId2 != cActorId_EnemyIronSoldierFire) {
        mBallModel = createActorModel(mProfile, sEnemyIronSoldierParam.mModelFlags, sEnemyIronSoldierParam.mModelIndex, findModelIndex(0, sEnemyIronSoldierModelNames[1]), 1, 0);
    } else {
        mBallModel = createActorModel(mProfile, sEnemyIronSoldierGreatParam.mModelFlags, sEnemyIronSoldierGreatParam.mModelIndex, findModelIndex(0, sEnemyIronSoldierGreatModelNames[1]), 1, 0);
    }
    mBallScale = 1.0f;
    ActorModel* ballModel = mBallModel;
    handleScale2.setMul(mModelScale, 1.0f);
    f32 x45 = handleScale2.x;
    f32 y2 = handleScale2.y;
    f32 z2 = handleScale2.z;
    ballModel->mFlags |= 0x40000000;
    ballModel->mScale.x = x45;
    ballModel->mScale.y = y2;
    ballModel->mScale.z = z2;
    mBallHitAttr = getHitAttr(1);
    mBallCollider = new Collider();
    void* p2 = operator new(16);
    if (p2) {
        field<s32>(p2, 0x4) = 0;
        s32 v18 = data_006971CC;
        field<s32>(p2, 0x8) = data_006971C8;
        field<s32>(p2, 0xC) = v18;
        field<s32>(p2, 0x0) = (s32)data_006F4B84;
    }
    mBallContactDelegate = (EnemyIronSoldierDelegate*)p2;
    void* p3 = operator new(16);
    if (p3) {
        field<s32>(p3, 0x4) = 0;
        s32 v20 = data_006971CC;
        field<s32>(p3, 0x8) = data_006971C8;
        field<s32>(p3, 0xC) = v20;
        field<s32>(p3, 0x0) = (s32)data_006F4B84;
    }
    mBallHitDelegate = (EnemyIronSoldierDelegate*)p3;
    CollisionShape* collisionShape = createShape(1);
    mBallShape2 = collisionShape;
    mBallShape = collisionShape;
    field<u16>(&handleScale2, 0x4) = 0xE0;
    collisionShape->mAttribute = 0xE0;
    CollisionShape* ballShape = mBallShape;
    ballShape->mPosition = mBallPosition;
    CollisionShape* ballShape2 = mBallShape2;
    ballShape2->mPosition = mBallPosition;
    mBallShape->update();
    mBallShape2->update();
    EnemyIronSoldierDelegate* ballContactDelegate = mBallContactDelegate;
    f32 x70 = data_006971B0;
    f32 x71 = data_006971B4;
    ballContactDelegate->mOwner = this;
    (f32&)ballContactDelegate->mFunction[0] = x70;
    (f32&)ballContactDelegate->mFunction[1] = x71;
    EnemyIronSoldierDelegate* ballHitDelegate = mBallHitDelegate;
    s32 v26 = data_006971B8;
    s32 v27 = data_006971BC;
    ballHitDelegate->mOwner = this;
    ballHitDelegate->mFunction[0] = v26;
    ballHitDelegate->mFunction[1] = v27;
    ownerId = mId;
    initCollider(mBallCollider, mBallShape, mBallHitAttr, &ownerId, mRoom, (ContactDelegate*)mBallContactDelegate, 0xFFFF);
    CollisionShape* ballShape3 = mBallShape;
    ballShape3->mFlags |= 0x40008;
    addModel(mBallModel, 0xB, -1.0f);
    mParts.addBody(mBallCollider);
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(heap3);
    mHitFilter = (EnemyBaseDelegate*)&mBodyFilterDelegate;
    mChainHeap.create(false);
    sead::Heap* chainHeap = mChainHeap.mHeap;
    if (!chainHeap) {
        prevHeap2 = (sead::Heap*)1;
    } else {
        prevHeap2 = sHeapMgr->setCurrentHeap(chainHeap);
    }
    s32 i = 0;
    s32 actorId3 = getActorId();
    if (actorId3 != cActorId_EnemyIronSoldierFire) {
        chainModelIndex = findModelIndex(0, sEnemyIronSoldierModelNames[2]);
    } else {
        chainModelIndex = findModelIndex(0, sEnemyIronSoldierGreatModelNames[2]);
    }
    while (i != 0xA) {
        EnemyIronSoldierChainLink* link = &mChain[i];
        link->mPosition = mPosition;
        link->mScale.x = 1.0f;
        link->mScale.y = 1.0f;
        link->mScale.z = 1.0f;
        s32 actorId4 = getActorId();
        if (actorId4 != cActorId_EnemyIronSoldierFire) {
            linkModel = createActorModel(mProfile, sEnemyIronSoldierParam.mModelFlags, sEnemyIronSoldierParam.mModelIndex, chainModelIndex, 0, 0);
            link->mModel = linkModel;
        } else {
            linkModel = createActorModel(mProfile, sEnemyIronSoldierGreatParam.mModelFlags, sEnemyIronSoldierGreatParam.mModelIndex, chainModelIndex, 0, 0);
            link->mModel = linkModel;
        }
        i++;
        linkModel->mFlags |= 0x40000000;
        linkModel->mScale = link->mScale;
        link->mModel->mTiltBackRate = 1.0f;
    }
    sead::Heap* heap7 = prevHeap2;
    if ((u32)(s32)heap7 == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap7);
}

bool EnemyIronSoldierBase::onBallHit(ContactInfo* contact)
{
    return onHit(contact);
}

void EnemyIronSoldierBase::enterFind()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    s32 headAngle[2];
    f32 x;
    vector = *&sead::Vector3f::zero;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 playerAngle = angleOf(toPlayer);
    field<s32>(headAngle, 0x0) = playerAngle - mAngle;
    clampAngle((s32*)headAngle, (s32)(s32)0xE0000000, 0x20000000);
    mTargetAngle = field<s32>(headAngle, 0x0);
    mIsSwinging = false;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(5, -1, 0);
}

void EnemyIronSoldierBase::enterMove()
{
    mTargetAngle = (s32)(getRandom()->getU32(4) << 0x1E) + 0x20000000 >> 0x1E << 0x1E;
    s32 frames = toUInt(100.0f + getRandom()->getF32() * 1.0f * 100.0f);
    mStateTimer.mDuration = frames;
    if (frames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mStateTimer.mTime = 0;
    mIsSwinging = false;
    mIsBallThrown = false;
    mHasNoticedPlayer = false;
    mChainLengthRate = 0.0f;
    mIsReturning = false;
    mHitCounter.mDuration = 4;
    mHitCounter.mRate = 0.25f;
    mHitCounter.mTime = 0;
    changeAnim(3, -1, 0);
}

void EnemyIronSoldierBase::enterWait()
{
    if (!checkChance(0x32)) {
        mLookPhase = 2;
    } else {
        mLookPhase = 0;
    }
    s32 lookNum = (s32)sGlobalRandom->getU32(2) + 2;
    mStateTimer.mDuration = lookNum;
    if (lookNum == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)lookNum;
    }
    mStateTimer.mTime = 0;
    mIsSwinging = false;
    mIsBallThrown = false;
    mHasNoticedPlayer = false;
    mChainLengthRate = 0.0f;
    mIsReturning = false;
    startIdleFire();
    changeAnim(1, -1, 0);
}

void EnemyIronSoldierBase::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_OpDemoWait) {
        if (mLife > 0) {
            s32 actorId = getActorId();
            if (actorId == cActorId_EnemyIronSoldierSilver) {
                mStateMachine.change(cState_FightMove);
                return;
            }
            if (mHitCounter.mTime < mHitCounter.mDuration) {
                mStateMachine.change(cState_FightAttack);
                return;
            }
            mStateMachine.change(cState_Guard);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyIronSoldierBase::updateLookAround()
{
    s32 lookTime;
    u32 time;
    u32 time2;
    s32 nextLookPhase;
    s32 v5;
    s32* p = &mJointCallback.mAngle;
    switch (mLookPhase) {
    case 0:
        p = (s32*)chaseRate(p, (s32)(s32)0xE0000000, 0xB60B60, 0x2222222, 0.2f);
        if (!p) return;
        mLookPhase = 1;
        lookTime = 0;
        mLookTimer.mDuration = 0xF;
        break;
    case 1:
        time = mLookTimer.mTime;
        if (time < mLookTimer.mDuration) goto L25;
        time2 = mStateTimer.mTime;
        if (time2 >= mStateTimer.mDuration) goto L34;
        mStateTimer.mTime = (s32)time2 + 1;
        nextLookPhase = 2;
        goto L31;
    case 2:
        p = (s32*)chaseRate(p, 0x20000000, 0xB60B60, 0x2222222, 0.2f);
        if (!p) return;
        mLookPhase = 3;
        lookTime = 0;
        mLookTimer.mDuration = 0xF;
        break;
    case 3:
        time = mLookTimer.mTime;
        if (time < mLookTimer.mDuration) goto L25;
        time2 = mStateTimer.mTime;
        if (time2 >= mStateTimer.mDuration) goto L34;
        mStateTimer.mTime = (s32)time2 + 1;
        nextLookPhase = 0;
        goto L31;
    case 4:
        v5 = chaseRate(p, 0, 0xB60B60, 0x2222222, 0.2f);
        if (v5 != 0) {
            v5 = 5;
            mLookPhase = v5;
        }
        return;
    default:
        return;
    }
    mLookTimer.mRate = 0.06666667f;
    mLookTimer.mTime = lookTime;
    return;
L25:;
    p = (s32*)((s32)time + 1);
    mLookTimer.mTime = (s32)p;
    return;
L34:;
    mLookPhase = 4;
    return;
L31:;
    mLookPhase = nextLookPhase;
    return;
}

static void setMatrixY(ActorModel* model, s32 angle, sead::Vector3f* position)
{
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, angle, position);
}

static void setScale(ActorModel* model, const sead::Vector3f& modelScale, f32 rate)
{
    sead::Vector3f scale;
    scale.setMul(modelScale, rate);
    model->mFlags |= 0x40000000;
    model->mScale = scale;
}

static void setPosition(xlink::HandleELink* effect, sead::Vector3f* position)
{
    if (!effect->isAlive()) return;
    xlink::EventELink* event = effect->mEvent;
    if (event != NULL && event->mId == effect->mId) event->setPosition(position);
}

void EnemyIronSoldierBase::updateBall()
{
    sead::Matrix34f joint;
    mHandleModel->mFlags |= 0x40000000;
    copyMatrix(&mHandleModel->mMatrix, &mModel->mSkeletonState->mMatrices[mLeftHandJoint]);
    copyMatrix(&joint, &mModel->mSkeletonState->mMatrices[mModel->findJoint("Larm0")]);
    mLeftArmPosition.x = joint.m[0][3];
    mLeftArmPosition.y = joint.m[1][3];
    mLeftArmPosition.z = joint.m[2][3];
    setScale(mHandleModel, mModelScale, 1.0f);
    mHandleModel->mTiltBackRate = 0.0f;
    mHandleModel->updateMatrix();

    if (mChainJoint == 0) {
        if (getActorId() == cActorId_EnemyIronSoldierFire) {
            mChainJoint = mHandleModel->findJoint("loc_Heishi_great_ironball_handle");
        } else {
            mChainJoint = mHandleModel->findJoint("loc_Heishi_ironball_handle");
        }
    }
    copyMatrix(&joint, &mHandleModel->mSkeletonState->mMatrices[mChainJoint]);
    mHandlePosition.x = joint.m[0][3];
    mHandlePosition.y = joint.m[1][3];
    mHandlePosition.z = joint.m[2][3];
    if (!mIsBallPlaced) {
        mBallPosition = mHandlePosition;
        for (s32 i = 0; i < 10; i++) mChain[i].mPosition = mHandlePosition;
        mIsBallPlaced = true;
    }
    updateChain();

    f32 x = mBallPosition.x - mHandlePosition.x;
    f32 z = mBallPosition.z - mHandlePosition.z;
    mBallDistance = __builtin_sqrtf(x * x + z * z);
    for (s32 i = 0; i < 10; i++) {
        EnemyIronSoldierChainLink* link = &mChain[i];
        setMatrixY(link->mModel, 0, &link->mPosition);
        setScale(link->mModel, mModelScale, 1.0f);
        link->mModel->updateMatrix();
    }
    if (getActorId() == cActorId_EnemyIronSoldierFire) {
        setPosition(&mBallFireLight, &mBallPosition);
        setPosition(&mBallFire, &mBallPosition);
        setPosition(&mBallIdleFireLight, &mBallPosition);
        setPosition(&mBallIdleFire, &mBallPosition);
    }

    setMatrixY(mBallModel, mBallAngle, &mBallPosition);
    sead::Matrix34f roll;
    s32 rollAngles[] = { 0, 0, mBallRoll };
    makeMatrixZXY(&roll, rollAngles, (sead::Vector3f*)&sead::Vector3f::zero);
    mBallModel->mFlags |= 0x40000000;
    multiplyMatrix(&mBallModel->mMatrix, &mBallModel->mMatrix, &roll);
    mBallScale += (1.0f - mBallScale) * 0.5f;
    setScale(mBallModel, mModelScale, mBallScale);

    sead::Vector3f shapeSize;
    ActorModel* model = mBallModel;
    multiplyComponents(&shapeSize, &model->mScale, &mProfile->mShapeTable.getShape(1)->mSize);
    if (mBallShape != NULL) mBallShape->setTransform(&shapeSize, &model->mMatrix, &mBallPosition);
    if (mBallShape2 != NULL && mBallShape2 != mBallShape) mBallShape2->setTransform(&shapeSize, &model->mMatrix, &mBallPosition);

    sead::Vector3f* attackDirection = &mBallCollider->mAttr.mAttackDirection;
    makeVector(attackDirection, mStateMachine.mState == cState_FightAttack ? mAngle : sIronSoldierSwingHitAngle + mBallAngle, 1.0f);
    attackDirection->y = 0.0f;
}

void EnemyIronSoldierBase::executeFightMove()
{
    f32 x;
    f32 walkSpeed;
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        s32 actorId = getActorId();
        if (actorId != cActorId_EnemyIronSoldierSilver) mIsSwinging = false;
        if (mBallDistance < 0.1f) {
            bool v = noticesPlayer();
            if (!v) {
                mStateMachine.change(cState_Wait);
                return;
            }
            s32 actorId2 = getActorId();
            if (actorId2 != cActorId_EnemyIronSoldierSilver) {
                mStateMachine.change(cState_FightAttack);
                return;
            }
        }
    }
    s32 actorId3 = getActorId();
    s32 cActorId_EnemyIronSoldierFire2 = cActorId_EnemyIronSoldierFire;
    mWalkSpeed = 0.0f;
    f32 fightDistance = actorId3 != cActorId_EnemyIronSoldierFire2 ? 3.5f : 4.0f;
    f32 farDistance = fightDistance + 0.03f;
    f32 nearDistance = fightDistance - 0.03f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 dx = playerPosition->x - mHandlePosition.x;
    f32 dz = playerPosition->z - mHandlePosition.z;
    if (dx * dx + dz * dz < nearDistance * nearDistance) {
        walkSpeed = -0.02f;
    } else {
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        f32 farDx = playerPosition2->x - mHandlePosition.x;
        f32 farDz = playerPosition2->z - mHandlePosition.z;
        if (!(farDx * farDx + farDz * farDz > farDistance * farDistance)) goto L58;
        walkSpeed = 0.02f;
    }
    mWalkSpeed = walkSpeed;
L58:;
    approachPlayer();
}

void EnemyIronSoldierBase::enterGuard()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    changeAnim(0xA, 0, 0);
    mIsSwinging = false;
    mIsBallThrown = false;
    vector = *&sead::Vector3f::zero;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    mAngle = angleOf(toPlayer);
    mJointCallback.mAngle = 0;
    mIsReturning = false;
    mBallScale = 2.5f;
    mEnemyFlags &= ~8;
    disableAttack();
}

f32 EnemyIronSoldierBase::getDamageRate(HitInfo* hit)
{
    f32 rate;
    mIsVulnerable = false;
    if (mLife > 0) {
        HitInfo* hit2 = mHit;
        s32 actorId = getActorId();
        if (actorId == cActorId_EnemyIronSoldierSilver || mHitCounter.mDuration > mHitCounter.mTime) {
            mIsVulnerable = true;
            rate = 1.0f;
            if (hit2->mKind != cHitKind_Sword) return rate;
            mSwordBeamInvincible.mDuration = 0x32;
            mSwordBeamInvincible.mRate = 0.02f;
            mSwordBeamInvincible.mTime = 0;
            return rate;
        }
        if (hit2->mKind == cHitKind_Net) sPlayerMgr->startNetRecoil(&mPosition, 0.5f);
        if (hit2->mKind == cHitKind_Hammer) sPlayerMgr->startHammerRecoil(&mPosition, 0.5f);
        if (hit2->mKind == cHitKind_Sword) sPlayerMgr->startSwordRecoil(&mPosition, false, 0.5f);
        s8 state = mStateMachine.mState;
        if (state != 0 && state != 1 && state != 9 && state != 0xA) mStateMachine.change(cState_Guard);
    }
    rate = 0.0f;
    return rate;
}

void EnemyIronSoldierBase::enterOpDemo()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    vector = *&sead::Vector3f::zero;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    mTargetAngle = angleOf(toPlayer);
    changeAnim(0, -1, 0);
}

void EnemyIronSoldierBase::executeMenaceWait()
{
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Move);
    }
    if (noticesPlayer()) mStateMachine.change(cState_Find);
}

void EnemyIronSoldierBase::executeOpDemoWait()
{
    u16 demoFrames = mDemoFrames;
    if (demoFrames == 0) return;
    s32 framesShifted = (demoFrames - 1) * 0x10000;
    mDemoFrames = (u32)framesShifted >> 16;
    if ((s32)((u32)framesShifted >> 16) != 0) return;
    mStateMachine.change(cState_OpDemo);
}

bool EnemyIronSoldierBase::noticesPlayer()
{
    sead::Vector3f toPlayer;
    s32 angleDifference[2];
    f32 x;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyIronSoldierFire) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_EnemyIronSoldierFire || (u16)mArgs[1] == 0) {
            if (!mHasNoticedPlayer) {
                if (getPlayerDistanceSq() < 4.0f) goto L1B;
                if (!mHasNoticedPlayer) {
                    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
                    s32 headAngle = mAngle + mJointCallback.mAngle;
                    field<s32>(angleDifference, 0x0) = headAngle - angleOf(toPlayer);
                    s32 absDifference = absAngle((s32*)angleDifference);
                    if ((u32)absDifference > (u32)sIronSoldierSightAngle) return mHasNoticedPlayer;
                    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                    f32 dx = mStartPosition.x - playerPosition->x;
                    f32 dz = mStartPosition.z - playerPosition->z;
                    if (dx * dx + dz * dz >= 25.0f) return mHasNoticedPlayer;
                    mHasNoticedPlayer = true;
                    return mHasNoticedPlayer;
                }
            }
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 lostDx = mStartPosition.x - playerPosition2->x;
            f32 lostDz = mStartPosition.z - playerPosition2->z;
            if (lostDx * lostDx + lostDz * lostDz > 36.0f) mHasNoticedPlayer = false;
            return mHasNoticedPlayer;
        }
    }
L1B:;
    mHasNoticedPlayer = true;
    return true;
}

void EnemyIronSoldierBase::executeFightAttack()
{
    sead::Vector3f toArm;
    f32 returnSin;
    f32 returnCos;
    sead::Vector3f vector;
    f32 sin;
    f32 cos;
    f32 velocityX;
    f32 velocityZ;
    s32 returnAngle;
    s32 nextState;
    f32 x;
    vector = *&sead::Vector3f::zero;
    switch (mAttackStep) {
    case 0:
        if (!isAnimEnd()) goto LD1;
        changeAnim(7, -1, 0);
        mAttackStep = 1;
        goto LD1;
    case 1:
        if (isAnimFrame(16.0f)) {
            mHitCounter.mDuration = 4;
            mHitCounter.mRate = 0.25f;
            mHitCounter.mTime = 0;
            mEnemyFlags |= 8;
            enableAttack();
            s32 angle = mAngle;
            mBallAngle = angle;
            sinCos(&sin, &cos, angle);
            f32 x18 = cos * 0.3f;
            mBallVelocity.x = sin * 0.3f;
            mBallVelocity.y = 0.0f;
            mBallVelocity.z = x18;
            mIsBallThrown = true;
            playSE(sead::SafeString("SE_IronSoldier_SHOT"), NULL);
        }
        if (!isAnimEnd()) goto LD1;
        changeAnim(8, -1, 0);
        mAttackStep = 2;
        break;
    case 2:
        break;
    case 3:
        goto L8A;
    case 4:
        chaseRate(&mBallPosition, mHandlePosition, 1.0f, 0.15f, 0.3f);
        chaseRate(&mBallRoll, 0, 0xB60B60, 0x16C16C1, 1.0f);
        if (!isAnimEnd() || 0x3DCCCCCD <= bits(mBallDistance)) goto LD1;
        mIsBallThrown = false;
        mBallRoll = 0;
        if (!noticesPlayer()) {
            nextState = 2;
        } else {
            nextState = 6;
        }
        mStateMachine.change(nextState);
        goto LD1;
    default:
        goto LD1;
    }
    if (mBallDistance >= 7.0f) chaseRate(&mBallVelocity, sead::Vector3f::zero, 0.1f, 0.1f, 0.3f);
    velocityX = mBallVelocity.x;
    velocityZ = mBallVelocity.z;
    mBallRoll = toInt(__builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ) * 10.0f * (f32)sIronSoldierBallRollSpeed) + mBallRoll;
    if (!isBallBlocked()) {
        f32 x38 = mBallVelocity.x;
        f32 z2 = mBallVelocity.z;
        if (__builtin_sqrtf(x38 * x38 + z2 * z2) > 0.01f) goto LD1;
    }
L8A:;
    toArm.setSub(mLeftArmPosition, mBallPosition);
    returnAngle = angleOf(toArm);
    mBallAngle = returnAngle;
    sinCos(&returnSin, &returnCos, returnAngle);
    mBallVelocity.y = 0.0f;
    mBallVelocity.x = 0.0f;
    mBallVelocity.z = 0.0f;
    mEnemyFlags &= ~8;
    chaseRate(&mBallPosition, mHandlePosition, 1.0f, 0.15f, 0.3f);
    chaseRate(&mBallRoll, 0, 0xB60B60, 0x16C16C1, 1.0f);
    changeAnim(9, -1, 0);
    mAttackStep = 4;
LD1:;
    mBallPosition.setAdd(mBallPosition, mBallVelocity);
}

// While the ball is thrown the chain is a straight line; while it swings, the links nearer to the ball lag behind.
void EnemyIronSoldierBase::updateChain()
{
    sead::Vector3f laggingStep;
    sead::Vector3f fromPlayer;
    sead::Vector3f throwStep;
    s32 laggingOffsets[30];
    s32 leadingOffsets[30];
    sead::Vector3f leadingStep;
    sead::Vector3f vector;
    sead::Vector3f linkPosition;
    f32 fallingSwingRate;
    f32 chainLength;
    bool v4;
    f32 chainLength3;
    s32 actorId2;
    bool v5;
    bool v8;
    bool v11;
    bool v14;
    f32 chainLength2;
    f32 chainLengthRate;
    f32 shorterLength;
    f32 stepLength;
    s32 i;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 j;
    s32 v24;
    s32 v27;
    s32 v28;
    s32 v29;
    f32 lagRate;
    s32 k;
    s32 v31;
    s32 v30;
    s32 v32;
    s32 v33;
    f32 leadRate;
    s32 v34;
    s32 v35;
    s32 v36;
    s32 v37;
    s32 v38;
    EnemyIronSoldierChainLink* enemyIronSoldierChainLink;
    s32 v39;
    s32 v40;
    s32 v41;
    s32 v42;
    f32 swingRate2;
    f32 x37;
    EnemyIronSoldierChainLink* enemyIronSoldierChainLink2;
    f32 x38;
    f32 y;
    f32 swingRate;
    f32 risingSwingRate;
    sead::Vector3f* playerPosition;
    s32 actorId;
    f32 playerDx;
    f32 playerDz;
L0_0:;
    vector = *&sead::Vector3f::zero;
    f32 targetLength = 0.0f;
    if (!mIsBallThrown) goto L4E;
    goto L17;
L4E:;
    swingRate = mSwingRate;
    if (!mIsSwinging) goto L85;
    goto L57;
L85:;
    fallingSwingRate = swingRate - 0.04f;
    mSwingRate = fallingSwingRate;
    chainLength = mChainLength;
    if (!(fallingSwingRate > 0.0f)) goto L8C_1;
    goto L8D;
L8C_1:;
    fallingSwingRate = 0.0f;
L8D:;
    mSwingRate = fallingSwingRate;
    if (chainLength >= 0.1f) goto L94;
L90:;
    mSwingSpeed = 0;
    mSwingAngle = 0;
    mChainLengthRate = 0.0f;
    goto LA4;
L57:;
    risingSwingRate = swingRate + 0.02f;
    mSwingRate = risingSwingRate;
    if (risingSwingRate > 1.0f) goto L5C_1;
    goto L5D;
L5C_1:;
    risingSwingRate = 1.0f;
L5D:;
    mSwingRate = risingSwingRate;
    playerPosition = Actor::getPlayerPosition();
    playerDx = playerPosition->x - mHandlePosition.x;
    playerDz = playerPosition->z - mHandlePosition.z;
    targetLength = __builtin_sqrtf(playerDx * playerDx + playerDz * playerDz);
    actorId = getActorId();
    if (actorId == cActorId_EnemyIronSoldierFire) goto L74;
    goto L6F;
L74:;
    if (targetLength > 4.0f) goto L77_1;
    goto L78;
L77_1:;
    targetLength = 4.0f;
    goto L78;
L6F:;
    if (targetLength > 3.5f) goto L72_1;
    goto L78;
L72_1:;
    targetLength = 3.5f;
L78:;
    playSENum("SE_IronSoldier_SWING", &mBallPosition, 0, NULL);
L94:;
    if (mSwingSpeed == 0) goto LA4;
L97:;
    fromPlayer.setSub(mBallPosition, *Actor::getPlayerPosition());
    mBallAngle = angleOf(fromPlayer);
LA4:;
    v4 = isFrozen();
    if (!v4 && !isStunned()) goto LEB;
    goto LAF;
LEB:;
    chainLength2 = mChainLength;
    mChainLength = chainLength2 + (targetLength - chainLength2) * mChainLengthRate;
    chainLengthRate = mChainLengthRate;
    mChainLengthRate = chainLengthRate + (0.1f - chainLengthRate) * 0.1f;
    if (targetLength == 0.0f) goto L101;
LF9:;
    shorterLength = mChainLength + -0.01f;
    if (shorterLength < 0.01f) goto LFF_1;
    goto L100;
LFF_1:;
    shorterLength = 0.01f;
L100:;
    mChainLength = shorterLength;
    goto L101;
LAF:;
    chainLength3 = mChainLength;
    mChainLength = chainLength3 + (0.0f - chainLength3) * 1.0f;
    actorId2 = getActorId();
    if (actorId2 != cActorId_EnemyIronSoldierFire) goto L101;
LB9:;
    v5 = mBallFireLight.isAlive();
    if (v5) goto LBE_1;
    goto LC0;
LBE_1:;
    mBallFireLight.fade();
LC0:;
    v8 = mBallFire.isAlive();
    if (v8) goto LC5_1;
    goto LC7;
LC5_1:;
    mBallFire.fade();
LC7:;
    v11 = mBallIdleFireLight.isAlive();
    if (v11) goto LCC_1;
    goto LCE;
LCC_1:;
    mBallIdleFireLight.fade();
LCE:;
    v14 = mBallIdleFire.isAlive();
    if (v14) goto LD3_1;
    goto L101;
LD3_1:;
    mBallIdleFire.fade();
L101:;
    chaseRate(&mSwingSpeed, sIronSoldierSwingSpeed, sIronSoldierSwingAccelMin, sIronSoldierSwingAccelMax, 0.25f);
    mSwingAngle = mSwingSpeed + mSwingAngle;
    leadingStep.x = 0.0f;
    leadingStep.y = 0.0f;
    leadingStep.z = 1.0f;
    rotateY(&leadingStep, mSwingAngle);
    stepLength = mChainLength * 0.1f;
    leadingStep.setMul(leadingStep, stepLength);
    (f32&)leadingOffsets[27] = 0.0f;
    (f32&)leadingOffsets[28] = 0.0f;
    (f32&)leadingOffsets[29] = 0.0f;
    i = 8;
L123:;
    v21 = (s32)&leadingOffsets[i * 3];
L125:;
    field<f32>(v21, 0x0) = flt(leadingOffsets[safeIndex(i + 1, 0xA) * 3]) + leadingStep.x;
    leadingOffsets[safeIndex(i, 0xA) * 3 + 1] = bits(mHandlePosition.y);
    v22 = (s32)&leadingOffsets[safeIndex(i, 0xA) * 3];
    v23 = (s32)&leadingOffsets[safeIndex(i + 1, 0xA) * 3];
    i--;
    field<f32>(v22, 0x8) = field<f32>(v23, 0x8) + leadingStep.z;
    if (i > -1) goto L120;
    goto L143;
L120:;
    if ((u32)i >= 0xA) goto L121_1;
    goto L123;
L121_1:;
    v21 = (s32)leadingOffsets;
    goto L125;
L143:;
    laggingStep.x = 0.0f;
    laggingStep.y = 0.0f;
    laggingStep.z = 1.0f;
    v24 = -mSwingSpeed;
    rotateY(&laggingStep, mSwingAngle + v24 * 0xA);
    laggingStep.setMul(laggingStep, stepLength);
    (f32&)laggingOffsets[27] = 0.0f;
    (f32&)laggingOffsets[28] = 0.0f;
    (f32&)laggingOffsets[29] = 0.0f;
    j = 8;
L15B:;
    v27 = (s32)&laggingOffsets[j * 3];
L15D:;
    field<f32>(v27, 0x0) = flt(laggingOffsets[safeIndex(j + 1, 0xA) * 3]) + laggingStep.x;
    laggingOffsets[safeIndex(j, 0xA) * 3 + 1] = bits(mHandlePosition.y);
    v28 = (s32)&laggingOffsets[safeIndex(j, 0xA) * 3];
    v29 = (s32)&laggingOffsets[safeIndex(j + 1, 0xA) * 3];
    j--;
    field<f32>(v28, 0x8) = field<f32>(v29, 0x8) + laggingStep.z;
    if (j > -1) goto L158;
    goto L17B;
L158:;
    if ((u32)j >= 0xA) goto L159_1;
    goto L15B;
L159_1:;
    v27 = (s32)laggingOffsets;
    goto L15D;
L17B:;
    lagRate = 0.0f;
    k = 8;
L181:;
    v30 = k * 3;
    v31 = (s32)&laggingOffsets[v30];
    if ((u32)k < 0xA) goto L184_1;
    goto L187;
L184_1:;
    v32 = (s32)&leadingOffsets[v30];
    v33 = v31;
    goto L189;
L187:;
    v32 = (s32)leadingOffsets;
    v33 = (s32)laggingOffsets;
L189:;
    leadRate = 1.0f - lagRate;
    v34 = k;
    field<f32>(v31, 0x0) = field<f32>(v32, 0x0) * leadRate + field<f32>(v33, 0x0) * lagRate;
    if ((u32)v34 >= 0xA) goto L190_1;
    goto L194;
L190_1:;
    v35 = (s32)laggingOffsets;
    v36 = (s32)leadingOffsets;
    v37 = v35;
    goto L198;
L194:;
    v38 = k * 3;
    v37 = (s32)&laggingOffsets[v38];
    v35 = v37;
    v36 = (s32)&leadingOffsets[v38];
L198:;
    enemyIronSoldierChainLink = &mChain[((u32)v34 < 0xA ? k : 0)];
    field<f32>(v35, 0x8) = field<f32>(v36, 0x8) * leadRate + field<f32>(v37, 0x8) * lagRate;
    if ((u32)v34 >= 0xA) goto L19F_1;
    goto L1A3;
L19F_1:;
    v39 = (s32)laggingOffsets;
    v40 = (s32)leadingOffsets;
    v41 = v40;
    goto L1A7;
L1A3:;
    v42 = k * 3;
    v40 = (s32)&leadingOffsets[v42];
    v41 = v40;
    v39 = (s32)&laggingOffsets[v42];
L1A7:;
    swingRate2 = mSwingRate;
    x37 = 1.0f - swingRate2;
    enemyIronSoldierChainLink2 = &mChain[((u32)v34 < 0xA ? k : 0)];
    x38 = field<f32>(v41, 0x8) * swingRate2 + field<f32>(v39, 0x8) * x37;
    enemyIronSoldierChainLink->mPosition.x = field<f32>(v40, 0x0) * swingRate2 + field<f32>(v39, 0x0) * x37;
    enemyIronSoldierChainLink->mPosition.y = 0.0f;
    enemyIronSoldierChainLink->mPosition.z = x38;
    enemyIronSoldierChainLink2->mPosition.setAdd(enemyIronSoldierChainLink2->mPosition, mHandlePosition);
    lagRate += 0.1f;
    k--;
    if (k >= 0) goto L17E;
    goto L1BC;
L17E:;
    if ((u32)k >= 0xA) goto L17F_1;
    goto L181;
L17F_1:;
    v31 = (s32)laggingOffsets;
    goto L187;
L1BC:;
    mChain[9].mPosition = mHandlePosition;
    copy<3>(&mBallPosition, (void*)mChain);
    return;
L17:;
    mSwingRate = 1.0f;
    f32 dx = mBallPosition.x - mHandlePosition.x;
    f32 dz = mBallPosition.z - mHandlePosition.z;
    mChainLength = __builtin_sqrtf(dx * dx + dz * dz);
    mChainLengthRate = 0.1f;
    copy<3>((void*)mChain, &mBallPosition);
    mChain[9].mPosition = mHandlePosition;
    f32 throwStepLength = mBallDistance * 0.1f;
    throwStep.setSub(mBallPosition, mHandlePosition);
    throwStep.normalize();
    throwStep.setMul(throwStep, throwStepLength);
    s32 m = 8;
L39:;
    linkPosition.setAdd(mChain[safeIndex(m + 1, 0xA)].mPosition, throwStep);
    y = linkPosition.y;
    EnemyIronSoldierChainLink* enemyIronSoldierChainLink3 = &mChain[safeIndex(m, 0xA)];
    f32 x61 = linkPosition.x;
    enemyIronSoldierChainLink3->mPosition.z = linkPosition.z;
    enemyIronSoldierChainLink3->mPosition.y = y;
    m--;
    enemyIronSoldierChainLink3->mPosition.x = x61;
    if (m >= 0) goto L39;
L4B:;
}

void EnemyIronSoldierBase::enterReaction()
{
    mEnemyFlags &= ~8;
    disableAttack();
    mIsSwinging = false;
    mIsBallThrown = false;
    mIsReturning = false;
}

void EnemyIronSoldierBase::enterFightMove()
{
    s32 frames = toUInt(150.0f + getRandom()->getF32() * 1.0f * 150.0f);
    mStateTimer.mDuration = frames;
    if (frames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mStateTimer.mTime = 0;
    mHitCounter.mDuration = 4;
    mHitCounter.mRate = 0.25f;
    mHitCounter.mTime = 0;
    startSwingFire();
    mEnemyFlags |= 8;
    enableAttack();
    mIsSwinging = true;
    changeAnim(4, -1, 0);
}

bool EnemyIronSoldierBase::filterBodyHit(ContactInfo* contact)
{
    if (mLife > 0) {
        s32 attribute = 0;
        CollisionShape* bodyShape = mBodyShape;
        if (mHitCounter.mTime >= mHitCounter.mDuration) attribute = 0xE0;
        bodyShape->mAttribute = attribute;
    }
    return filterHit(contact);
}

void EnemyIronSoldierBase::enterMenaceWait()
{
    f32 x;
    mIsSwinging = false;
    mIsBallThrown = false;
    mHasNoticedPlayer = false;
    mChainLengthRate = 0.0f;
    mIsReturning = false;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    s32 frames = (s32)sGlobalRandom->getU32(0x46) + 0x46;
    mStateTimer.mDuration = frames;
    if (frames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mStateTimer.mTime = 0;
    changeAnim(2, -1, 0);
}

void EnemyIronSoldierBase::enterOpDemoWait()
{
    s32 eventArg[9];
    changeAnim(1, -1, 0);
    mIsInDemo = true;
    new (eventArg) EventPlayerArg(getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    s32 variation = (u16)mArgs[1];
    if (variation == 0) field<s32>(eventArg, 0x18) = 0;
    if (variation != 0) field<s32>(eventArg, 0x18) = 1;
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)eventArg, NULL);
    mDemoFrames = 0xC8;
    startIdleFire();
}

void EnemyIronSoldierBase::enterFightAttack()
{
    f32 x;
    mIsSwinging = false;
    mWalkSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mBallVelocity.x = 0.0f;
    mBallVelocity.y = 0.0f;
    mBallVelocity.z = 0.0f;
    startSwingFire();
    changeAnim(6, -1, 0);
    mAttackStep = 0;
}

EnemyBase* EnemyIronSoldierBase::onFocusPrepare()
{
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 0) mStateMachine.change(cState_OpDemoWait);
    EnemyBase::onFocusPrepare();
    return this;
}

void EnemyIronSoldierBase::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u32)((u8)reaction - 0x15) <= 7) playAnim(0xC, -1, 0);
    if (((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) && mIsVulnerable) {
        s32 actorId = getActorId();
        if (actorId != cActorId_EnemyIronSoldierSilver) {
            s8 kind = damage->mKind;
            if (kind == 6 || kind == 5 || kind == 8 || kind == 0xE) {
                u32 time = mHitCounter.mTime;
                if (time < mHitCounter.mDuration) mHitCounter.mTime = (s32)time + 1;
                return;
            }
            mHitCounter.mDuration = 4;
            mHitCounter.mRate = 0.25f;
            mHitCounter.mTime = 0;
        }
    }
}

void EnemyIronSoldierBase::onFocusEnd()
{
    mWasFocused = true;
    EnemyBase::onFocusEnd();
}

void EnemyIronSoldierBase::onFocusStart()
{
    if ((u8)mStateMachine.mState == cState_OpDemoWait) mStateMachine.change(cState_OpDemo);
    EnemyBase::onFocusStart();
}

EnemyReactionKind EnemyIronSoldierBase::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (mLife <= 0 && ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3)) setDieKnockBack(0xE, 0xF, -1, 0.2f, 0.0f, 0x14, false, 0x7FFF);
    mStatus |= 128;
    return reaction;
}

void EnemyIronSoldierBase::approachPlayer()
{
    s32 turnedAngle[5];
    sead::Vector3f toPlayer;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    toPlayer.z = sead::Vector3f::zero.z;
    toPlayer.x = x;
    toPlayer.y = y;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 playerAngle = angleOf(toPlayer);
    mTargetAngle = playerAngle;
    chaseRate(&mAngle, playerAngle, 0, 0x38E38E3, 1.0f);
    s32 angle = mAngle;
    f32 gravity = getGravity();
    f32 velocityY = mVelocity.y - gravity;
    f32 minVelocityY = -getMaxFallSpeed();
    if (velocityY < minVelocityY) velocityY = minVelocityY;
    mVelocity.y = velocityY;
    f32 walkSpeed = mWalkSpeed;
    f32 nextWalkSpeed = walkSpeed + (0.02f - walkSpeed) * 0.25f;
    mWalkSpeed = nextWalkSpeed;
    setVelocity(angle, nextWalkSpeed);
    mVelocity.y = velocityY;
    if (mJointCallback.mAngle != 0) {
        field<s32>(turnedAngle, 0x0) = mAngle - angle;
        s32 headTurnRate = absAngle((s32*)turnedAngle);
        if (headTurnRate < 0xB60B60) headTurnRate = 0xB60B60;
        chaseRate(&mJointCallback.mAngle, 0, 0xB60B60, headTurnRate, 1.0f);
    }
}

EnemyIronSoldierChainLink::EnemyIronSoldierChainLink()
{

}

void EnemyIronSoldierBase::calc()
{
    u16 swingFireEndFrames = mSwingFireEndFrames;
    if (swingFireEndFrames != 0) {
        s32 v = (u16)(swingFireEndFrames - 1);
        mSwingFireEndFrames = v;
        if (v == 1 && mBallFireLight.isAlive()) {
            xlink::EventELink* event = mBallFireLight.mEvent;
            if (event && event->mId == mBallFireLight.mId) {
                event->mFlags = event->mFlags & ~0x44 | 8;
                event->killEmitterSet();
            }
        }
    }
    u16 idleFireEndFrames = mIdleFireEndFrames;
    if (idleFireEndFrames != 0) {
        s32 v5 = (u16)(idleFireEndFrames - 1);
        mIdleFireEndFrames = v5;
        if (v5 == 1 && mBallIdleFireLight.isAlive()) {
            xlink::EventELink* event2 = mBallIdleFireLight.mEvent;
            if (event2 && event2->mId == mBallIdleFireLight.mId) {
                event2->mFlags = event2->mFlags & ~0x44 | 8;
                event2->killEmitterSet();
            }
        }
    }
    if (mIsInDemo) mKeepsCameraFocus = true;
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 1 && state != 9 && state != 0xA && state != 8 && mHitCounter.mDuration > mHitCounter.mTime && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
    s8 state2 = mStateMachine.mState;
    if (state2 == 9 || state2 == 0xA) {
        mEnemyFlags &= ~8;
        disableAttack();
    }
    applyGravity(&mVelocity.y, true, getGravity());
    move();
    updateCollision();
    updateModel(NULL, 0);
    updateBall();
}

void EnemyIronSoldierBase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyIronSoldierBase::onMoveContact(ContactInfo* contact)
{
    return onCollide(contact);
}

void EnemyIronSoldierBase::executeFind()
{
    chaseRate(&mJointCallback.mAngle, mTargetAngle, 0xB60B60, 0x38E38E3, 0.4f);
    if (isAnimEnd()) mStateMachine.change(cState_FightMove);
}

void EnemyIronSoldierBase::executeMove()
{
    sead::Vector3f toStart;
    f32 x;
    if (!chaseRate(&mAngle, mTargetAngle, 0xB60B60, 0x2222222, 1.0f)) {
        mVelocity.x = 0.0f;
        mVelocity.z = 0.0f;
    } else {
        s32 actorId = getActorId();
        if (actorId == cActorId_EnemyIronSoldierFire) {
            if (getStartDistanceSqXZ() <= 25.0f) {
                mIsReturning = false;
            } else if (!mIsReturning) {
                toStart.setSub(mStartPosition, mPosition);
                s32 direction = (u32)(angleOf(toStart) + 0x20000000) >> 0x1E;
                mIsReturning = true;
                mTargetAngle = direction << 0x1E;
            }
        }
        s32 angle = mAngle;
        f32 gravity = getGravity();
        f32 velocityY = mVelocity.y - gravity;
        f32 minVelocityY = -getMaxFallSpeed();
        if (velocityY < minVelocityY) velocityY = minVelocityY;
        mVelocity.y = velocityY;
        f32 walkSpeed = mWalkSpeed;
        f32 nextWalkSpeed = walkSpeed + (0.02f - walkSpeed) * 0.25f;
        mWalkSpeed = nextWalkSpeed;
        setVelocity(angle, nextWalkSpeed);
        mVelocity.y = velocityY;
        u32 time = mStateTimer.mTime;
        if (mStateTimer.mDuration <= time) {
            if (!mIsReturning) mStateMachine.change(cState_Wait);
        } else {
            mStateTimer.mTime = (s32)time + 1;
        }
    }
    if (noticesPlayer()) mStateMachine.change(cState_Find);
}

void EnemyIronSoldierBase::executeWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    updateLookAround();
    if (mLookPhase == 5) mStateMachine.change(cState_Move);
    if (noticesPlayer()) mStateMachine.change(cState_Find);
}

EnemyIronSoldierBase::EnemyIronSoldierBase(ActorParam* param)
    : EnemyIronSoldierType(param, param->getActorId() == cActorId_EnemyIronSoldierFire ? &sEnemyIronSoldierGreatParam : &sEnemyIronSoldierParam)
{
    f32 x;
    sead::Heap* heap2;
    mAnimHeap.mHeap = NULL;
    mBallHeap.mHeap = NULL;
    mChainHeap.mHeap = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mChestJoint = -1;
    mJointCallback.mAngle = 0;
    field<u8>(this, 0xA30) = 0xF;
    field<u8>(this, 0xA31) = -1;
    field<u8>(this, 0xA32) = -1;
    field<u16>(this, 0xA40) = 0;
    field<u16>(this, 0xA42) = 1;
    field<f32>(this, 0xA44) = 1.0f;
    mStateMachine.mOwner = NULL;
    mHandleModel = NULL;
    field<s32>(this, 0xA74) = 0;
    mLeftArmPosition = mPosition;
    mHandlePosition = mPosition;
    mBallPosition = mPosition;
    s32 v2 = data_006970E0;
    s32 v3 = data_006970E4;
    mMoveContactDelegate.mOwner = this;
    mMoveContactDelegate.mFunction[0] = v2;
    mMoveContactDelegate.mFunction[1] = v3;
    s32 v4 = data_006970E8;
    mBodyFilterDelegate.mFunction[1] = data_006970EC;
    mBodyFilterDelegate.mFunction[0] = v4;
    mBodyFilterDelegate.mOwner = this;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mBallVelocity.z = sead::Vector3f::zero.z;
    mBallVelocity.x = x5;
    mBallVelocity.y = y;
    mSwingAngle = 0;
    mSwingSpeed = 0;
    mBallAngle = 0;
    mBallRoll = 0;
    mTargetAngle = 0;
    mLookTimer.mTime = 0;
    mLookTimer.mDuration = 0;
    mLookTimer.mRate = 1.0f;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mHitCounter.mTime = 0;
    mHitCounter.mDuration = 0;
    mHitCounter.mRate = 1.0f;
    mLookPhase = 5;
    mWalkSpeed = 0.0f;
    mChainLength = 0.0f;
    mChainLengthRate = 0.0f;
    mBallDistance = 0.0f;
    mBallScale = 1.0f;
    mSwingRate = 0.0f;
    mLeftHandJoint = 0;
    mChainJoint = 0;
    mAttackStep = 0;
    mSwingFireEndFrames = 0;
    mIdleFireEndFrames = 0;
    mDemoFrames = 0;
    mIsSwinging = false;
    mIsBallThrown = false;
    mHasNoticedPlayer = false;
    mIsReturning = false;
    mIsBallPlaced = false;
    mHasMaterialAnim = false;
    mWasFocused = false;
    mIsInDemo = false;
    mIsVulnerable = false;
    mBallFire.mEvent = NULL;
    mBallFireLight.mEvent = NULL;
    mBallIdleFire.mEvent = NULL;
    mBallIdleFireLight.mEvent = NULL;
    mAnimHeap.create(false);
    sead::Heap* heap = mAnimHeap.mHeap;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    createAnim(16);
    for (s32 i = 0; i < 16; i++) {
        addAnim(i, sEnemyIronSoldierAnimNames[i]);
    }
    startAnim();
    sead::Heap* heap3 = heap2;
    if ((u32)(s32)heap2 != (u32)1) sHeapMgr->setCurrentHeap(heap3);
    s32 actorId2 = getActorId();
    if (actorId2 == cActorId_EnemyIronSoldierSilver) {
        createMaterialAnim(1);
        addMaterialAnim(0, "Heishi1");
        startMaterialAnim();
        AnimTrack* tracks = mMaterialAnim->mTracks;
        if (tracks->mFrame != 4.0f) {
            tracks->mFrame = 4.0f;
            tracks->mIsFrameSet = true;
        }
        mMaterialAnim->mTracks->mSpeed = 0.0f;
        mHasMaterialAnim = true;
    }
    updateModel(NULL, 0);
    s32 v23 = data_006970F0;
    s32 v24 = data_006970F4;
    mMoveContactDelegate.mOwner = this;
    mMoveContactDelegate.mFunction[0] = v23;
    mMoveContactDelegate.mFunction[1] = v24;
    mContactDelegate = (ContactDelegate*)&mMoveContactDelegate;
    s32 v25 = mModel->findJoint("head0");
    if (v25 != 0xFFFF) {
        mJointCallback.mHeadJoint = v25;
        H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[v25];
        h3dBoneTransform->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    s32 v27 = mModel->findJoint("chest");
    if (v27 != 0xFFFF) {
        mJointCallback.mChestJoint = v27;
        H3dBoneTransform* h3dBoneTransform2 = &mModel->mSkeletonState->mTransforms[v27];
        h3dBoneTransform2->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xB;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(cState_OpDemoWait, "cState_OpDemoWait", &EnemyIronSoldierBase::enterOpDemoWait, &EnemyIronSoldierBase::executeOpDemoWait, NULL);
    mStateMachine.registerState(cState_OpDemo, "cState_OpDemo", &EnemyIronSoldierBase::enterOpDemo, &EnemyIronSoldierBase::executeOpDemo, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyIronSoldierBase::enterWait, &EnemyIronSoldierBase::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyIronSoldierBase::enterMove, &EnemyIronSoldierBase::executeMove, NULL);
    mStateMachine.registerState(cState_MenaceWait, "cState_MenaceWait", &EnemyIronSoldierBase::enterMenaceWait, &EnemyIronSoldierBase::executeMenaceWait, NULL);
    mStateMachine.registerState(cState_Find, "cState_Find", &EnemyIronSoldierBase::enterFind, &EnemyIronSoldierBase::executeFind, NULL);
    mStateMachine.registerState(cState_FightMove, "cState_FightMove", &EnemyIronSoldierBase::enterFightMove, &EnemyIronSoldierBase::executeFightMove, NULL);
    mStateMachine.registerState(cState_FightAttack, "cState_FightAttack", &EnemyIronSoldierBase::enterFightAttack, &EnemyIronSoldierBase::executeFightAttack, NULL);
    mStateMachine.registerState(cState_Guard, "cState_Guard", &EnemyIronSoldierBase::enterGuard, &EnemyIronSoldierBase::executeGuard, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyIronSoldierBase::enterReaction, &EnemyIronSoldierBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyIronSoldierBase::enterDie, &EnemyIronSoldierBase::executeDie, NULL);
    setLaunchAnim(0xC, -1);
    mStunAnim = 0xD;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setKnockBackAnim(0xB, -1, 0x7FFF);
    mEnemyFlags |= 0x8000;
    createBall();
    updateBall();
    mHitCounter.mDuration = 4;
    mHitCounter.mRate = 0.25f;
    mHitCounter.mTime = 0;
    if (mHasMaterialAnim) {
        mMaterialAnim->update();
        mMaterialAnim->apply(mModel, 0);
    }
    mLeftHandJoint = mModel->findJoint("Lhand");
    setDieKnockBack(0xE, 0xF, -1, 0.2f, 0.0f, 0x14, false, 0x7FFF);
    mEnemyFlags |= 0x400000;
    if ((u16)mArgs[2] == 0) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_OpDemoWait);
    }
    updateModel(NULL, 0);
    updateBall();
}

bool EnemyBase::isStunned()
{
    return mReaction->isStunned();
}
