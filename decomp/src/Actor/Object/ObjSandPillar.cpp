#include "Actor/Object/ObjSandPillar.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/KclShape.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A29BC;
extern s32 data_006A29C0;
extern const char* data_0070F9C0;

void ObjSandRod::removePillar(s32 pillarId)
{
    s16 pillarNum = mPillarNum;
    s32 i = 0;
    if (pillarNum > 0) {
        for (;;) {
            s32* pillar = &mPillarIds[safeIndex(i, 16)];
            if (*pillar == pillarId) break;
            i++;
            if (pillarNum <= i) return;
        }
        if (pillarNum - 1 > i) {
            do {
                s32* to = &mPillarIds[safeIndex(i, 16)];
                s32* from = &mPillarIds[safeIndex(i + 1, 16)];
                i++;
                *to = *from;
            } while (mPillarNum - 1 > i);
        }
        mPillarNum = (u16)mPillarNum - 1;
    }
}

void ObjSandPillar::setUpBody(CollisionBody* body, CollisionShape* shape, s32 code)
{
    s32 ownerId3;
    s32 ownerId[1];
    sead::Vector3f offset;
    sead::Vector3f center;
    field<s32>(shape, 0x58) = bits(mSize.x);
    field<s32>(shape, 0x5C) = bits(mSize.y);
    field<s32>(shape, 0x60) = bits(mSize.z);
    s32 attribute = code & 0x1F | 0xC0;
    field<u16>(ownerId, 0x0) = attribute;
    shape->mAttribute = attribute;
    f32 offsetY = mSize.y * 0.5f - 5.5f;
    offset.x = 0.0f;
    offset.y = offsetY;
    offset.z = 0.0f;
    center.setAdd(mPosition, offset);
    shape->mPosition = center;
    shape->update();
    if (body) {
        body->mShape = shape;
        body->update();
        ownerId3 = mId;
        body->setOwner(&ownerId3);
        body->mRoom = (u16)mRoom;
    }
}

void ObjSandPillar::executeDestroy()
{
    if (mHasBody && 0x41900000 <= bits(mAnimator->mTracks->mFrame)) removeBodies();
    if (mIsBreakRequested && !mIsBroken && 0x40A00000 <= bits(mAnimator->mTracks->mFrame) && !mHasBody) mIsBroken = true;
    updateModel();
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mIsDead = true;
        if (mHasBody) {
            removeBodies();
            if (mIsBreakRequested && !mHasBody) mIsBroken = true;
        }
    }
}

void ObjSandPillar::enterWait()
{

}

void ObjSandPillar::destroy()
{
    s8 state = mStateMachine.mState;
    if (state == 0) {
        mIsDead = true;
        removeBodies();
        return;
    }
    if (state == 1) mStateMachine.change(cState_DestroyWait);
}

void ObjSandPillar::removeBodies()
{
    if (mHasBody) {
        sCollisionMgr->removeBody(mBody);
        mHasBody = false;
    }
    if (mHasRiseBody) {
        sCollisionMgr->removeBody(mRiseBody);
        mHasRiseBody = false;
    }
}

void ObjSandPillar::enterExist()
{
    AnimRequest request;
    f32 x;
    mPosition.y -= -3.0f;
    request.mTrackNumMax = 3;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = false;
    request.mBlendFrames = 0xA;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mRiseAnimator->play(&request);
    AnimTrack* tracks = mRiseAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mRiseAnimator->mTracks->mSpeed = 1.0f;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNumMax = 3;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    AnimTrack* tracks2 = mAnimator->mTracks;
    if (tracks2->mFrame != 0.0f) {
        tracks2->mFrame = 0.0f;
        tracks2->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
    mEventPlayer.setVariation((mSize.x == mSize.z ? 1 : 0) ^ 1);
    playSE(sead::SafeString("SE_SandPillar_GROW_UP"), NULL);
}

void ObjSandPillar::updateModel()
{
    sead::Vector3f vector;
    sead::Vector3f offset;
    f32 x;
    f32 y;
    f32 nextRate;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    if ((u8)mStateMachine.mState != cState_Wait) {
        mRiseAnimator->update();
        mRiseAnimator->apply(mModel, 0);
        mAnimator->update();
        mAnimator->apply(mModel, 0);
        mModel->updateMatrix();
        s8 state = mStateMachine.mState;
        if (state == 1 || state == 2 || (state == 3 && mHasBody)) {
            if (mIsRiseMeshVisible) {
                AnimTrack* tracks = mRiseAnimator->mTracks;
                if (!tracks->mIsLoop) {
                    f32 frame = tracks->mFrame;
                    if (!(tracks->mSpeed >= 0.0f)) {
                        if (!(frame <= 0.0f)) goto L65;
                    } else if (frame != tracks->mEndFrame) {
                        goto L65;
                    }
                    s32 riseMesh = mModel->findMesh((const char*)((s32*)&data_0070F9C0)[((mSize.x == mSize.z ? 1 : 0) ^ 1)]);
                    mModel->setMeshVisible(false, riseMesh);
                    mIsRiseMeshVisible = false;
                    mIsRisen = true;
                }
            }
        L65:;
            f32 topHeight = field<f32>(mModel->mSkeletonState->mTransforms, 0x6C);
            if (!mIsRisen && topHeight >= 0.0f) mIsRisen = true;
            y = mSize.y;
            offset.x = 0.0f;
            offset.y = topHeight + y * 0.5f;
            offset.z = 0.0f;
            vector.setAdd(mPosition, offset);
            CollisionShape* shape = mShape;
            shape->mPosition = vector;
            mShape->update();
            CollisionShape* breakShape = mBreakShape;
            breakShape->mPosition = vector;
            mBreakShape->update();
            if (!mHasRiseBody) return;
            f32 rate = 1.0f;
            if (!mIsUnderPlayer) {
                if (mRiseBodyRate < 1.0f) {
                    s32 standingId = 0;
                    if (!mIsPlayers) {
                        Actor* actor = sActorMgr->mTable.findById(mOwnerId);
                        EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
                        if (enemyShadowLink) standingId = enemyShadowLink->mAttackerId;
                    } else {
                        standingId = sPlayerMgr->getGroundActorId();
                    }
                    if (standingId == mId) {
                        mIsUnderPlayer = true;
                        goto LC8;
                    }
                    if (mIsUnderPlayer) goto LC8;
                }
                f32 risenRate = topHeight / mSize.y + rate;
                if (risenRate > 0.9f) goto LD7;
                if (risenRate < 0.0f) {
                    mRiseBodyRate = 0.05f;
                    goto LE5;
                }
                mRiseBodyRate = 0.05f + powf(risenRate * 1.1111112f, 2.0f) * 0.95f;
                goto LE5;
            }
        LC8:;
            nextRate = mRiseBodyRate + 0.1f;
            mRiseBodyRate = nextRate;
            if (nextRate <= 1.0f) rate = nextRate;
        LD7:;
            mRiseBodyRate = rate;
        LE5:;
            field<f32>(mRiseShape, 0x58) = mSize.x * mRiseBodyRate;
            field<f32>(mRiseShape, 0x60) = mSize.z * mRiseBodyRate;
            mRiseShape->update();
            mRiseBody->update();
        }
        if (mHasRiseBody && mIsRisen) {
            sCollisionMgr->removeBody(mRiseBody);
            mHasRiseBody = false;
        }
    }
}

void ObjSandPillar::executeDestroyWait()
{
    updateModel();
    if (sPlayerMgr->mWallInfo->mActorId != mId && !mIsRiseMeshVisible) mStateMachine.change(cState_Destroy);
}

void ObjSandPillar::enterDestroy()
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = false;
    request.mBlendFrames = 0xA;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
    if (!mIsBreaking) {
        mIsBreaking = true;
        mBody->mShape = mBreakShape;
    }
    playSE(sead::SafeString("SE_SandPillar_BREACK"), NULL);
}

void ObjSandPillar::enterDestroyWait()
{

}

// Whoever stands on the pillar must not be carried or blocked once a new row rises.
void ObjSandPillar::removeBodiesUnderOwner()
{
    if ((unk49D != 0 || mIsInterrupted) && (mHasBody || mHasRiseBody)) {
        s32 standingId = 0;
        if (!mIsPlayers) {
            Actor* actor = sActorMgr->mTable.findById(mOwnerId);
            EnemyShadowLink* enemyShadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
            if (enemyShadowLink) standingId = enemyShadowLink->mAttackerId;
        } else {
            standingId = sPlayerMgr->getGroundActorId();
        }
        if (standingId == mId) removeBodies();
    }
}

s32 ObjSandPillar::create(s32 rodId, sead::Vector3f* position, s32 delay, s32 isLong, f32 sizeX, f32 sizeZ, f32 sizeY)
{
    s32 param[178];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjSandPillar);
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mScale.x = sizeX;
    ((ActorParam*)param)->mScale.y = sizeY;
    ((ActorParam*)param)->mScale.z = sizeZ;
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mParentId = rodId;
    ((ActorParam*)param)->mFloatArg = isLong != 0 ? 1.0f : 0.0f;
    ActorBase* actor = sActorMgr->spawn(((ActorParam*)param), 0);
    ObjSandPillar* pillarOrNull = sead::DynamicCast<ObjSandPillar>(actor);
    ObjSandPillar* pillar = pillarOrNull ? pillarOrNull : pillarOrNull;
    if ((u8)pillar->mStateMachine.mState == 0) {
        if (delay == 0) {
            pillar->mStateMachine.change(ObjSandPillar::cState_Exist);
        } else {
            pillar->mStartTimer.mDuration = delay;
            pillar->mStartTimer.mRate = 1.0f / (f32)(u32)delay;
            pillar->mStartTimer.mTime = 0;
        }
    }
    return actor->mId;
}

bool ObjSandPillar::onContact()
{
    return true;
}

void ObjSandPillar::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    removeBodiesUnderOwner();
    mFrameCounter++;
}

void ObjSandPillar::executeWait()
{
    Actor* rodBase = sActorMgr->mTable.findById(mRodId);
    ObjSandRod* rod = sead::DynamicCast<ObjSandRod>(rodBase);
    if (!rod || !rod->mIsDestroyRequested) {
        if (mIsPlayers && (u32)mFrameCounter < 5 && !sPlayerMgr->isPlayerState(0x54) && !sPlayerMgr->isPlayerState(0x55)) {
            rod->removePillar(mId);
            mIsDead = true;
            if (mHasBody) removeBodies();
        }
        u32 time = mStartTimer.mTime;
        if (time < mStartTimer.mDuration) {
            mStartTimer.mTime = (s32)time + 1;
        } else {
            mStateMachine.change(cState_Exist);
        }
    } else {
        rod->removePillar(mId);
        mIsDead = true;
        if (mHasBody) removeBodies();
    }
}

ObjSandPillar::ObjSandPillar(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f vector;
    sead::Vector3f offset;
    s32 ownerId;
    f32 x;
    f32 y;
    f32 z;
    s32 isHalf;
    const char* modelName;
    s32 v = data_006A29BC;
    s32 v2 = data_006A29C0;
    mBodyDelegate.mOwner = this;
    mBodyDelegate.mFunction[0] = v;
    mBodyDelegate.mFunction[1] = v2;
    mStateMachine.mOwner = NULL;
    mRodPosition.x = 0.0f;
    mRodPosition.y = 0.0f;
    mRodPosition.z = 0.0f;
    mRodAngle = 0;
    mBody = new CollisionBody();
    mShape = createShape(0);
    mBreakShape = createShape(0);
    mRiseBody = NULL;
    mRiseShape = NULL;
    mRodId = 0;
    mStartTimer.mDuration = 0xFFFF;
    mStartTimer.mRate = 0.000015259022f;
    mStartTimer.mTime = 0;
    mModel = NULL;
    mRiseAnimator = NULL;
    mAnimator = NULL;
    mIsRiseMeshVisible = true;
    mHasBody = true;
    mHasRiseBody = false;
    mIsBroken = false;
    mIsBreakRequested = false;
    mIsBreaking = false;
    mIsRisen = false;
    mRiseBodyRate = 0.0f;
    mIsUnderPlayer = false;
    unk49D = 0;
    mIsInterrupted = false;
    mOwnerId = 0;
    mFrameCounter = 0;
    mIsLong = param->mFloatArg != 0.0f ? 1 : 0;
    mRodId = param->mParentId;
    mSize.x = param->mScale.x;
    mSize.y = param->mScale.y;
    z = param->mScale.z;
    mSize.z = z;
    f32 sizeX = mSize.x;
    if (sizeX == z) {
        isHalf = 0;
        modelName = "SandPillar";
    } else {
        isHalf = 1;
        modelName = "SandPillarHalf";
        if (sizeX < z) mAngle = 0x40000000;
    }
    mModel = createModel(1, isHalf, 0, true, 0, 0);
    s32 riseMesh = mModel->findMesh((const char*)((s32*)&data_0070F9C0)[isHalf]);
    mModel->setMeshVisible(true, riseMesh);
    s32 mesh = mModel->findMesh(sSandPillarMeshNames[isHalf]);
    mModel->setMeshVisible(true, mesh);
    mRiseAnimator = new Animator(1, sEmptyString, 1);
    mRiseAnimator->loadResource_00169688(0, modelName, mProfile->mModelResources[isHalf]);
    mRiseAnimator->createBuffers(-1, -1, NULL);
    mAnimator = new Animator(2, sEmptyString, 1);
    mAnimator->loadResource(0, modelName, mProfile->mModelResources[isHalf]);
    mAnimator->loadResource(1, "Break", mProfile->mModelResources[isHalf]);
    mAnimator->createBuffers(-1, -1, NULL);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjSandPillar::enterWait, &ObjSandPillar::executeWait, NULL);
    mStateMachine.registerState(cState_Exist, "cState_Exist", &ObjSandPillar::enterExist, &ObjSandPillar::executeExist, NULL);
    mStateMachine.registerState(cState_DestroyWait, "cState_DestroyWait", &ObjSandPillar::enterDestroyWait, &ObjSandPillar::executeDestroyWait, NULL);
    mStateMachine.registerState(cState_Destroy, "cState_Destroy", &ObjSandPillar::enterDestroy, &ObjSandPillar::executeDestroy, NULL);
    setUpBody(mBody, mShape, 3);
    setUpBody(NULL, mBreakShape, 4);
    mBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBodyFirst(mBody, 1);
    Actor* rodBase = sActorMgr->mTable.findById(mRodId);
    ObjSandRod* rod = sead::DynamicCast<ObjSandRod>(rodBase);
    mIsPlayers = true;
    if (rod) {
        bool v34 = rod->isPlayers();
        mIsPlayers = v34;
        if (v34) {
            mOwnerId = 0;
        } else {
            mOwnerId = rod->mOwnerId;
        }
        mRodPosition = rod->mPosition;
        mRodAngle = rod->mAngle;
    }
    if (mIsPlayers) {
        CollisionShape* collisionShape = createShape(0);
        mRiseShape = collisionShape;
        field<f32>(collisionShape, 0x58) = mSize.x * 0.05f;
        field<s32>(mRiseShape, 0x5C) = bits(mSize.y);
        field<f32>(mRiseShape, 0x60) = mSize.z * 0.05f;
        mRiseShape->mAttribute = 0x225;
        y = mSize.y;
        CollisionShape* riseShape = mRiseShape;
        offset.x = 0.0f;
        offset.y = y * 0.5f;
        offset.z = 0.0f;
        vector.setAdd(mPosition, offset);
        f32 y2 = vector.y;
        f32 z2 = vector.z;
        riseShape->mPosition.x = vector.x;
        riseShape->mPosition.y = y2;
        riseShape->mPosition.z = z2;
        mRiseShape->update();
        CollisionBody* p5 = new CollisionBody();
        mRiseBody = p5;
        field<s32>(p5, 0x18) = (s32)mRiseShape;
        mRiseBody->update();
        ownerId = mId;
        mRiseBody->setOwner(&ownerId);
        mRiseBody->mRoom = (u16)mRoom;
        sCollisionMgr->addBodyFirst(mRiseBody, 1);
        mHasRiseBody = true;
        mRodPosition = rod->mPosition;
    }
    mStateMachine.change(cState_Wait);
    mPosition.y += -3.0f;
    updateModel();
}

ObjSandPillar::~ObjSandPillar()
{

}

void insertListNodeFirst(sead::ListImpl* list, sead::ListNode* node)
{
    sead::ListNode* next = list->mStartEnd.mNext;
    list->mStartEnd.mNext = node;
    node->mPrev = &list->mStartEnd;
    node->mNext = next;
    if (next) next->mPrev = node;
}

void CollisionMgr::addBodyFirst(CollisionBody* body, s32 layer)
{
    sead::ListImpl* list;
    sead::ListImpl* oldList;
    CollisionBodyListNode* node;
    f32 x;
    body->mLayer = layer;
    KclShape* kclShape = body->mKclShape;
    if (kclShape) {
        x = kclShape->mPosition.x;
        kclShape->mLastPosition.x = x;
        kclShape->mLastPosition.y = kclShape->mPosition.y;
        kclShape->mLastPosition.z = kclShape->mPosition.z;
        kclShape->mPrevPosition.x = x;
        kclShape->mPrevPosition.y = kclShape->mPosition.y;
        kclShape->mPrevPosition.z = kclShape->mPosition.z;
    }
    CollisionShape* shape = body->mShape;
    if (shape) {
        f32 x2 = shape->mPosition.x;
        shape->mLastPosition.x = x2;
        shape->mLastPosition.y = shape->mPosition.y;
        shape->mLastPosition.z = shape->mPosition.z;
        shape->mPrevPosition.x = x2;
        shape->mPrevPosition.y = shape->mPosition.y;
        shape->mPrevPosition.z = shape->mPosition.z;
    }
    s16 room = body->mRoom;
    if (room >= 0) {
        oldList = body->mListNode.mList;
        node = &body->mListNode;
        list = (sead::ListImpl*)((u8*)sMapMgr->mRooms + (s16)room * (s16)0x143 * 4 + 0x1CF0);
        if ((u32)layer < 6) list = &list[layer];
        if (!oldList) goto L42;
    } else {
        oldList = body->mListNode.mList;
        node = &body->mListNode;
        list = &mGlobalLists.mBodies[safeIndex(layer, 6)];
        if (!oldList) goto L42;
    }
    node->mList = NULL;
    node->mNode.erase();
    oldList->mCount--;
L42:;
    node->mList = list;
    insertListNodeFirst(list, &node->mNode);
    list->mCount++;
}

bool ObjSandRod::isPlayers()
{
    return mOwnerId == 0 ? 1 : 0;
}
