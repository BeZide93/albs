#include "Actor/Object/MojSoliderPaint.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojSoliderPaint::executeAppear()
{
    if ((u16)mArgs[1] == 0) {
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        f32 offsetX = mPosition.x - playerPosition->x;
        f32 offsetZ = mPosition.z - playerPosition->z;
        if (offsetX * offsetX + offsetZ * offsetZ >= 25.0f) {
            mTimer = 0;
        } else {
            s32 v = mTimer + 1;
            mTimer = v;
            if (v > 0x28) summonEnemy();
        }
    }
}

void MojSoliderPaint::summonEnemy()
{
    s32 summonerId;
    s32 angleX[2];
    s16 enemyKind = mArgs[0];
    s32 kind = 5;
    if (enemyKind == 0) {
        kind = 3;
    } else if (enemyKind == 1) {
        kind = 4;
    } else if (enemyKind == 2) {
        kind = 1;
    } else if (enemyKind != 3) {
        kind = 2;
    }
    s32 hasFlag = 0;
    u16 v3 = mFlagNums[1];
    summonerId = mId;
    s32 startAngleX = mStartAngleX;
    if (v3 != 0) hasFlag = 1;
    field<s32>(angleX, 0x0) = startAngleX;
    requestMediumSummons(&mPosition, &mAngle, &summonerId, kind, true, (s32*)angleX, hasFlag);
    if (mFlagNums[0] != 0) setFlag(0, true);
    mStateMachine.change(cState_Erase);
}

void MojSoliderPaint::executeDisappear()
{
    if (mFlagNums[1] != 0 && isFlagOn(1)) mStateMachine.change(cState_ChangeAppear);
}

void MojSoliderPaint::enterErase()
{
    mIsDead = true;
}

void MojSoliderPaint::enterAppear()
{
    mCollisionBody.mIsEnabled = true;
}

void MojSoliderPaint::executeChangeAppear()
{
    f32 scale = mModelScale + 0.05f;
    mModelScale = scale;
    if (scale < 1.0f) return;
    mModelScale = 1.0f;
    mStateMachine.change(cState_ChangeAppearWait);
}

void MojSoliderPaint::enterDisappear()
{
    mCollisionBody.mIsEnabled = false;
}

void MojSoliderPaint::updateModel()
{
    f32 x;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mStartAngleX, mAngle, &mPosition);
    mModel->updateMatrix();
    ActorModel* model2 = mModel;
    f32 modelScale = mModelScale;
    u32 flags = model2->mFlags;
    model2->mScale.x = modelScale;
    model2->mFlags = flags | 0x40000000;
    model2->mScale.y = modelScale;
    model2->mScale.z = modelScale;
    s8 state = mStateMachine.mState;
    s32 v9 = state;
    s32 v10 = 0;
    if (v9 != v10) {
        v9 = state;
        v10 = 2;
        if (v9 != v10) {
            v9 = state;
            v10 = 3;
        }
    }
    ActorModel* model3 = mModel;
    if (v9 != v10) {
        model3->setVisible(false);
        return;
    }
    model3->setVisible(true);
    updateShape();
}

void MojSoliderPaint::updateShape()
{
    sead::Vector3f offset;
    sead::Matrix33f rotation;
    f32 x;
    makeRotationZXY(&mShape->mRotation, mStartAngleX, mAngle, 0);
    sead::Vector3f* size = &mShape->mSize;
    size->x = 1.6f;
    size->y = 1.0f;
    size->z = 1.0f;
    offset.x = 0.0f;
    offset.y = 0.8f;
    offset.z = -0.1f;
    makeRotationXY(&rotation, mStartAngleX, mAngle);
    transformVector(&offset, &rotation, &offset);
    offset.setAdd(offset, mPosition);
    CollisionShapeOrientedBox* shape = mShape;
    shape->mPosition = offset;
    mShape->update();
}

void MojSoliderPaint::executeChangeAppearWait()
{
    if (mFlagNums[1] != 0) {
        s32 v = mTimer + 1;
        mTimer = v;
        if (v > 0x28) summonEnemy();
    }
}

void MojSoliderPaint::enterChangeAppear()
{
    mModelScale = 0.01f;
}

void MojSoliderPaint::enterChangeAppearWait()
{
    mCollisionBody.mIsEnabled = true;
    mTimer = 0;
}

void MojSoliderPaint::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

MojSoliderPaint::MojSoliderPaint(ActorParam* param)
    : Actor(param)
{
    s32 bbc;
    s32 bb8;
    AnimRequest animRequest;
    Animator* p2;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mShape = NULL;
    mAnimator = NULL;
    mLastFrame = 0;
    mModelScale = 1.0f;
    mTimer = 0;
    mModel = createModel(1, 0, 0, true, 0, 0);
    p2 = new Animator(1, sEmptyString, 1);
    mAnimator = p2;
    (p2)->loadResource(0, sMojSoliderPaintMaterialAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackNum = 1;
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    mAnimator->mTracks->mSpeed = 0.0f;
    mLastFrame = toInt(mAnimator->mTracks->mEndFrame);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojSoliderPaint::enterAppear, &MojSoliderPaint::executeAppear, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &MojSoliderPaint::enterDisappear, &MojSoliderPaint::executeDisappear, NULL);
    mStateMachine.registerState(cState_ChangeAppear, "cState_ChangeAppear", &MojSoliderPaint::enterChangeAppear, &MojSoliderPaint::executeChangeAppear, NULL);
    mStateMachine.registerState(cState_ChangeAppearWait, "cState_ChangeAppearWait", &MojSoliderPaint::enterChangeAppearWait, &MojSoliderPaint::executeChangeAppearWait, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &MojSoliderPaint::enterErase, &MojSoliderPaint::executeErase, NULL);
    mStateMachine.change(cState_Appear);
    bbc = 8;
    CollisionShape* collisionShape = createCollisionShape(&bbc);
    CollisionShapeOrientedBox* collisionShapeOrientedBox = sead::DynamicCast<CollisionShapeOrientedBox>(collisionShape);
    mShape = collisionShapeOrientedBox;
    collisionShapeOrientedBox->mAttribute = 0x224;
    updateShape();
    mCollisionBody.mShape = mShape;
    bb8 = mId;
    mCollisionBody.setOwner(&bb8);
    mCollisionBody.mRoom = (u16)mRoom;
    mCollisionBody.mIsEnabled = true;
    sCollisionMgr->addBody(&mCollisionBody, 0);
    s32 args = param->mArgs[0];
    s32 lastFrame = mLastFrame;
    if (args < 0) {
        args = 0;
    } else if (lastFrame < args) {
        args = lastFrame;
    }
    AnimTrack* tracks = mAnimator->mTracks;
    f32 x33 = (f32)args;
    if (tracks->mFrame != x33) {
        tracks->mFrame = x33;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 0.0f;
    if (mFlagNums[1] != 0) {
        mStateMachine.change(cState_Disappear);
        mModelScale = 0.01f;
    }
    updateModel();
    if (param->mFlagNums[0] != 0 && isFlagOn(0)) mIsDead = true;
    if (mFlagNums[1] != 0) mFlags |= 2;
}

MojSoliderPaint::~MojSoliderPaint()
{

}
