#include "Actor/Object/MojPillarUp.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassPillarUp.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojPillarUp::executeReady()
{
    if (sEventMgr->mCurrent) return;
    mStateMachine.change(cState_Up);
}

void MojPillarUp::enterUp()
{
    AnimRequest request;
    sead::Vector3f offset;
    sead::Vector3f shapePosition;
    f32 x;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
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
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    sCollisionMgr->addBody(mBody, 2);
    CollisionShape* shape = mShape;
    if (shape) {
        f32 x13 = field<f32>(shape, 0x5C);
        offset.x = 0.0f;
        offset.y = x13 * -0.5f;
        offset.z = 0.0f;
        CollisionShape* shape2 = mShape;
        shapePosition.setAdd(mPosition, offset);
        shape2->mPosition = shapePosition;
        mShape->update();
    }
    s32 actorId = getActorId();
    if (actorId != cActorId_MojPillarUpL) {
        playSE(sead::SafeString("SE_PillarUp_UP"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_PillarUp_UP_L"), NULL);
}

void MojPillarUp::enterDown()
{
    AnimRequest request;
    sead::Vector3f vector;
    sead::Vector3f shapePosition;
    f32 x;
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
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    CollisionShape* shape = mShape;
    if (shape) {
        f32 x13 = field<f32>(shape, 0x5C);
        vector.x = 0.0f;
        vector.y = x13 * -0.5f;
        vector.z = 0.0f;
        CollisionShape* shape2 = mShape;
        shapePosition.setAdd(mPosition, vector);
        shape2->mPosition = shapePosition;
        mShape->update();
    }
    field<u16>(&vector, 0x0) = 4;
    mShape->mAttribute = 4;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojPillarUpL) {
        playSE(sead::SafeString("SE_PillarUp_DOWN"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_PillarUp_DOWN_L"), NULL);
}

void MojPillarUp::enterWait()
{
    mShape->mAttribute = 3;
}

void MojPillarUp::enterErase()
{
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if (actor) {
        MassPillarUp* massPillarUp = sead::DynamicCast<MassPillarUp>(actor);
        if (massPillarUp) {
            s32 index = mArgs[0];
            s32 pillarNum = massPillarUp->mUnits.mSize;
            if ((u32)pillarNum < (u32)index) index = pillarNum;
            massPillarUp->mUnits.mBuffer[index].mIsUp = false;
        }
    }
    mIsDead = true;
}

void MojPillarUp::enterReady()
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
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
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

void MojPillarUp::executeUp()
{
    sead::Vector3f offset;
    sead::Vector3f shapePosition;
    f32 x;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    CollisionShape* shape = mShape;
    if (shape) {
        f32 x13 = field<f32>(shape, 0x5C);
        offset.x = 0.0f;
        offset.y = x13 * -0.5f;
        offset.z = 0.0f;
        CollisionShape* shape2 = mShape;
        shapePosition.setAdd(mPosition, offset);
        shape2->mPosition = shapePosition;
        mShape->update();
    }
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Wait);
    }
}

void MojPillarUp::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void MojPillarUp::executeDown()
{
    sead::Vector3f offset;
    sead::Vector3f shapePosition;
    f32 x;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    CollisionShape* shape = mShape;
    if (shape) {
        f32 x13 = field<f32>(shape, 0x5C);
        offset.x = 0.0f;
        offset.y = x13 * -0.5f;
        offset.z = 0.0f;
        CollisionShape* shape2 = mShape;
        shapePosition.setAdd(mPosition, offset);
        shape2->mPosition = shapePosition;
        mShape->update();
    }
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Erase);
    }
}

void MojPillarUp::executeWait()
{
    if (mFlagNums[0] == 0 || !isFlagOn(0)) {
        s32 actorId = getActorId();
        if (actorId != cActorId_MojPillarUpL) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 diffX = mPosition.x - playerPosition->x;
            f32 diffZ = mPosition.z - playerPosition->z;
            if (__builtin_sqrtf(diffX * diffX + diffZ * diffZ) < 4.0f) return;
        } else {
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 diffX2 = mPosition.x - playerPosition2->x;
            f32 diffZ2 = mPosition.z - playerPosition2->z;
            if (__builtin_sqrtf(diffX2 * diffX2 + diffZ2 * diffZ2) < 4.5f) return;
        }
    }
    mStateMachine.change(cState_Down);
}

MojPillarUp::MojPillarUp(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f vector;
    s32 b50[1];
    s32 ownId;
    sead::Vector3f shapePosition;
    f32 x;
    mStateMachine.mOwner = NULL;
    field<s32>(b50, 0x0) = 1;
    mModel = createModel(0, 0, 0, field<s32>(b50, 0x0), 0, 0);
    mAnimator = NULL;
    mBody = new CollisionBody();
    mShape = createShape(0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mAnimator = new Animator(2, sEmptyString, 1);
    for (s32 anim = 0; anim < 2; anim++) {
        mAnimator->loadResource_00169688(anim, sMojPillarUpAnimNames[anim], mProfile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    ActorModel* model2 = mModel;
    model2->setPriority(0x24);
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    model3->mScale = param->mScale;
    if (mBody) {
        CollisionShape* shape = mShape;
        field<u16>(b50, 0x0) = 4;
        shape->mAttribute = 4;
        CollisionShape* shape2 = mShape;
        shape2->mFlags |= 2;
        CollisionShape* shape3 = mShape;
        if (shape3) {
            f32 offsetY = field<f32>(shape3, 0x5C) * -0.5f;
            vector.x = 0.0f;
            vector.y = offsetY;
            vector.z = 0.0f;
            CollisionShape* shape4 = mShape;
            shapePosition.setAdd(mPosition, vector);
            shape4->mPosition = shapePosition;
            mShape->update();
        }
        mBody->mShape = mShape;
        mBody->mRoom = (u16)mRoom;
        ownId = mId;
        mBody->setOwner(&ownId);
    }
    mFlags |= 2;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Ready, "cState_Ready", &MojPillarUp::enterReady, &MojPillarUp::executeReady, NULL);
    mStateMachine.registerState(cState_Up, "cState_Up", &MojPillarUp::enterUp, &MojPillarUp::executeUp, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojPillarUp::enterWait, &MojPillarUp::executeWait, NULL);
    mStateMachine.registerState(cState_Down, "cState_Down", &MojPillarUp::enterDown, &MojPillarUp::executeDown, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &MojPillarUp::enterErase, &MojPillarUp::executeErase, NULL);
    mStateMachine.change(cState_Ready);
}

MojPillarUp::~MojPillarUp()
{

}
