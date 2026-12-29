#include "Actor/Object/MojCurtain.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_0069CD5C;
extern s32 data_0069CD60;
extern u8 data_0069CD6C[];

void MojCurtain::executeAppear()
{
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1200, NULL, NULL);
}

void MojCurtain::executeBurning()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    mStateMachine.change(cState_Erase);
}

void MojCurtain::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
}

void MojCurtain::updateModel()
{
    sead::Vector3f shapePosition;
    sead::Matrix33f rotation;
    f32 x;
    Animator* materialAnimator = mMaterialAnimator;
    if (materialAnimator) {
        materialAnimator->update();
        mMaterialAnimator->apply(mModel, 0);
    }
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mStartAngleX, mAngle, &mPosition);
    mModel->mAlpha = mAlpha;
    mModel->updateMatrix();
    shapePosition.x = 0.0f;
    shapePosition.y = 0.0f;
    shapePosition.z = -0.5f;
    makeRotationXY(&rotation, mStartAngleX, mAngle);
    transformVector(&shapePosition, &rotation, &shapePosition);
    shapePosition.setAdd(shapePosition, mPosition);
    CollisionShape* hitShape = mHitShape;
    hitShape->mPosition = shapePosition;
    mHitShape->update();
    CollisionShape* bodyShape = mBodyShape;
    bodyShape->mPosition = shapePosition;
    mBodyShape->update();
}

void MojCurtain::enterErase()
{
    mCollisionBody.mIsEnabled = false;
    if (mFlagNums[0] != 0) setFlag(0, true);
    if (mFlagNums[1] != 0) setFlag(1, true);
    mFlags |= 2;
}

void MojCurtain::executeCutCurtain()
{
    FadeStepper* fade = mFade;
    mAlpha = fade->mValue;
    if ((s32)mStateMachine.mTimer >= 0x2D) fade->mValue = stepEaseOut(&fade->mProgress, fade->mStart, fade->mEnd, fade->mStep);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Erase);
    }
}

void MojCurtain::enterAppear()
{

}

void MojCurtain::enterBurning()
{
    playSE(sead::SafeString("SE_Curtain_BURN"), NULL);
    AnimRequest request(1, 1, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
    AnimRequest request2(0, 1, false);
    mMaterialAnimator->play(&request2);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
}

void MojCurtain::enterCutCurtain()
{
    AnimRequest request(2, 1, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
    AnimRequest request2(1, 1, false);
    mMaterialAnimator->play(&request2);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    playSE(sead::SafeString("SE_Curtain_CUT"), NULL);
    FadeStepper* fade = mFade;
    f32 fadeFrames = mAnimator->mTracks->mEndFrame - 45.0f;
    fade->mStart = 1.0f;
    fade->mEnd = 0.0f;
    fade->mStep = 1.0f / fadeFrames;
    fade->mValue = 1.0f;
    fade->mProgress = 0.0f;
}

bool MojCurtain::onHit(ContactInfo* contact)
{
    s32 state;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Sword) {
            if (1 == (s32)((u32)contact->mOtherUserData >> 0x1C)) return false;
            state = 2;
        } else {
            if (hitKind >= cHitKind_Sword) {
                if (hitKind != cHitKind_Lantern && hitKind != cHitKind_Bomb) return false;
            } else if (hitKind != cHitKind_Fire && hitKind != cHitKind_Rod) {
                return false;
            }
            state = 3;
        }
        mStateMachine.change(state);
    }
    return false;
}

MojCurtain::MojCurtain(ActorParam* param)
    : Actor(param)
{
    s32 b34;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mHitShape = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069CD6C);
    mAlpha = 1.0f;
    mFade = NULL;
    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(3, sEmptyString, 1);
    for (s32 i = 0; i < 3; i++) {
        mAnimator->loadResource_00169688(i, sMojCurtainAnimNames[i], mProfile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest animRequest(0, 0xA, false);
    mAnimator->play(&animRequest);
    mAnimator->mTracks->mSpeed = 1.0f;
    mMaterialAnimator = new Animator(2, sEmptyString, 1);
    for (s32 j = 0; j < 2; j++) {
        mMaterialAnimator->loadResource(j, sMojCurtainMaterialAnimNames[j], mProfile->mModelResources[0]);
    }
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    AnimRequest animRequest2(0, 0xA, false);
    mMaterialAnimator->play(&animRequest2);
    mMaterialAnimator->mTracks->mSpeed = 0.0f;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojCurtain::enterAppear, &MojCurtain::executeAppear, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &MojCurtain::enterErase, &MojCurtain::executeErase, NULL);
    mStateMachine.registerState(cState_CutCurtain, "cState_CutCurtain", &MojCurtain::enterCutCurtain, &MojCurtain::executeCutCurtain, NULL);
    mStateMachine.registerState(cState_Burning, "cState_Burning", &MojCurtain::enterBurning, &MojCurtain::executeBurning, NULL);
    mStateMachine.change(cState_Appear);
    CollisionShape* collisionShape = createShape(0);
    CollisionShapeOrientedBox* collisionShapeOrientedBox = sead::DynamicCast<CollisionShapeOrientedBox>(collisionShape);
    mHitShape = collisionShapeOrientedBox;
    collisionShapeOrientedBox->mAttribute = 0x240;
    CollisionShape* hitShape = mHitShape;
    hitShape->mFlags |= 4;
    CollisionShape* hitShape2 = mHitShape;
    hitShape2->mPosition = mPosition;
    mHitShape->update();
    s32 v21 = data_0069CD5C;
    s32 v22 = data_0069CD60;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v21;
    mHitDelegate.mFunction[1] = v22;
    CollisionShape* collisionShape2 = createShape(1);
    CollisionShape* collisionShape3 = sead::IsDerivedFrom<CollisionShapeOrientedBox>(collisionShape2) ? collisionShape2 : NULL;
    mBodyShape = collisionShape3;
    collisionShape3->mPosition = mPosition;
    mBodyShape->mAttribute = 0x64;
    mBodyShape->update();
    mCollisionBody.mShape = mBodyShape;
    b34 = mId;
    mCollisionBody.setOwner(&b34);
    mCollisionBody.mRoom = (u16)mRoom;
    sCollisionMgr->addBody(&mCollisionBody, 0);
    updateModel();
    void* p3 = operator new(0x1C);
    if (p3) {
        field<f32>(p3, 0x8) = 0.033333335f;
        field<f32>(p3, 0x0) = 1.0f;
        field<f32>(p3, 0x4) = 0.0f;
        field<f32>(p3, 0xC) = 0.0f;
        field<f32>(p3, 0x10) = 1.0f;
        field<s32>(p3, 0x14) = 0;
        field<s32>(p3, 0x18) = 0;
    }
    mFade = (FadeStepper*)p3;
    if (mFlagNums[0] != 0 && isFlagOn(0)) mIsDead = true;
}

MojCurtain::~MojCurtain()
{

}
