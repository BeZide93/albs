#include "Actor/Object/MojSwitchSunlight.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069DA78[];

bool MojSwitchSunlight::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (!otherAttr || mRecoilTimer > 0 || otherAttr->mHitKind != cHitKind_Sword) return false;
    sPlayerMgr->startSwordRecoil(&mPosition, false, 0.2f);
    mRecoilTimer = 0x1E;
    return true;
}

void MojSwitchSunlight::enterWait()
{

}

void MojSwitchSunlight::executeSwitchOn()
{
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Shine);
        playSE(sead::SafeString("SE_SwitchSunlight_SHINE"), NULL);
    }
}

void MojSwitchSunlight::enterShine()
{

}

void MojSwitchSunlight::enterSwitchOn()
{

}

void MojSwitchSunlight::calc()
{
    s32 recoilTimer = mRecoilTimer - 1;
    if (recoilTimer < 0) recoilTimer = 0;
    mRecoilTimer = recoilTimer;
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x200, NULL, NULL);
    mStateMachine.execute();
    mModel->updateMatrix();
}

void MojSwitchSunlight::executeWait()
{
    if (isFlagOn(0)) mStateMachine.change(cState_SwitchOn);
}

MojSwitchSunlight::MojSwitchSunlight(ActorParam* param)
    : Actor(param)
{
    AnimRequest request;
    s32 ownerId;
    f32 x;
    f32 y;
    f32 z;
    mModel = NULL;
    mAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mCollisionBody = new CollisionBody();
    mShape = createShape(0);
    mRecoilTimer = 0;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069DA78);
    mHitDelegate.mOwner = this;
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    actorModel->mMatrix.m[0][3] = mPosition.x;
    actorModel->mMatrix.m[1][3] = mPosition.y;
    actorModel->mMatrix.m[2][3] = mPosition.z;
    mAnimator = createAnimator(1, true);
    mAnimator->loadResource(0, "SwitchSunlight", mProfile->mModelResources[0]);
    mAnimator->bind(0, mModel);
    mAnimator->createBuffers(-1, -1, NULL);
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
    mAnimator->play(&request);
    f32 x29 = mPosition.x;
    y = mPosition.y;
    z = mPosition.z;
    f32 shapeY = getShapeHalfSize(0, 1) + y;
    CollisionShape* shape = mShape;
    shape->mPosition.x = x29;
    shape->mPosition.y = shapeY;
    shape->mPosition.z = z;
    mShape->mAttribute = 0xA4;
    mShape->update();
    mCollisionBody->mShape = mShape;
    mCollisionBody->update();
    ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->mRoom = (u16)param->mRoom;
    sCollisionMgr->addStaticBody(mCollisionBody, 2);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojSwitchSunlight::enterWait, &MojSwitchSunlight::executeWait, NULL);
    mStateMachine.registerState(cState_SwitchOn, "cState_SwitchOn", &MojSwitchSunlight::enterSwitchOn, &MojSwitchSunlight::executeSwitchOn, NULL);
    mStateMachine.registerState(cState_Shine, "cState_Shine", &MojSwitchSunlight::enterShine, &MojSwitchSunlight::executeShine, NULL);
    if (isFlagOn(0) || (u16)param->mArgs[0] == 1) {
        AnimTrack* tracks = mAnimator->mTracks;
        f32 endFrame = tracks->mEndFrame;
        if (tracks->mFrame != endFrame) {
            tracks->mFrame = endFrame;
            tracks->mIsFrameSet = true;
        }
        mAnimator->apply(mModel, 0);
        mStateMachine.change(cState_Shine);
    } else {
        mStateMachine.change(cState_Wait);
    }
    mModel->updateMatrix();
}

MojSwitchSunlight::~MojSwitchSunlight()
{

}
