#include "Actor/Object/ObjIceFloating.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Math/FloatFunctions.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_006A1834[];
extern s32 data_006A183C;
extern s32 data_006A1840;
extern u8 data_006A1844[];

void ObjIceFloating::updateModel()
{
    f32 radius;
    if (mIsDead) return;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][3] = mPosition.x;
    model->mMatrix.m[1][3] = mPosition.y;
    model->mMatrix.m[2][3] = mPosition.z;
    f32 rate = mFramesLeft / (f32)mShrinkFrames;
    if (rate >= 1.0f) {
        radius = mRadius;
    } else {
        radius = 0.0f;
        if (!(rate <= radius)) {
            f32 scaleRate = powf(rate, 0.7f);
            radius = mRadius * scaleRate;
        }
    }
    ActorModel* model2 = mModel;
    f32 scale = radius / mRadius;
    model2->mFlags |= 0x40000000;
    model2->mScale.x = scale;
    model2->mScale.y = scale;
    model2->mScale.z = scale;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

void ObjIceFloating::onTouch(s32* actorId, bool isTouching)
{
    if (!mIsDead) {
        Actor* actor = sActorMgr->mTable.findById(*actorId);
        if (actor) {
            s32 actorId2 = actor->getActorId();
            if (actorId2 == cActorId_PlayerObject && !sPlayerMgr->isSwimming_00556AC4()) {
                ((EventPlayerHost&)*this).playBreak();
                mIsDead = true;
            }
        }
    }
}

void ObjIceFloating::calc()
{
    updateModel();
    f32 radius = 0.0f;
    f32 framesLeft = mFramesLeft;
    f32 meltSpeed = mIsMelting ? 10.0f : 1.0f;
    mFramesLeft = framesLeft - meltSpeed;
    if (framesLeft - meltSpeed <= radius) {
        mFramesLeft = radius;
        if (mHasBody) {
            sCollisionMgr->removeBody(mBody);
            mHasBody = false;
        }
        mIsDead = true;
    }
    f32 rate = mFramesLeft / (f32)mShrinkFrames;
    if (rate >= 1.0f) {
        radius = mRadius;
    } else if (!(rate <= radius)) {
        f32 scaleRate = powf(rate, 0.7f);
        radius = mRadius * scaleRate;
    }
    field<f32>(mShape, 0x58) = radius;
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
    if (mHasBody) mBody->update();
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1100, NULL, NULL);
    if (mIsBodyRemoved) {
        sCollisionMgr->removeBody(mBody);
        mHasBody = false;
        mIsBodyRemoved = false;
    }
}

bool ObjIceFloating::onHit(ContactInfo* contact)
{
    if (!mIsMelting && sActorMgr->mTable.findById(contact->mOtherId)) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr && otherAttr->mElement == 1) {
            mIsMelting = true;
            if (mHasBody) mIsBodyRemoved = true;
        }
    }
    return false;
}

ObjIceFloating::ObjIceFloating(ActorParam* param)
    : Actor(param)
{
    AnimRequest request;
    s32 id;
    f32 x;
    mIsMelting = false;
    mFramesLeft = 0.0f;
    mBody = new CollisionBody();
    mShape = createShape(0);
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A1844);
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_006A1834);
    mTouchDelegate.mOwner = this;
    mIsLv2 = param->mFloatArg != 0.0f ? 1 : 0;
    mShrinkFrames = 0xB4;
    mFramesLeft = 240.0f;
    s32 startRadius = bits(param->mScale.x);
    mRadius = flt(startRadius);
    field<s32>(mShape, 0x58) = startRadius;
    mShape->mAttribute = 0x124;
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
    mModel = createModel(0, 0, 0, true, 0, 0);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource_00169688(0, "Float", mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    AnimTrack* track = mAnimator->mTracks;
    if (track->mFrame != 0.0f) {
        track->mFrame = 0.0f;
        track->mIsFrameSet = true;
    }
    mHasBody = true;
    mIsBodyRemoved = false;
    mBody->mShape = mShape;
    mBody->update();
    id = mId;
    mBody->setOwner(&id);
    mBody->mRoom = (u16)mRoom;
    mBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;
    sCollisionMgr->addBody(mBody, 0);
    s32 v19 = data_006A183C;
    s32 v20 = data_006A1840;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v19;
    mHitDelegate.mFunction[1] = v20;
    updateModel();
}

ObjIceFloating::~ObjIceFloating()
{
    if (mHasBody) {
        sCollisionMgr->removeBody(mBody);
        mHasBody = false;
    }
}
