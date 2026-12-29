#include "Actor/Object/ObjOmugaiShell.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_006A2400[];
extern s32 data_006A2408;
extern s32 data_006A240C;

void ObjOmugaiShell::updateTransform()
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
    mShadow->setPosition(&mShadowPosition);
}

void ObjOmugaiShell::postCalc(s32 result)
{
    sead::Vector3f correction;
    if (result == 0 && sEventMgr->mCurrent) {
        s32 currentRoom = sMapMgr->getCurrentRoom();
        if (currentRoom == mRoom && (u8)mStateMachine.mState == cState_Wait) {
            mVelocity.y -= 0.0125f;
            mPosition.setAdd(mPosition, mVelocity);
            correction = *&sead::Vector3f::zero;
            if (moveAndCollide(&correction, (sead::Vector3f*)&sead::Vector3f::zero, 0xDDF, 0.1f) != 0) {
                mPosition.setAdd(mPosition, correction);
                mVelocity.y = 0.0f;
                if (isInWater()) {
                    mFlags |= 2;
                    mStateMachine.change(cState_Water);
                }
            }
            updateTransform();
        }
        if (sEventMgr->mCurrent && (u8)mStateMachine.mState == cState_Binding) {
            mAnimator->update();
            mAnimator->apply(mModel, 0);
            mModel->updateMatrix();
        }
    }
    if ((u16)mArgs[0] == 1 && !mIsOwnerDead && !sActorMgr->mTable.findById(mParentId)) {
        if ((u8)mStateMachine.mState != cState_Lifted) {
            mIsDead = true;
        } else {
            mIsOwnerDead = true;
        }
    }
    CarryObject::postCalc(result);
}

void ObjOmugaiShell::executeBinding()
{

}

void ObjOmugaiShell::enterBinding()
{
    f32 x;
    AnimRequest request(0, 0, false);
    mAnimator->play(&request);
    removeInteractCollider();
    mShadow->setVisible(false);
    mModel->mTiltBackRate = 0.0f;
    mScale.z = 0.95f;
    mScale.y = 0.95f;
    mScale.x = 0.95f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale = mScale;
}

bool ObjOmugaiShell::onMoveContact(ContactInfo* contact)
{
    mHitNormal.setAdd(mHitNormal, contact->mNormal);
    return onContact(contact);
}

void ObjOmugaiShell::calc()
{
    if (mIsGone) {
        mIsDead = true;
        return;
    }
    mStateMachine.execute();
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

bool ObjOmugaiShell::onThrow(s32 throwerId, sead::Vector3f* velocity)
{
    bool isThrown = CarryObject::onThrow(throwerId, velocity);
    if (isThrown) {
        mStateMachine.change(cState_Thrown);
        mFlags &= ~2;
        isThrown = true;
    }
    return isThrown;
}

bool ObjOmugaiShell::hasLanded()
{
    s8 state = mStateMachine.mState;
    return state == 5 || state == 6 ? 1 : 0;
}

bool ObjOmugaiShell::onAttackContact(ContactInfo* contact)
{
    s32 isFirstHit;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_EnemyOmugai) {
            if (!mHasHitOmugai) {
                isFirstHit = 1;
                mHasHitOmugai = isFirstHit;
            } else {
                isFirstHit = 0;
            }
            return isFirstHit;
        }
    }
    return true;
}

bool ObjOmugaiShell::onLift(s32 carrierId)
{
    bool isLifted;
    s8 state = mStateMachine.mState;
    if (state != 5 && state != 2 && state != 3) {
        isLifted = false;
    } else {
        isLifted = CarryObject::onLift(carrierId);
        if (isLifted) {
            mStateMachine.change(cState_Lifted);
            isLifted = true;
        }
    }
    return isLifted;
}

void ObjOmugaiShell::executeWait()
{

}

ObjOmugaiShell::ObjOmugaiShell(ActorParam* param)
    : CarryObject(param, false)
{
    s32 id;
    f32 x;
    s32 i = 0;
    mStateMachine.mOwner = (ObjOmugaiShell*)i;
    mStateMachine.mEnter = (StateMachine<ObjOmugaiShell>::Enter*)i;
    mStateMachine.mExecute = (StateMachine<ObjOmugaiShell>::Execute*)i;
    mStateMachine.mExit = (StateMachine<ObjOmugaiShell>::Exit*)i;
    mShadow = createShadow(0);
    mAnimator = (Animator*)i;
    mShape = (CollisionShape*)i;
    copy<2>((void*)mMoveDelegate.mFunction, (void*)data_006A2400);
    mMoveDelegate.mOwner = this;
    s32 v2 = data_006A240C;
    mAttackDelegate.mFunction[0] = data_006A2408;
    mAttackDelegate.mFunction[1] = v2;
    mAttackDelegate.mOwner = this;
    mScale = param->mScale;
    mHitNormal = *&sead::Vector3f::zero;
    mFallMotion.mVelocity = &mVelocity;
    mFallMotion.mActor = this;
    mFallMotion.mScale = &mScale;
    mFallMotion.mFramesLeft = i;
    mFallMotion.mHasSound = true;
    mFallMotion.mHasFallSound = i;
    mFallMotion.mIsLarge = i;
    mFallMotion.mPlaysValley = true;
    mIsGone = i;
    mHasCheckedValley = i;
    mIsOwnerDead = i;
    mHasLanded = i;
    mHasHitOmugai = i;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    ActorModel* actorModel = createModel(1, 0, 0, true, i, 1);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeMatrixY(&actorModel->mMatrix, mAngle, &mPosition);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale = mScale;
    mAnimator = createAnimator(4, true);
    ModelResource* modelResource = mProfile->mModelResources[0];
    do {
        mAnimator->loadResource_00169688(i, sObjOmugaiShellAnimNames[i], modelResource);
        i++;
    } while (i < 4);
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    mModel->updateMatrix();
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x90000;
    createInteractShape(0);
    mShape = mInteractShape;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_Binding, "cState_Binding", &ObjOmugaiShell::enterBinding, &ObjOmugaiShell::executeBinding, NULL);
    mStateMachine.registerState(cState_FallSt, "cState_FallSt", &ObjOmugaiShell::enterFallSt, &ObjOmugaiShell::executeFallSt, NULL);
    mStateMachine.registerState(cState_FallMd, "cState_FallMd", &ObjOmugaiShell::enterFallMd, &ObjOmugaiShell::executeFallMd, NULL);
    mStateMachine.registerState(cState_FallEd, "cState_FallEd", &ObjOmugaiShell::enterFallEd, &ObjOmugaiShell::executeFallEd, NULL);
    mStateMachine.registerState(cState_Purple, "cState_Purple", &ObjOmugaiShell::enterPurple, &ObjOmugaiShell::executePurple, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjOmugaiShell::enterWait, &ObjOmugaiShell::executeWait, &ObjOmugaiShell::exitWait);
    mStateMachine.registerState(cState_Lifted, "cState_Lifted", &ObjOmugaiShell::enterLifted, &ObjOmugaiShell::executeLifted, NULL);
    mStateMachine.registerState(cState_Thrown, "cState_Thrown", &ObjOmugaiShell::enterThrown, &ObjOmugaiShell::executeThrown, &ObjOmugaiShell::exitThrown);
    mStateMachine.registerState(cState_Valley, "cState_Valley", &ObjOmugaiShell::enterValley, &ObjOmugaiShell::executeValley, NULL);
    mStateMachine.registerState(cState_Water, "cState_Water", &ObjOmugaiShell::enterWater, &ObjOmugaiShell::executeWater, NULL);
    if ((u16)param->mArgs[1] == 0) {
        mStateMachine.change(cState_Binding);
    } else {
        mStateMachine.change(cState_Wait);
        AnimRequest request2(3, 0, false);
        mAnimator->play(&request2);
        mShadow->setVisible(true);
        mModel->mTiltBackRate = 1.0f;
        mScale.z = 0.9f;
        mScale.y = 0.9f;
        mScale.x = 0.9f;
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x40000000;
        model3->mScale = mScale;
        mAnimator->update();
        mAnimator->apply(mModel, 0);
        mModel->updateMatrix();
    }
    id = mId;
    initCollider(&mCollider, mShape, mHitAttr, &id, mRoom, (ContactDelegate*)&mAttackDelegate, 0xFFFF);
    mCollider.mIsEnabled = false;
    unk3CC = 1;
}

ObjOmugaiShell::~ObjOmugaiShell()
{

}

f32 ObjOmugaiShell::getCarrySpeedRate()
{
    return 0.5f;
}
