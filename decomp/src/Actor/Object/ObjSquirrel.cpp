#include "Actor/Object/ObjSquirrel.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Field/Course.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjSquirrel::leaveWhenOutOfView()
{
    if (!isSphereInView(sWorldRenderer, &mPosition, 2.0f)) {
        if ((u16)mArgs[2] == 0) {
            mIsDead = true;
        } else {
            AnimTrack* tracks = mAnimator->mTracks;
            f32 endFrame = tracks->mEndFrame;
            if (AnimTrack::isFramePassed(endFrame, tracks->mFrame, tracks->mPrevFrame, endFrame)) mStateMachine.change(cState_OutScreen);
        }
    }
}

void ObjSquirrel::enterWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 kind = mKind;
    if (kind != 0) kind = 1;
    playAnim(kind);
    mWaitTime = (s32)sPadMgr->mRandom.getU32(5) + 1;
    mWaitCount = 0;
}

// The animations: 0 wait, 1 a second way to wait, 2 look around, 3 run.
void ObjSquirrel::playAnim(s32 anim)
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = anim;
    request.mBlendFrames = 0xA;
    request.mTrackNum = 1;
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
}

void ObjSquirrel::enterBattleWait()
{
    f32 x;
    sPadMgr->mRandom.getU32();
    playAnim(1);
    mWaitTime = (s32)sPadMgr->mRandom.getU32(0x64) + 0x64;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void ObjSquirrel::enterBattleWalk()
{
    sead::Vector3f toTarget;
    f32 x;
    playAnim(3);
    mStep = 0;
    toTarget.y = 0.0f;
    toTarget.x = sPadMgr->mRandom.getF32() * 30.0f + -15.0f + 0.0f;
    toTarget.z = sPadMgr->mRandom.getF32() * 30.0f + -15.0f + 0.0f;
    toTarget.setSub(toTarget, mPosition);
    mTargetAngle = angleOf(toTarget);
    mWaitTime = (s32)sPadMgr->mRandom.getU32(0x64) + 0x32;
}

bool ObjSquirrel::isInRange()
{
    bool v = Actor::isInRange();
    if (!v) {
        s8 state = mStateMachine.mState;
        if (state == 2) {
            if (mStep != 1) return v;
        } else if (state != 3) {
            return v;
        }
        v = true;
    }
    return v;
}

void ObjSquirrel::enterBattleEscape()
{
    playAnim(3);
}

void ObjSquirrel::calc()
{
    sead::Vector3f push;
    f32 x;
    f32 z;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mPosition.setAdd(mPosition, mVelocity);
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        push.x = 0.0f;
        push.y = 0.0f;
        push.z = 0.0f;
        checkHitInRoom(&push, mShape, NULL, 0x108, NULL, NULL);
        if (push.x != 0.0f || push.y != 0.0f || push.z != 0.0f) {
            mStateMachine.change(cState_BattleEscape);
            mTargetAngle = angleOf(push);
            f32 pushX = push.x;
            z = push.z;
            f32 speed = __builtin_sqrtf(pushX * pushX + z * z) * 10.0f + 1.3f;
            Animator* animator = mAnimator;
            if (speed > 1.5f) speed = 1.5f;
            animator->mTracks->mSpeed = speed;
            push.setMul(push, 0.5f);
            mPosition.setAdd(mPosition, push);
        } else {
            mAnimator->mTracks->mSpeed = 1.3f;
        }
        approach(&mJointCallback.mAngle, mTargetAngle - mAngle, 0.15f);
    }
    Animator* animator2 = mAnimator;
    if (animator2) {
        animator2->update();
        mAnimator->apply(mModel, 0);
    }
    Animator* subAnimator = mSubAnimator;
    if (subAnimator) {
        subAnimator->update();
        mSubAnimator->apply(mModel, 0);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
}

void ObjSquirrel::executeWait()
{
    if (mFlagNums[0] == 0) {
        if (!isPlayerInRange(4.0f, 0.0f)) goto L16;
    } else if (!isFlagOn(0)) {
        goto L16;
    }
    mStateMachine.change(cState_Escape);
    return;
L16:;
    AnimTrack* tracks = mAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    if (AnimTrack::isFramePassed(endFrame, tracks->mFrame, tracks->mPrevFrame, endFrame)) {
        s32 waitCount = (s32)mWaitCount + 1;
        mWaitCount = waitCount;
        if (mWaitTime <= (u32)waitCount) mStateMachine.change(cState_Search);
    }
}

void ObjSquirrel::executeWalk()
{
    s32 step = mStep;
    if (step == 0) {
        if (isSphereInView(sWorldRenderer, &mPosition, 0.0f)) {
            setVelocity(mAngle, 0.06f);
            mStep = 1;
        }
    } else if (step == 1) {
        leaveWhenOutOfView();
    }
}

ObjSquirrel::ObjSquirrel(ActorParam* param)
    : Actor(param), mModel(createModel(1, 0, 0, true, 0, 0)), mShadow(createShadow(0))
{
    s32 ownerId;
    f32 x;
    mAnimator = NULL;
    mSubAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mKind = 0;
    mStep = 0;
    mWaitTime = 1;
    mWaitCount = 0;
    unk450 = 1.0f;
    unk454 = 1.0f;
    unk458 = 1.0f;
    mTargetAngle = 0;
    mShape = NULL;
    mCollider = new Collider();
    mOutScreenTimer.mTime = 0;
    mOutScreenTimer.mDuration = 0;
    mOutScreenTimer.mRate = 1.0f;
    mRailStart = *&sead::Vector3f::zero;
    mRailLength = 0.0f;
    f32 x13 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    void* rail = NULL;
    mReturnStart.z = sead::Vector3f::zero.z;
    mReturnStart.x = x13;
    mReturnStart.y = y;
    mReturnDistance = 0.0f;
    ActorModel* model = mModel;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mModel = model;
    mJointCallback.mBodyJoint = -1;
    mJointCallback.mAngle = 0;
    mJointCallback.mFollowJoint = -1;
    mJointCallback.mFollowJoint2 = -1;
    field<s32>(this, 0x4B0) = 0;
    mJointCallback.mHeadPosition.x = 0.0f;
    mJointCallback.mHeadPosition.y = 0.0f;
    mJointCallback.mHeadPosition.z = 0.0f;
    mJointCallback.mFollowPosition.x = 0.0f;
    mJointCallback.mFollowPosition.y = 0.0f;
    mJointCallback.mFollowPosition.z = 0.0f;
    if (param->mRailCount != 0) {
        s32 railId = param->mRails[0];
        if (railId >= 0 && param->mRails[1] >= 0) {
            MapMgr* sMapMgr2 = sMapMgr;
            if ((sMapMgr2->hasRails() ^ 1) == 0) {
                sead::PtrArrayImpl* railList = sMapMgr2->getRails();
                if ((u32)railList->mPtrNum > (u32)railId) {
                    rail = railList->mPtrs[railId];
                    if (rail) {
                        s32 points = field<s32>(rail, 0x28);
                        if (points == 0 || field<s32>(rail, 0x20) == 0) goto LCC;
                        s32 firstPoint = field<s32>(points, 0x0);
                        if (firstPoint == 0) goto LCC;
                        mRailStart.x = field<f32>(firstPoint, 0x18);
                        mRailStart.y = field<f32>(firstPoint, 0x1C);
                        mRailStart.z = field<f32>(firstPoint, 0x20);
                        s32 railPoints = field<s32>(rail, 0x28);
                        if (railPoints == 0) goto LCC;
                        s32 pointNum = field<s32>(rail, 0x20);
                        if ((u32)pointNum <= (u32)(pointNum - 1)) goto LCC;
                        s32 lastPoint = field<s32>(railPoints, pointNum * 4 - 0x4);
                        if (lastPoint == 0) goto LCC;
                        f32 x14 = field<f32>(firstPoint, 0x20);
                        copy<2>(&mPosition, (void*)(firstPoint + 0x18));
                        mPosition.z = x14;
                        f32 dx = mPosition.x - field<f32>(lastPoint, 0x18);
                        f32 dz = x14 - field<f32>(lastPoint, 0x20);
                        mRailLength = __builtin_sqrtf(dx * dx + dz * dz);
                        mAngle = getAngleTo(&mPosition, (sead::Vector3f*)(lastPoint + 0x18), 0);
                        goto LAC;
                    }
                }
            }
            mIsDead = true;
            return;
        }
    LCC:;
        mIsDead = true;
        return;
    }
LAC:;
    mAnimator = createAnimator(4, true);
    ModelResource* modelResources = mProfile->mModelResources[0];
    for (s32 i = 0; i < 4; i++) {
        mAnimator->loadResource_00169688(i, sObjSquirrelAnimNames[i], modelResources);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        const char* headName = sObjSquirrelHeadJointName.cstr();
        s32 headJoint = mModel->findJoint(headName);
        mJointCallback.mHeadJoint = headJoint;
        H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[headJoint];
        h3dBoneTransform->mFlags |= 16;
        const char* bodyName = sObjSquirrelBodyJointName.cstr();
        s32 bodyJoint = mModel->findJoint(bodyName);
        mJointCallback.mBodyJoint = bodyJoint;
        H3dBoneTransform* h3dBoneTransform2 = &mModel->mSkeletonState->mTransforms[bodyJoint];
        h3dBoneTransform2->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
        mJointCallback.mHeadJoint = mModel->findJoint(sObjSquirrelHeadJointName);
        mJointCallback.mBodyJoint = mModel->findJoint(sObjSquirrelBodyJointName);
    }
    CollisionShape* collisionShape = createShape(0);
    mShape = collisionShape;
    collisionShape->mPosition = mPosition;
    mShape->update();
    mCollider->unk3C = 0.8f;
    ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, NULL, 0x10C);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    makeMatrixY(&model2->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
    s32 kindArg = (u8)(u16)mArgs[1];
    mKind = kindArg;
    if ((u32)kindArg >= 4) mKind = 0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjSquirrel::enterWait, &ObjSquirrel::executeWait, NULL);
    mStateMachine.registerState(cState_Search, "cState_Search", &ObjSquirrel::enterSearch, &ObjSquirrel::executeSearch, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &ObjSquirrel::enterWalk, &ObjSquirrel::executeWalk, NULL);
    mStateMachine.registerState(cState_Escape, "cState_Escape", &ObjSquirrel::enterEscape, &ObjSquirrel::executeEscape, NULL);
    mStateMachine.registerState(cState_OutScreen, "cState_OutScreen", &ObjSquirrel::enterOutScreen, &ObjSquirrel::executeOutScreen, NULL);
    mStateMachine.registerState(cState_RailMove, "cState_RailMove", &ObjSquirrel::enterRailMove, &ObjSquirrel::executeRailMove, NULL);
    mStateMachine.registerState(cState_Return, "cState_Return", &ObjSquirrel::enterReturn, &ObjSquirrel::executeReturn, NULL);
    mStateMachine.registerState(cState_BattleWait, "cState_BattleWait", &ObjSquirrel::enterBattleWait, &ObjSquirrel::executeBattleWait, NULL);
    mStateMachine.registerState(cState_BattleEscape, "cState_BattleEscape", &ObjSquirrel::enterBattleEscape, &ObjSquirrel::executeBattleEscape, NULL);
    mStateMachine.registerState(cState_BattleWalk, "cState_BattleWalk", &ObjSquirrel::enterBattleWalk, &ObjSquirrel::executeBattleWalk, NULL);
    Course course2 = sStageMgr->mLocation.mCourse;
    if (course2 == cCourse_CrossBattle || course2 == cCourse_TestCrossBattle) {
        mStateMachine.change(cState_BattleWait);
    } else if (!rail) {
        u8 kind = mKind;
        if (kind == 2 || kind == 3) {
            mStateMachine.change(cState_Walk);
        } else {
            mStateMachine.change(cState_Wait);
        }
    } else {
        mStateMachine.change(cState_RailMove);
    }
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    Animator* subAnimator = mSubAnimator;
    if (subAnimator) {
        subAnimator->update();
        mSubAnimator->apply(mModel, 0);
    }
    mFlags |= 2;
}

ObjSquirrel::~ObjSquirrel()
{

}
