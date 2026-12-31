#include "Actor/Object/MojTombBase.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/PushPullActor.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojTombBase::executeClose()
{
    if (isHeldByPlayer() && PushPullActor::isPlayerPushing()) {
        setTargetFromPlayer();
        if (canMoveTo(&mTargetPosition)) mStateMachine.change(cState_Move);
    }
}

void MojTombBase::enterMove()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
    setFlag(0, true);
    playSE(sead::SafeString("SE_Tomb_MOVE"), NULL);
    mReleasesPlayer = true;
    mMoveDirection = 2;
}

void MojTombBase::enterOpen()
{
    AnimTrack* tracks = mAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    if (tracks->mFrame != endFrame) {
        tracks->mFrame = endFrame;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    mPrevTombPosition = mTombPosition;
    mTombPosition = mJointCallback.mPosition;
    updateMove();
    removeInteractCollider();
    AnimTrack* tracks2 = mAnimator->mTracks;
    f32 endFrame2 = tracks2->mEndFrame;
    if (tracks2->mFrame != endFrame2) {
        tracks2->mFrame = endFrame2;
        tracks2->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 0.0f;
    mReleasesPlayer = true;
}

void MojTombBase::enterClose()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    mPrevTombPosition = mTombPosition;
    mTombPosition = mJointCallback.mPosition;
    updateMove();
    AnimTrack* tracks2 = mAnimator->mTracks;
    if (tracks2->mFrame != 0.0f) {
        tracks2->mFrame = 0.0f;
        tracks2->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    mPrevTombPosition = mTombPosition;
    mTombPosition = mJointCallback.mPosition;
    updateMove();
}

bool MojTombBase::canMove(s32 direction)
{
    s32 v2;
    if ((u8)mStateMachine.mState == cState_Close && (s32)((u32)(*sPlayerMgr->mPlayerAngle + 0x20000000) >> 0x1E) == 2 && direction == 2 && PushPullActor::canMove(direction)) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

// The gravestone only moves away from a player who stands in front of it and faces north.
bool MojTombBase::canMoveTo(sead::Vector3f* position)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 v3;
    if ((u8)mStateMachine.mState == cState_Close && (s32)((u32)(*sPlayerMgr->mPlayerAngle + 0x20000000) >> 0x1E) == 2) {
        vector2.setSub(*position, *getMovePosition());
        vector = vector2;
        if ((s32)((u32)(angleOf(vector) + 0x20000000) >> 0x1E) == 2 && PushPullActor::canMoveTo(position)) {
            v3 = 1;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

void MojTombBase::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void MojTombBase::executeMove()
{
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    mPrevTombPosition = mTombPosition;
    mTombPosition = mJointCallback.mPosition;
    updateMove();
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Open);
    }
}

void MojTombBase::executeOpen()
{

}

MojTombBase::MojTombBase(ActorParam* param)
    : PushPullActor(param)
{
    s32 bb0[1];
    AnimRequest animRequest;
    f32 x;
    Animator* p2;
    mStateMachine.mOwner = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mPosition.x = 0.0f;
    mJointCallback.mPosition.y = 0.0f;
    mJointCallback.mPosition.z = 0.0f;
    mJointCallback.mJoint = -1;
    field<s32>(bb0, 0x0) = 1;
    mModel = createModel(1, 0, 0, field<s32>(bb0, 0x0), 0, 0);
    mAnimator = NULL;
    mTombPosition.x = 0.0f;
    mTombPosition.y = 0.0f;
    mTombPosition.z = 0.0f;
    mPrevTombPosition.x = 0.0f;
    mPrevTombPosition.y = 0.0f;
    mPrevTombPosition.z = 0.0f;
    mStaysOpen = param->mFlagNums[0] != 0 ? 1 : 0;
    mHeightTolerance = 1.0f;
    mCrushHeight = 0.001f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    p2 = new Animator(1, sEmptyString, 1);
    mAnimator = p2;
    (p2)->loadResource_00169688(0, sMojTombAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackNumMax = 3;
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    ActorModel* model2 = mModel;
    model2->setPriority(0x24);
    createShapes(0);
    createCollisionBody();
    field<u16>(bb0, 0x0) = 0xA4;
    mCollisionBody->mShape->mAttribute = 0xA4;
    s32 v17 = mModel->findJoint("Tomb");
    if (v17 != 0xFFFF) {
        mJointCallback.mJoint = v17;
        H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[v17];
        h3dBoneTransform->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Close, "cState_Close", &MojTombBase::enterClose, &MojTombBase::executeClose, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &MojTombBase::enterMove, &MojTombBase::executeMove, NULL);
    mStateMachine.registerState(cState_Open, "cState_Open", &MojTombBase::enterOpen, &MojTombBase::executeOpen, NULL);
    if (!mStaysOpen || !isFlagOn(0)) {
        mStateMachine.change(cState_Close);
    } else {
        mStateMachine.change(cState_Open);
    }
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    mPrevTombPosition = mTombPosition;
    mTombPosition = mJointCallback.mPosition;
    updateMove();
}

void PushPullActor::updateMove()
{
    f32 x;
    f32 z;
    f32 y;
    if (!mMovesFreely) {
        sead::Vector3f* movePosition = getMovePosition();
        x = mTargetPosition.x;
        z = mTargetPosition.z;
        f32 x2 = movePosition->x - x;
        f32 z2 = mVelocity.z;
        f32 x3 = movePosition->z - z;
        f32 x4 = mVelocity.x;
        if (!(x2 * x2 + x3 * x3 < x4 * x4 + z2 * z2)) {
            mPosition.setAdd(mPosition, mVelocity);
        } else {
            y = mPosition.y;
            f32 y2 = mVelocity.y;
            mPosition.x = x;
            mPosition.z = z;
            mWaitFrames = 0x1E;
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
            mPosition.y = y + y2;
        }
    } else {
        mPosition.setAdd(mPosition, mVelocity);
        mMovesFreely = false;
    }
    sead::Vector3f* movePosition7 = getMovePosition();
    f32 x13 = movePosition7->y + mInteractHeight;
    f32 x14 = movePosition7->x;
    sead::Vector3f* vector3f = &mInteractShape->mPosition;
    f32 z3 = movePosition7->z;
    vector3f->x = x14;
    vector3f->y = x13;
    vector3f->z = z3;
    f32 interactHeight = mInteractHeight;
    f32 bodyHeight = mBodyHeight;
    sead::Vector3f* vector3f2 = &mBodyShape->mPosition;
    vector3f2->x = x14;
    vector3f2->y = x13 - interactHeight + bodyHeight;
    vector3f2->z = z3;
    mCollisionBody->update();
    mIsPlayerWalkingInto = false;
    mTestsPull = false;
    mTestsPush = false;
}

sead::Vector3f* MojTombBase::getMovePosition()
{
    return &mTombPosition;
}

void MojTombBase::getMoveDelta(sead::Vector3f* delta)
{
    delta->x = 0.0f;
    delta->y = 0.0f;
    delta->z = 0.0f;
}

s32 MojTombBase::getAction(ActionInfo* info)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (2 == (s32)((u32)(*sPlayerMgr2->mPlayerAngle + 0x20000000) >> 0x1E)) {
        sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
        vector2.setSub(*playerPosition, *getMovePosition());
        vector = vector2;
        s32 v2 = angleOf(vector) + 0x20000000;
        if ((s32)((u32)v2 >> 0x1E) == 0) return PushPullActor::getAction(info);
    }
    return 0;
}

sead::Vector3f* MojTombBase::getPrevMovePosition()
{
    return &mPrevTombPosition;
}

bool MojTombBase::isAtTarget()
{
    return true;
}

s32 MojTombBase::getHoldFrames()
{
    return 0x2E;
}

bool PushPullActor::isPlayerPushing()
{
    return sPlayerMgr->isPushing();
}
