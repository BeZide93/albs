#include "Actor/Object/ObjVolcanicBomb.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorStageWork.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyDeadRock.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MojVolcanicRock.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjMeganeLava.hpp"
#include "Actor/Object/ObjVolcanicBomb_40C.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCameraParam.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/HitAttr.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A3058;
extern s32 data_006A305C;
extern u8 data_006A3060[];

// Tells the volcano that one bomb of its group is no longer falling.
void ObjVolcanicBomb::reportLanded()
{
    if (!this) return;
    ActorMgr* sActorMgr2 = sActorMgr;
    s32 meganeLavaId = sActorMgr2->mStageWork->mMeganeLavaId;
    if (meganeLavaId != 0) {
        Actor* actor = sActorMgr2->mTable.findById(meganeLavaId);
        ObjMeganeLava* objMeganeLava = sead::DynamicCast<ObjMeganeLava>(actor);
        if (objMeganeLava) {
            s16 args = mArgs[1];
            if ((u32)args < 16) {
                VolcanicBombGroup* volcanicBombGroup = &objMeganeLava->mGroups[args];
                s32 fallingNum = volcanicBombGroup->mFallingNum;
                if (fallingNum != 0) volcanicBombGroup->mFallingNum = fallingNum - 1;
            }
        }
    }
}

void ObjVolcanicBomb::breakApart()
{
    s32 effect[3];
    playSE(sead::SafeString("SE_VolcanicBomb_BREAK"), NULL);
    ((EventPlayerHost&)*this).playBreak();
    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
    if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Break");
    xlink::EventELink* event = mFallEffect.mEvent;
    if (event && event->mId == mFallEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
    if (!mIsCopy) {
        if (mSpawnsDeadRock) {
            if (getViewDistanceSq(sCameraMgr->mCamera, &mPosition) <= 81.0f) spawnEnemyDeadRock(&mPosition, 1);
            mSpawnsDeadRock = false;
        }
    } else {
        reportLanded();
        if (getViewDistanceSq(sCameraMgr->mCamera, &mPosition) <= 81.0f) spawnBombRupees(&mPosition);
    }
    mStateMachine.change(cState_Delete);
}

bool ObjVolcanicBomb::ignoreContact(ContactInfo* contact)
{
    return false;
}

void ObjVolcanicBomb::calc()
{
    sead::Vector3f modelPosition;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    if (mModel->mIsVisible || (u8)mStateMachine.mState == cState_Delete) {
        f32 y = mPosition.y;
        f32 z = mPosition.z;
        modelPosition.x = mPosition.x;
        modelPosition.y = y;
        s32 sVolcanicBombFallAngle2 = sVolcanicBombFallAngle;
        f32* p = &sSinCosTable[((u32)sVolcanicBombFallAngle2 >> 0x18) * 4];
        modelPosition.z = z - (y - mStartPosition.y) * (*p + p[1] * ((f32)(u32)(sVolcanicBombFallAngle2 & 0xFFFFFF) * 5.9604645e-8f));
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &modelPosition);
        mModel->updateMatrix();
        CollisionShapeSphere* shape = mShape;
        shape->mPosition = mPosition;
        mShape->update();
    }
    if (!mShadow->isVisible()) return;
    mShadow->followActor();
}

void ObjVolcanicBomb::executeFall()
{
    sead::Vector3f modelPosition;
    f32 x;
    f32 y;
    s32 frames = mFrames;
    if (frames != 0) {
        mFrames = frames - 1;
        if (frames != 1) return;
        mShadow->setVisible(true);
        mVelocity.y = -0.5f;
    }
    ActorModel* model = mModel;
    if (!model->mIsVisible && mPosition.y - mStartPosition.y < 20.0f) {
        model->setVisible(true);
        y = mPosition.y;
        f32 z = mPosition.z;
        modelPosition.x = mPosition.x;
        modelPosition.y = y;
        s32 sVolcanicBombFallAngle2 = sVolcanicBombFallAngle;
        f32* p = &sSinCosTable[((u32)sVolcanicBombFallAngle2 >> 0x18) * 4];
        modelPosition.z = z - (y - mStartPosition.y) * (*p + p[1] * ((f32)(u32)(sVolcanicBombFallAngle2 & 0xFFFFFF) * 5.9604645e-8f));
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        makeMatrixY(&model2->mMatrix, mAngle, &modelPosition);
        mModel->updateMatrix();
        mCollider.mIsEnabled = true;
        if (!mEventPlayer.mEffects) {
            mFallEffect.mEvent = NULL;
            mFallEffect.mId = 0;
        } else {
            xlink::EventELink* event = mFallEffect.mEvent;
            if (event && event->mId == mFallEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&modelPosition, mEventPlayer.mEffects, "Fall");
            copy<2>(&mFallEffect, &modelPosition);
        }
    }
    mPosition.setAdd(mPosition, mVelocity);
    moveAndCollide((sead::Vector3f*)&sead::Vector3f::zero, 0xDDF, mShape->mRadius);
    if (isOnGround() || (mContactFlags.mFlags & 16) != 0) breakApart();
}

void ObjVolcanicBomb::executeWait()
{

}

ObjVolcanicBomb::ObjVolcanicBomb(ActorParam* param)
    : Actor(param), mShape((CollisionShapeSphere*)createShape(0)), mShadow(createShadow(0))
{
    s32 b4c;
    f32 x;
    f32 z;
    s32 v2 = data_006A3058;
    s32 v = data_006A305C;
    mListenerDelegate.mListener = &((ObjVolcanicBomb_40C&)*this);
    mListenerDelegate.mFunction[0] = v2;
    mListenerDelegate.mFunction[1] = v;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    copy<2>((void*)mIgnoreDelegate.mFunction, (void*)data_006A3060);
    mIgnoreDelegate.mOwner = this;
    mFallEffect.mEvent = NULL;
    mFrames = 0;
    mIsCopy = false;
    mSpawnsDeadRock = false;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Regist, "cState_Regist", &ObjVolcanicBomb::enterRegist, &ObjVolcanicBomb::executeRegist, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjVolcanicBomb::enterWait, &ObjVolcanicBomb::executeWait, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjVolcanicBomb::enterFall, &ObjVolcanicBomb::executeFall, &ObjVolcanicBomb::exitFall);
    mStateMachine.registerState(cState_Delete, "cState_Delete", &ObjVolcanicBomb::enterDelete, &ObjVolcanicBomb::executeDelete, &ObjVolcanicBomb::exitDelete);
    s32 isCopy = param->mFloatArg != 0.0f ? 1 : 0;
    mIsCopy = isCopy;
    if (isCopy == 0) {
        mModel = createModel(0, 0, 0, true, 0, 0);
        mStateMachine.change(cState_Regist);
    } else {
        ActorModel* actorModel = createModel(0, 1, 0, true, 0, 0);
        mModel = actorModel;
        actorModel->setVisible(false);
        mShadow->setVisible(false);
        mCollider.mIsEnabled = false;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        f32 x21 = mStartPosition.x;
        f32 startY = mStartPosition.y + 60.0f;
        z = mStartPosition.z;
        f32 startX = sPadMgr->mRandom.getF32() * 2.0f - 1.0f + x21;
        mPrevPosition.x = startX;
        mPrevPosition.y = startY;
        mPrevPosition.z = z;
        mPosition.x = startX;
        mPosition.y = startY;
        mPosition.z = z;
        mStateMachine.change(cState_Fall);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    CollisionShapeSphere* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
    HitAttr* hitAttr = getHitAttr(0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    b4c = mId;
    initCollider(&mCollider, mShape, hitAttr, &b4c, mRoom, NULL, 0xFFFF);
}

ObjVolcanicBomb::~ObjVolcanicBomb()
{

}
