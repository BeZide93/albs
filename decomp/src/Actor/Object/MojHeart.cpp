#include "Actor/Object/MojHeart.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MojHeartState.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
extern u8 data_0069D168[];

bool MojHeart::preCalc()
{
    bool isActive = Actor::preCalc();
    if ((sMiniGameMgr->mFlags & 8) != 0) isActive = true;
    return isActive;
}

void MojHeart::changeState(MojHeartState state)
{
    Shadow* shadow;
    Shadow* shadow2;
    switch (state) {
    case cMojHeartState_Hidden:
        shadow = mShadow;
        if (shadow) shadow->setVisible(false);
        mPosition.y += 2.5f;
        mModel->setVisible(false);
        mIsVisible = false;
        break;
    case cMojHeartState_Fall:
        mStateTimer = 0xB4;
        mEventStep = 1;
        break;
    case cMojHeartState_Land:
        mStateTimer = 0;
        break;
    case cMojHeartState_Wait:
        shadow2 = mShadow;
        if (shadow2) shadow2->setVisible(true);
        mModel->setVisible(true);
        mIsVisible = true;
        break;
    case cMojHeartState_Rise:
        mRiseTargetY = mPosition.y + 1.0f;
        mRiseTimer.mDuration = 0x1E;
        mRiseTimer.mRate = 0.033333335f;
        mRiseTimer.mTime = 0;
        break;
    default:
        break;
    }
    mState = state;
}

void MojHeart::updateFall()
{
    f32 y;
    u8 stateTimer = mStateTimer;
    if (stateTimer == 0) {
        f32 scaleRate = mScaleRate;
        f32 newScaleRate = scaleRate + (1.0f - scaleRate) * 0.125f;
        mScaleRate = newScaleRate;
        mScale.x = newScaleRate;
        mScale.y = newScaleRate;
        mScale.z = newScaleRate;
        f32 fallSpeed = mVelocity.y - 0.005f;
        y = mPosition.y;
        if (fallSpeed < -0.4f) fallSpeed = -0.4f;
        mVelocity.y = fallSpeed;
        f32 groundY = mStartPosition.y;
        mPosition.y = y + fallSpeed;
        if (y + fallSpeed < groundY && fallSpeed < 0.0f) {
            if (fallSpeed > -0.05f) {
                mPosition.y = groundY;
                mVelocity.y = -0.0f;
                changeState(cMojHeartState_Land);
                return;
            }
            playSE(sead::SafeString("SE_HeartContainer_BOUND"), NULL);
            f32 bounceSpeed = mVelocity.y * -0.5f;
            mPosition.y = mStartPosition.y;
            mVelocity.y = bounceSpeed;
        }
    } else {
        s32 framesLeft = (u8)(stateTimer - 1);
        mStateTimer = framesLeft;
        if (framesLeft == 0) {
            Shadow* shadow = mShadow;
            mIsVisible = true;
            if (shadow) shadow->setVisible(true);
            mVelocity.y = 0.0f;
            mModel->setVisible(true);
            mScaleRate = 0.1f;
            mScale.x = 0.1f;
            mScale.y = 0.1f;
            mScale.z = 0.1f;
            playSE(sead::SafeString("SE_HeartContainer_APPEAR"), NULL);
        }
    }
}

void MojHeart::postCalc(s32 result)
{
    updateModel();
    Actor::postCalc(result);
}

void MojHeart::onGetDemoEnd()
{
    setFlag(1, true);
    ((ActorParam*)&mParamProfile)->markRemoved();
    mIsDead = true;
}

void MojHeart::updateModel()
{
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = mScale;
    mModel->updateMatrix();
    CollisionShape* shape = mShape;
    if (shape) {
        f32 shapeY = mPosition.y + mHalfHeight;
        f32 z = mPosition.z;
        shape->mPosition.x = mPosition.x;
        shape->mPosition.y = shapeY;
        shape->mPosition.z = z;
        mShape->update();
    }
    Shadow* shadow = mShadow;
    if (!shadow) return;
    shadow->setPosition(&mPosition);
}

void MojHeart::onEventCalc(Event* event)
{
    CameraParam cameraParam;
    sead::Vector3f target;
    f32 x;
    if (mState == cMojHeartState_Hidden && isFlagOn(0) && !isFlagOn(1)) {
        changeState(cMojHeartState_Fall);
        playSE(sead::SafeString("SE_HeartContainer_APPEAR_PRE"), NULL);
    }
    u8 eventStep = mEventStep;
    if (mGetDemoStep == 1) {
        if (eventStep != 2) {
            s32 actorId = getActorId();
            bool isStarted = sPlayerMgr->startGetDemo((GetItem)(actorId == cActorId_MojHeartContainer ? 4 : 8), (ObjPendantDelegate*)&mGetDemoDelegate);
            if (isStarted) {
                mGetDemoStep = 2;
            } else {
                mGetDemoStep = 0;
            }
        }
    } else if (eventStep == 1) {
        MainCamera* camera = sCameraMgr->mCamera;
        f32 angleX = flt(sCameraParams[7].mAngleX);
        f32 angleY = flt(sCameraParams[7].mAngleY);
        f32 distance = sCameraParams[7].mDistance;
        f32 levelDistance = sCameraParams[7].mStereoParam.mLevelDistance;
        f32 factor = sCameraParams[7].mStereoParam.mFactor;
        f32 x11 = data_00708BEC;
        f32 x12 = sCameraParams[7].mAtOffset.x;
        cameraParam.mFovy = sCameraParams[7].mFovy;
        (f32&)cameraParam.mAngleX = angleX;
        (f32&)cameraParam.mAngleY = angleY;
        cameraParam.mDistance = distance;
        cameraParam.mStereoParam.mLevelDistance = levelDistance;
        cameraParam.mStereoParam.mFactor = factor;
        field<f32>(&cameraParam, 0x18) = x11;
        cameraParam.mAtOffset.x = x12;
        s32 v7 = data_00708BFC;
        copy<2>(&cameraParam.mAtOffset.y, (void*)data_00708BF4);
        field<s32>(&cameraParam, 0x28) = v7;
        cameraParam.mAngleY = camera->mAngleY;
        f32 x13 = func_00115C54(&target, &mPosition, &cameraParam.mAtOffset);
        CameraEvent* cameraEvent = mCameraEvent;
        bool isRequested = cameraEvent->requestWithCamera(&target, &cameraParam, false);
        if (isRequested) mEventStep = 2;
    }
}

bool MojHeart::isInRange()
{
    s32 inRange = Actor::isInRange();
    ActorModel* model = mModel;
    if (model) model->setVisible(inRange != 0 && mIsVisible ? 1 : 0);
    return inRange;
}

void MojHeart::calc()
{
    switch (mState) {
    case cMojHeartState_Fall:
        updateFall();
        return;
    case cMojHeartState_Land:
        if (mStateTimer > 0x14) {
            if (mCameraEvent->requestEnd(sCameraParams[7].mEndFrames)) mEventStep = 3;
            changeState(cMojHeartState_Wait);
        }
        mStateTimer++;
        break;
    case cMojHeartState_Wait:
        if (checkHitInRoom(mShape, NULL, 0x100, NULL, NULL)) {
            if (mWasPlayerAway) {
                if (mGetDemoStep == 0) mGetDemoStep = 1;
                return;
            }
        } else {
            mWasPlayerAway = true;
        }
        break;
    case cMojHeartState_Rise:
        if (sMenuMgr->isWipeClosed()) {
            mIsDead = true;
        } else {
            u32 time = mRiseTimer.mTime;
            u32 duration = mRiseTimer.mDuration;
            if (time < duration) {
                mRiseTimer.mTime = (s32)time + 1;
                s32 framesLeft = duration - ((s32)time + 1);
                if (framesLeft <= 1) framesLeft = 1;
                f32 y = mPosition.y;
                mPosition.y = y + (mRiseTargetY - y) * (1.0f / (f32)framesLeft);
                return;
            }
        }
        break;
    case cMojHeartState_Hidden: default:
        break;
    }
}

MojHeart::MojHeart(ActorParam* param)
    : Actor(param)
{
    f32 x;
    mShape = createShape(0);
    mStateTimer = 0;
    mIsVisible = true;
    mGetDemoStep = 0;
    mWasPlayerAway = false;
    mEventStep = 0;
    unk418 = 0;
    unk41C = 0;
    unk420 = 0.0f;
    mScaleRate = 1.0f;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mHalfHeight = getShapeHalfSize(0, 1);
    mState = cMojHeartState_Wait;
    mModel = NULL;
    mCameraEvent = new CameraEvent("\203\156\201\133\203\147\202\314\212\355\203\103\203\170\203\223\203\147" /* ハートの器イベント */, mId, 5, true);
    copy<2>((void*)mGetDemoDelegate.mFunction, (void*)data_0069D168);
    mGetDemoDelegate.mOwner = this;
    mRiseTargetY = 0.0f;
    mRiseTimer.mTime = 0;
    mRiseTimer.mDuration = 0;
    mRiseTimer.mRate = 1.0f;
    mShadow = createShadow(0);
    if (isFlagOn(1)) {
        mIsDead = true;
    } else {
        ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
        Shadow* shadow = mShadow;
        mModel = actorModel;
        if (shadow) shadow->followActor();
        if (mFlagNums[0] == 0) {
            if ((sMiniGameMgr->mFlags & 8) != 0) {
                changeState(cMojHeartState_Rise);
                goto L7A;
            }
        } else if (!isFlagOn(0)) {
            changeState(cMojHeartState_Hidden);
            goto L7A;
        }
        changeState(cMojHeartState_Wait);
    L7A:;
        updateModel();
        registerEventReceiver();
    }
}

MojHeart::~MojHeart()
{

}
