#include "Actor/Item/ObjHeart.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/ItemStopVelocity.hpp"
#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/FloorKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ObjHeart::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mPosition.setAdd(mPosition, mVelocity);
    mPosition.setAdd(mPosition, mGroundVelocity);
    updateItem();
    updateModel(mAngle, &mPosition);
}

void ObjHeart::onPullEnd()
{
    s32 nextState;
    if (getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        nextState = 4;
    } else {
        nextState = 1;
    }
    mStateMachine.change(nextState);
}

void ObjHeart::executeShrink()
{
    if (mFallMotion.updateFall()) mIsDead = true;
}

s32 ObjHeart::onSignal(s32 signal)
{
    mStateMachine.change(cState_Fall);
    return 0;
}

void ObjHeart::enterBlow()
{
    mTouchHeightMax = 3.85f;
    unk427 = 1;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.25f;
    mVelocity.z = 0.0f;
}

void ObjHeart::enterFall()
{
    unk427 = 0;
    mHeartModel->setVisible(true);
    mHeartShadow->setVisible(true);
    mCollisionKind = 0;
}

void ObjHeart::enterStop()
{
    sead::Vector3f* itemStopVelocity = getItemStopVelocity();
    f32 x = itemStopVelocity->x;
    f32 y = itemStopVelocity->y;
    mVelocity.z = itemStopVelocity->z;
    mVelocity.x = x;
    mVelocity.y = y;
    if (mSerial >= 0) return;
    startVanish(-1);
}

void ObjHeart::enterCarry()
{

}

void ObjHeart::enterShrink()
{
    mHeartShadow->setVisible(false);
    mFallMotion.startFall();
}

void ObjHeart::executeWaterFloat()
{

}

bool ObjHeart::onShadowLinkTouch(EnemyShadowLink* shadowLink)
{
    s32 v = (s32)shadowLink;
    if (v != 0) {
        ((EnemyShadowLink*)v)->addLife(4);
        sSoundMgr->playShadowLinkSE("SE_PL_HEART_GET", NULL);
        if ((u16)mArgs[0] == 1) ((ActorParam*)&mParamProfile)->markRemoved();
        v = 1;
        mIsDead = v;
    }
    return v;
}

void ObjHeart::enterWaterFloat()
{
    startWaterFloat();
    if (mSerial >= 0) return;
    startVanish(-1);
}

bool ObjHeart::isInRange()
{
    s32 isShown = Actor::isInRange();
    mHeartModel->setVisible(isShown);
    mHeartShadow->setVisible(isShown);
    return isShown;
}

bool ObjHeart::onPlayerTouch(s32 hitKind)
{
    bool isTaken = sPlayerMgr->addLife(4, 1);
    if (isTaken) {
        sSoundMgr->playSystemSE("SE_PL_HEART_GET", NULL);
        if ((u16)mArgs[0] == 1) ((ActorParam*)&mParamProfile)->markRemoved();
        isTaken = true;
        mIsDead = isTaken;
    }
    return isTaken;
}

void ObjHeart::onPullStart()
{
    mStateMachine.change(cState_Carry);
}

void ObjHeart::executeBlow()
{
    f32 x;
    mVelocity.y -= 0.01f;
    s32 swayPhase = mSwayPhase;
    s32 newPhase = swayPhase + mSwaySpeed;
    mSwayPhase = newPhase;
    f32* newSinCos = &sSinCosTable[((u32)newPhase >> 0x18) * 4];
    f32* oldSinCos = &sSinCosTable[((u32)swayPhase >> 0x18) * 4];
    mVelocity.x = (*newSinCos + newSinCos[1] * ((f32)(u32)(newPhase & 0xFFFFFF) * 5.9604645e-8f) - (*oldSinCos + oldSinCos[1] * ((f32)(u32)(swayPhase & 0xFFFFFF) * 5.9604645e-8f))) * 0.4f;
    if (mTouchesGround) mVelocity.y = 0.0f;
    if (!(mVelocity.y <= 0.0f)) return;
    mStateMachine.change(cState_Fall);
}

void ObjHeart::executeFall()
{
    f32 y;
    f32 x;
    mVelocity.y -= 0.005f;
    s32 swayPhase = mSwayPhase;
    s32 newPhase = mSwaySpeed + swayPhase;
    mSwayPhase = newPhase;
    f32* newSinCos = &sSinCosTable[((u32)newPhase >> 0x18) * 4];
    f32* oldSinCos = &sSinCosTable[((u32)swayPhase >> 0x18) * 4];
    mVelocity.x = (*newSinCos + newSinCos[1] * ((f32)(u32)(newPhase & 0xFFFFFF) * 5.9604645e-8f) - (*oldSinCos + oldSinCos[1] * ((f32)(u32)(swayPhase & 0xFFFFFF) * 5.9604645e-8f))) * 0.4f;
    mVelocity.z = 0.0f;
    y = mVelocity.y;
    mVelocity.y = y > -0.1f ? y : -0.1f;
    if (mPosition.y <= mStartPosition.y && getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        mStateMachine.change(cState_Shrink);
        return;
    }
    bool inWater = isInWater();
    if (!inWater) {
        bool onGround = isOnGround();
        if (onGround && (u8)mStateMachine.mState != cState_Shrink) mStateMachine.change(cState_Stop);
    } else {
        mStateMachine.change(cState_WaterFloat);
    }
}

void ObjHeart::executeStop()
{
    sead::Vector3f* itemStopVelocity = getItemStopVelocity();
    f32 x = itemStopVelocity->x;
    f32 y = itemStopVelocity->y;
    mVelocity.z = itemStopVelocity->z;
    mVelocity.x = x;
    mVelocity.y = y;
    if (!touchesValley()) {
        if (!isOnGround()) mStateMachine.change(cState_Fall);
    } else {
        mStateMachine.change(cState_Shrink);
    }
}

ObjHeart::ObjHeart(ActorParam* param)
    : PickupItem(param), mHeartShadow(createShadow(0))
{
    s32 swaySpeed;
    mHeartModel = NULL;
    mStateMachine.mOwner = NULL;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mSwayPhase = mAngle;
    if ((s32)(sPadMgr->mRandom.getU32() & 1) != 0) {
        swaySpeed = 0x3333333;
    } else {
        swaySpeed = (s32)(s32)0xFCCCCCCD;
    }
    mSwaySpeed = swaySpeed;
    mIsDropped = false;
    mShadow = mHeartShadow;
    ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
    mHeartModel = actorModel;
    mModel = actorModel;
    setItemNum(8);
    ActorModel* heartModel = mHeartModel;
    heartModel->mFlags |= 0x40000000;
    makeMatrixY(&heartModel->mMatrix, mAngle, &mPosition);
    updateModel(mAngle, &mPosition);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Blow, "cState_Blow", &ObjHeart::enterBlow, &ObjHeart::executeBlow, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjHeart::enterFall, &ObjHeart::executeFall, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjHeart::enterStop, &ObjHeart::executeStop, NULL);
    mStateMachine.registerState(cState_WaterFloat, "cState_WaterFloat", &ObjHeart::enterWaterFloat, &ObjHeart::executeWaterFloat, NULL);
    mStateMachine.registerState(cState_Shrink, "cState_Shrink", &ObjHeart::enterShrink, &ObjHeart::executeShrink, NULL);
    mStateMachine.registerState(cState_Carry, "cState_Carry", &ObjHeart::enterCarry, &ObjHeart::executeCarry, NULL);
    if (mSerial < 0) {
        if ((u16)param->mArgs[1] == 0) {
            mTimer.mDuration = 0x168;
            mTimer.mRate = 0.0027777778f;
            mTimer.mTime = 0;
            mStateMachine.change(cState_Stop);
        } else {
            mSwayPhase = 0;
            mStateMachine.change(cState_Blow);
        }
        mIsDropped = true;
    } else {
        mStateMachine.change(cState_Stop);
    }
}

ObjHeart::~ObjHeart()
{

}
