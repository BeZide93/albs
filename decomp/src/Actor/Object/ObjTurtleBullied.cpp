#include "Actor/Object/ObjTurtleBullied.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcTurtleMother.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjTurtleBullied_40C.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Event/MessageEvent.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_006A2DE0;
extern s32 data_006A2DE4;
extern u8 data_006A2DE8[];
extern s32 data_006A2E88;
extern s32 data_006A2E8C;
extern u8 data_006A2E98[];

void ObjTurtleBullied::postCalc(s32 result)
{
    Actor::postCalc(result);
    if (result != 0 || (u8)mStateMachine.mState != cState_ParentChase) return;
    executeParentChase();
}

void ObjTurtleBullied::onFlowStart()
{
    mMessageEvent.mFlowPlayer.startCamera(&mLakePosition, 0, &mMessageEvent.mFlowPlayer.mCameraRequest);
}

void ObjTurtleBullied::enterWait()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void ObjTurtleBullied::executeEventWait()
{

}

void ObjTurtleBullied::executeFallWater()
{
    if ((s32)mStateMachine.mTimer > 0x14) {
        mIsFlowEventDone = true;
    } else {
        f32 modelScale = mModelScale;
        mModelScale = modelScale + (0.8f - modelScale) * 0.1f;
        mPosition.y -= 0.2f;
    }
}

void ObjTurtleBullied::executeGoUpWater()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        AnimRequest request(5, 6, false);
        mAnimator->play(&request);
        mIsFlowEventDone = true;
    }
}

void ObjTurtleBullied::enterErase()
{
    mIsDead = true;
}

void ObjTurtleBullied::executeStartEvent()
{

}

void ObjTurtleBullied::updateModel()
{
    if (!mModel) return;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = x;
    model2->mMatrix.m[1][3] = y;
    model2->mMatrix.m[2][3] = z;
    ActorModel* model3 = mModel;
    f32 modelScale = mModelScale;
    u32 flags = model3->mFlags;
    model3->mScale.x = modelScale;
    model3->mFlags = flags | 0x40000000;
    model3->mScale.y = modelScale;
    model3->mScale.z = modelScale;
    mModel->updateMatrix();
}

void ObjTurtleBullied::executeGoDownWater()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        u16 flagNums = mFlagNums[0];
        mIsFlowEventDone = true;
        if (flagNums != 0) setFlag(0, true);
    }
}

void ObjTurtleBullied::executeParentChase()
{
    if ((s32)mStateMachine.mTimer == 1) mModelScale = 1.0f;
    if (!mMother) {
        if (findTurtleMother(&mMother)) {
            NpcTurtleMother* mother = mMother;
            if (mother) mother->getChildPosition(&mRidePosition, &mRideAngle, 0);
            mAngle = mRideAngle;
            mPosition = mRidePosition;
        }
        if (!mMother) return;
    }
    s32 anim = mAnimator->mTracks->mAnim;
    if (mMother->mIsDocking != 1) {
        if (anim != 1) {
            AnimRequest waitRequest(1, 0xA, false);
            mAnimator->play(&waitRequest);
        }
    } else if (anim != 3) {
        AnimRequest rideRequest(3, 0xA, false);
        mAnimator->play(&rideRequest);
    }
    NpcTurtleMother* mother2 = mMother;
    if (mother2->mIsDocking == 1) mBody.mIsEnabled = false;
    if (mother2) mother2->getChildPosition(&mRidePosition, &mRideAngle, 0);
    mAngle = mRideAngle;
    mPosition = mRidePosition;
}

void ObjTurtleBullied::onEventCalc(Event* event)
{
    s32 isRequested;
    if ((u8)mStateMachine.mState == cState_StartEvent) {
        if (!mIsMessageRequested && mMessageEvent.MessageEvent::requestFlow("FieldDark_35_SmallKameA", false)) {
            isRequested = 1;
        } else {
            isRequested = 0;
        }
        if (isRequested != 0) mIsMessageRequested = true;
    }
}

void ObjTurtleBullied::calc()
{
    if (mFlagNums[1] != 0 && isFlagOn(1) && (u8)mStateMachine.mState == cState_Wait) mStateMachine.change(cState_StartEvent);
    mStateMachine.execute();
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    updateModel();
    mShape->mPosition = mPosition;
    mShape->update();
}

void ObjTurtleBullied::executeWait()
{

}

ObjTurtleBullied::ObjTurtleBullied(ActorParam* param)
    : Actor(param), mMessageEvent("\203\126\203\130\203\145\203\200\203\201\203\142\203\132\201\133\203\127\203\103\203\170\203\223\203\147" /* システムメッセージイベント */, 0, 0, true)
{
    s32 ba8;
    s32 v2 = data_006A2DE0;
    s32 v = data_006A2DE4;
    s32 i = 0;
    mListenerDelegate.mListener = &((ObjTurtleBullied_40C&)*this);
    mListenerDelegate.mFunction[0] = v2;
    mListenerDelegate.mFunction[1] = v;
    mStateMachine.mOwner = (ObjTurtleBullied*)i;
    mStateMachine.mEnter = (StateMachine<ObjTurtleBullied>::Enter*)i;
    mStateMachine.mExecute = (StateMachine<ObjTurtleBullied>::Execute*)i;
    mStateMachine.mExit = (StateMachine<ObjTurtleBullied>::Exit*)i;
    mAnimator = (Animator*)i;
    unk448.mDuration = 0xFFFF;
    unk448.mRate = 0.000015259022f;
    unk448.mTime = 0;
    mModel = (ActorModel*)i;
    mLakePosition = *&sead::Vector3f::zero;
    mMother = (NpcTurtleMother*)i;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mRidePosition.z = sead::Vector3f::zero.z;
    mRidePosition.x = x;
    mRidePosition.y = y;
    mRideAngle = i;
    mModelScale = 1.0f;
    mShape = (CollisionShape*)i;
    mIsFlowEventDone = i;
    mFlowDelegate.mOwner = (ObjTurtleBullied*)i;
    copy<2>((void*)mFlowDelegate.mFunction, (void*)data_006A2E98);
    copy<2>((void*)mStartDelegate.mFunction, (void*)data_006A2DE8);
    mStartDelegate.mOwner = this;
    mIsMessageRequested = i;
    mModel = createModel(0, 0, 0, true, i, i);
    mAnimator = createAnimator(7, true);
    do {
        mAnimator->loadResource_00169688(i, sObjTurtleBulliedAnimNames[i], mProfile->mModelResources[0]);
        mAnimator->bind(i, mModel);
        i++;
    } while (i < 7);
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->update();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjTurtleBullied::enterWait, &ObjTurtleBullied::executeWait, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjTurtleBullied::enterErase, &ObjTurtleBullied::executeErase, NULL);
    mStateMachine.registerState(cState_JumpReturnLake, "cState_JumpReturnLake", &ObjTurtleBullied::enterJumpReturnLake, &ObjTurtleBullied::executeJumpReturnLake, NULL);
    mStateMachine.registerState(cState_ParentChase, "cState_ParentChase", &ObjTurtleBullied::enterParentChase, &ObjTurtleBullied::executeParentChase, NULL);
    mStateMachine.registerState(cState_FallWater, "cState_FallWater", &ObjTurtleBullied::enterFallWater, &ObjTurtleBullied::executeFallWater, NULL);
    mStateMachine.registerState(cState_StartEvent, "cState_StartEvent", &ObjTurtleBullied::enterStartEvent, &ObjTurtleBullied::executeStartEvent, NULL);
    mStateMachine.registerState(cState_GoUpWater, "cState_GoUpWater", &ObjTurtleBullied::enterGoUpWater, &ObjTurtleBullied::executeGoUpWater, NULL);
    mStateMachine.registerState(cState_GoDownWater, "cState_GoDownWater", &ObjTurtleBullied::enterGoDownWater, &ObjTurtleBullied::executeGoDownWater, NULL);
    mStateMachine.registerState(cState_EventWait, "cState_EventWait", &ObjTurtleBullied::enterEventWait, &ObjTurtleBullied::executeEventWait, NULL);
    mStateMachine.change(cState_Wait);
    CollisionShape* collisionShape = createShape(0);
    mShape = collisionShape;
    collisionShape->mAttribute = 0xE4;
    mShape->update();
    mBody.mShape = mShape;
    ba8 = mId;
    mBody.setOwner(&ba8);
    mBody.mRoom = (u16)mRoom;
    sCollisionMgr->addBody(&mBody, 0);
    mFlags |= 2;
    if (mFlagNums[0] != 0 && isFlagOn(0)) mStateMachine.change(cState_ParentChase);
    s32 v26 = data_006A2E88;
    s32 v27 = data_006A2E8C;
    mFlowDelegate.mOwner = this;
    mFlowDelegate.mFunction[0] = v26;
    mFlowDelegate.mFunction[1] = v27;
    mMessageEvent.mStartCallback = (EventCallback*)&mStartDelegate;
    mMessageEvent.mFlowPlayer.mEventHandler = &mFlowDelegate;
    if (param->mRails[0] >= 0 && param->mRails[1] >= 0) {
        sead::PtrArrayImpl* ptrArrayImpl = sMapMgr->getRails();
        s32 rails = param->mRails[0];
        void* rail = (u32)ptrArrayImpl->mPtrNum > (u32)rails ? ptrArrayImpl->mPtrs[rails] : NULL;
        s32 point = field<s32>(rail, 0x28);
        s32 pointsEnd = point + (field<s32>(rail, 0x20) << 2);
        while (point != pointsEnd) {
            s32 railPoint = field<s32>(point, 0x0);
            point += 4;
            f32 x42 = field<f32>(railPoint, 0x1C);
            f32 x43 = field<f32>(railPoint, 0x20);
            mLakePosition.x = field<f32>(railPoint, 0x18);
            mLakePosition.y = x42;
            mLakePosition.z = x43;
        }
    }
    registerEventReceiver();
    mViewDistanceSq = -1.0f;
    updateModel();
}

ObjTurtleBullied::~ObjTurtleBullied()
{

}
