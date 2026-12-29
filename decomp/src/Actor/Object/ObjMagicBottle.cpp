#include "Actor/Object/ObjMagicBottle.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ItemStopVelocity.hpp"
#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/FloorKind.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void ObjMagicBottle::executeBound()
{
    f32 rate;
    u32 duration = mBoundTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mBoundTimer.mTime;
        if ((s32)time != 0) {
            rate = duration <= time ? 1.0f : (f32)(u32)time * mBoundTimer.mRate;
            goto L14;
        }
    }
    rate = 0.0f;
L14:;
    f32 wave = sinF(6.2831855f * rate * 1.5f);
    f32 damping = 1.0f - rate;
    u32 timeNow = mBoundTimer.mTime;
    u32 durationNow = mBoundTimer.mDuration;
    f32 swing = wave * damping;
    if (!(swing > 0.0f)) swing = -swing;
    f32 height = swing * 2.0f;
    if (durationNow <= timeNow) {
        bool onGround = isOnGround();
        if (!onGround) {
            mVelocity.y = -0.175f;
        } else {
            unk427 = 0;
            mStateMachine.change(cState_Stop);
        }
        return;
    }
    mBoundTimer.mTime = (s32)timeNow + 1;
    if (rate < 0.8f) {
        if (!mIsBoundSoundReady) {
            if (height > 0.1f && mPrevBoundHeight > height) mIsBoundSoundReady = true;
        } else if (height < 0.1f) {
            SoundHandle sound;
            playSE(sead::SafeString("SE_MagicBottle_BOUND"), &sound);
            bool hasSound = sound.isAttached();
            if (hasSound) sound.setVolume(0, damping);
            mIsBoundSoundReady = false;
        }
    }
    mPrevBoundHeight = height;
    mBoundHeight = height;
}

void ObjMagicBottle::executeCarry()
{

}

void ObjMagicBottle::onPullEnd()
{
    s32 nextState;
    if (getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        nextState = 6;
    } else {
        nextState = 2;
    }
    mStateMachine.change(nextState);
}

void ObjMagicBottle::executeShrink()
{
    if (mFallMotion.updateFall()) mIsDead = true;
}

void ObjMagicBottle::postCalc(s32 result)
{
    if (result == 0 && (u8)mStateMachine.mState == cState_Stop) {
        mFallTimer.mDuration = 3;
        mFallTimer.mRate = 0.33333334f;
        mFallTimer.mTime = 0;
    }
    PickupItem::postCalc(result);
}

void ObjMagicBottle::executeGetDemo()
{
    if (!sPlayerMgr->isGetDemoRunning()) {
        sPlayerMgr->refillMagic();
        ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
    }
}

void ObjMagicBottle::enterBlow()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.3f;
    mVelocity.z = 0.0f;
}

void ObjMagicBottle::enterFall()
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = -0.175f;
    mCollisionKind = 0;
    mFallTimer.mDuration = 3;
    mFallTimer.mRate = 0.33333334f;
    mFallTimer.mTime = 0;
}

void ObjMagicBottle::enterStop()
{
    sead::Vector3f* stopVelocity = getItemStopVelocity();
    f32 x = stopVelocity->x;
    f32 y = stopVelocity->y;
    mVelocity.z = stopVelocity->z;
    mVelocity.x = x;
    mVelocity.y = y;
    if (mIsDropped != 0) startVanish(0x320);
    mFallTimer.mDuration = 3;
    mFallTimer.mRate = 0.33333334f;
    mFallTimer.mTime = 0;
}

void ObjMagicBottle::enterBound()
{
    unk427 = 1;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mBoundTimer.mDuration = 0x50;
    mBoundTimer.mRate = 0.0125f;
    mBoundTimer.mTime = 0;
    mPrevBoundHeight = 0.0f;
    mIsBoundSoundReady = true;
}

void ObjMagicBottle::enterCarry()
{

}

void ObjMagicBottle::enterShrink()
{
    mShadow->setVisible(false);
    mFallMotion.startFall();
}

void ObjMagicBottle::executeWaterFloat()
{

}

void ObjMagicBottle::onGetDemoStart()
{
    sEventMgr->setFlag(0x3C5, true);
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mStateMachine.change(cState_GetDemo);
}

void ObjMagicBottle::enterGetDemo()
{

}

void ObjMagicBottle::onEventCalc(Event* event)
{
    if (mNeedsGetDemo && sPlayerMgr->startGetDemo(cGetItem_GanbariTubo, (ObjPendantDelegate*)&mGetDemoDelegate)) mNeedsGetDemo = false;
}

void ObjMagicBottle::enterWaterFloat()
{
    startWaterFloat();
    if (mSerial >= 0) return;
    startVanish(0x320);
}

bool ObjMagicBottle::onPlayerTouch(s32 hitKind)
{
    if (mSerial >= 0 || (u8)mStateMachine.mState != cState_Blow) {
        sSoundMgr->playSystemSE("SE_PL_MAGIC_BOTTLE_GET", NULL);
        if ((u8)mStateMachine.mState != cState_GetDemo) {
            if (sEventMgr->isFlagOn(0x3C5)) {
                sPlayerMgr->refillMagic();
                ((ActorParam*)&mParamProfile)->markRemoved();
                mIsDead = true;
                return true;
            }
            mNeedsGetDemo = true;
        }
    }
    return false;
}

void ObjMagicBottle::calc()
{
    sead::Vector3f modelPosition;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mPosition.setAdd(mPosition, mVelocity);
    if ((u8)mStateMachine.mState != cState_Bound || mFallTimer.mTime < mFallTimer.mDuration) mPosition.setAdd(mPosition, mGroundVelocity);
    updateItem();
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    modelPosition.x = mPosition.x;
    modelPosition.y = y;
    modelPosition.z = z;
    modelPosition.y = y + mBoundHeight;
    updateModel(mAngle, &modelPosition);
}

void ObjMagicBottle::onPullStart()
{
    mStateMachine.change(cState_Carry);
}

void ObjMagicBottle::executeBlow()
{
    f32 velocityY = mVelocity.y - 0.03f;
    mVelocity.y = velocityY;
    if (velocityY <= 0.0f) mStateMachine.change(cState_Fall);
    if (mTouchesGround) {
        mVelocity.y = 0.0f;
        mStateMachine.change(cState_Fall);
    }
}

void ObjMagicBottle::executeFall()
{
    u32 time = mFallTimer.mTime;
    if (time >= mFallTimer.mDuration) {
        if (mPosition.y <= mStartPosition.y && getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
            mStateMachine.change(cState_Shrink);
            return;
        }
        if (!touchesWater()) {
            if (!touchesLava()) {
                if (!isOnGround() || (u8)mStateMachine.mState == cState_Shrink) return;
                mStateMachine.change(cState_Bound);
                return;
            }
        } else if (isInWater()) {
            mStateMachine.change(cState_WaterFloat);
            return;
        }
        mStateMachine.change(cState_Stop);
        return;
    }
    mFallTimer.mTime = (s32)time + 1;
}

void ObjMagicBottle::executeStop()
{
    sead::Vector3f* stopVelocity = getItemStopVelocity();
    f32 x = stopVelocity->x;
    f32 y = stopVelocity->y;
    mVelocity.z = stopVelocity->z;
    mVelocity.x = x;
    mVelocity.y = y;
    u32 time = mFallTimer.mTime;
    if (mFallTimer.mDuration > time) {
        mFallTimer.mTime = (s32)time + 1;
    } else if (isOnGround() || mIsDropped == 0) {
        if (touchesValley()) mStateMachine.change(cState_Shrink);
    } else {
        mStateMachine.change(cState_Fall);
    }
}

static inline void startTimer(Timer* timer, u32 frames)
{
    timer->mDuration = frames;
    timer->mRate = frames == 0 ? 0.0f : 1.0f / frames;
    timer->mTime = 0;
}

ObjMagicBottle::ObjMagicBottle(ActorParam* param)
    : PickupItem(param),
      mBottleModel(NULL),
      mBottleShadow(createShadow(0)),
      mHalfSizeY(getShapeHalfSize(0, 1)),
      unk510(0.0f),
      mPrevBoundHeight(0.0f),
      mIsDropped(false),
      mBoundHeight(0.0f),
      mGetDemoDelegate(this, &ObjMagicBottle::onGetDemoStart),
      mIsBoundSoundReady(false),
      mNeedsGetDemo(false)
{
    startTimer(&mBoundTimer, 0xFFFF);
    mFallTimer.mTime = 0;
    mFallTimer.mDuration = 0;
    mFallTimer.mRate = 1.0f;
    mShadow = mBottleShadow;

    mBottleModel = createModel(1, 0, 0, true, 0, 0);
    mModel = mBottleModel;
    mModel->mFlags |= 0x40000000;
    makeMatrixY(&mModel->mMatrix, mAngle, &mPosition);
    mBottleModel->updateMatrix();

    mStateMachine.initialize(this, 8);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.registerState(cState_Bound, "cState_Bound", &ObjMagicBottle::enterBound, &ObjMagicBottle::executeBound, NULL);
    mStateMachine.registerState(cState_Blow, "cState_Blow", &ObjMagicBottle::enterBlow, &ObjMagicBottle::executeBlow, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjMagicBottle::enterFall, &ObjMagicBottle::executeFall, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjMagicBottle::enterStop, &ObjMagicBottle::executeStop, NULL);
    mStateMachine.registerState(cState_Carry, "cState_Carry", &ObjMagicBottle::enterCarry, &ObjMagicBottle::executeCarry, NULL);
    mStateMachine.registerState(cState_WaterFloat, "cState_WaterFloat", &ObjMagicBottle::enterWaterFloat, &ObjMagicBottle::executeWaterFloat, NULL);
    mStateMachine.registerState(cState_Shrink, "cState_Shrink", &ObjMagicBottle::enterShrink, &ObjMagicBottle::executeShrink, NULL);
    mStateMachine.registerState(cState_GetDemo, "cState_GetDemo", &ObjMagicBottle::enterGetDemo, &ObjMagicBottle::executeGetDemo, NULL);

    mIsDropped = mSerial >= 0 ? 0 : param->mArgs[0];
    if (mSerial < 0 && param->mArgs[0] != 0) {
        mStateMachine.change(cState_Blow);
    } else {
        mStateMachine.change(cState_Stop);
    }
    if (!sEventMgr->isFlagOn(0x3C5)) registerEventReceiver();
}

ObjMagicBottle::~ObjMagicBottle()
{

}

void PlayerMgr::refillMagic()
{
    mPlayer->refillMagic();
}
