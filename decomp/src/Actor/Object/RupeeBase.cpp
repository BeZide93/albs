#include "Actor/Object/RupeeBase.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ItemStopVelocity.hpp"
#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeKind.hpp"
#include "Actor/Object/RupeeMode.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CheckShapes.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/FloorKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A27E4;
extern s32 data_006A27E8;

void RupeeBase::executeBound()
{
    f32 rate;
    u32 duration = mTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mTimer.mTime;
        if ((s32)time != 0) {
            rate = duration <= time ? 1.0f : (f32)(u32)time * mTimer.mRate;
            goto L15;
        }
    }
    rate = 0.0f;
L15:;
    f32 x2 = sinF(6.2831855f * rate * 1.5f);
    f32 remainingRate = 1.0f - rate;
    u32 time2 = mTimer.mTime;
    u32 duration2 = mTimer.mDuration;
    f32 height = x2 * remainingRate;
    if (!(height > 0.0f)) height = -height;
    f32 boundHeight = height * 2.0f;
    if (duration2 <= time2) {
        bool isLanded = isOnGround();
        if (!isLanded) {
            mVelocity.y = -0.175f;
        } else {
            unk427 = 0;
            mStateMachine.change(cState_Stop);
        }
        return;
    }
    mTimer.mTime = (s32)time2 + 1;
    if (rate < 0.8f) {
        if (!mIsBoundSoundReady) {
            if (boundHeight > 0.1f && mPrevBoundHeight > boundHeight) mIsBoundSoundReady = true;
        } else if (boundHeight < 0.1f) {
            SoundHandle sound;
            playSE(sead::SafeString("SE_Rupee_BOUND"), &sound);
            bool v8 = sound.isAttached();
            if (v8) sound.setVolume(0, remainingRate);
            mIsBoundSoundReady = false;
        }
    }
    mPrevBoundHeight = boundHeight;
    mBoundHeight = boundHeight;
}

void RupeeBase::executeCarry()
{

}

void RupeeBase::executeErase()
{

}

void RupeeBase::onPullEnd()
{
    s32 nextState;
    if ((u8)mStateMachine.mState != cState_GetDemo) {
        if (getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
            nextState = 6;
        } else {
            nextState = 2;
        }
        mStateMachine.change(nextState);
    }
}

bool RupeeBase::preCalc()
{
    s32 canCalc;
    if (!PickupItem::preCalc() && mMode != cRupeeMode_HappyLake) {
        canCalc = 0;
    } else {
        canCalc = 1;
    }
    return canCalc;
}

void RupeeBase::enterKu()
{
    mFlightStartY = mPosition.y;
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
    mHasLanded = false;
    playSE(sead::SafeString("SE_Rupee_APPEAR_KU"), NULL);
}

void RupeeBase::executeShrink()
{
    if (mFallMotion.updateFall()) mIsDead = true;
}

bool RupeeBase::isLit()
{
    s32 lightSphere[23];
    s32 level;
    bool isInLight;
    s64 q1;
    LightMgr* sLightMgr2 = sLightMgr;
    LightTransition* transition = sLightMgr2->mTransition;
    if (transition) {
        DarkLightFollower* darkLights = transition->mDarkLights;
        if (darkLights) {
            level = darkLights->mLevel;
            if (level >= 2) goto L4B;
        }
    }
    ((CollisionShapeSphere*)lightSphere)->mPosition.x = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mPosition.y = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mPosition.z = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mPrevPosition.x = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mPrevPosition.y = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mPrevPosition.z = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mLastPosition.x = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mLastPosition.y = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mLastPosition.z = 0.0f;
    ((CollisionShapeSphere*)lightSphere)->mFlags = 0;
    ((CollisionShapeSphere*)lightSphere)->mIsPlaced = false;
    ((CollisionShapeSphere*)lightSphere)->mAttribute = 0;
    ((CollisionShapeSphere*)lightSphere)->mMin.x = 3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mMin.y = 3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mMin.z = 3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mMax.x = -3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mMax.y = -3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mMax.z = -3.40282347e38f;
    ((CollisionShapeSphere*)lightSphere)->mType = cCollisionShapeType_Sphere;
    ((CollisionShapeSphere*)lightSphere)->unk50 = 0;
    ((CollisionShapeSphere*)lightSphere)->unk4C = 0;
    field<s32>(((CollisionShapeSphere*)lightSphere), 0x0) = (s32)data_006F0EAC;
    ((CollisionShapeSphere*)lightSphere)->mRadius = 0.0f;
    if (sLightMgr2->getKandelaarLight(((CollisionShapeSphere*)lightSphere))) {
        f32 radius = ((CollisionShapeSphere*)lightSphere)->mRadius + -2.3f;
        if (radius < 0.0f) radius = 0.0f;
        ((CollisionShapeSphere*)lightSphere)->mRadius = radius;
        q1 = ((s64 (*)(void*, void*, void*))&checkShapes)(((CollisionShapeSphere*)lightSphere), mTouchShape, NULL);
        bool isTouching = (s32)q1;
        level = (s32)(q1 >> 32);
        if (isTouching) goto L4B;
    }
    isInLight = checkHitInRoom(mTouchShape, NULL, 2, NULL, NULL);
    if (!isInLight) return isInLight;
L4B:;
    isInLight = true;
    return isInLight;
}

void RupeeBase::postCalc(s32 result)
{
    if (result == 0 && (u8)mStateMachine.mState == cState_Stop) {
        mWaitTimer.mDuration = 3;
        mWaitTimer.mRate = 0.33333334f;
        mWaitTimer.mTime = 0;
    }
    PickupItem::postCalc(result);
}

void RupeeBase::executeGetDemo()
{
    if (!sPlayerMgr->isGetDemoRunning()) {
        ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
    }
}

s32 getRupeeValue(s32 kind)
{
    switch (kind) {
    case 0:
        return 1;
    case 1:
        return 5;
    case 2:
        return 0x14;
    case 3:
        return 0x32;
    case 4:
        return 0x64;
    case 5:
        return 0x12C;
    default:
        return 0;
    }
}

// The frame of the animation "color" that has the color of this kind of rupee.
f32 getRupeeColorFrame(s32 kind, s32 variant)
{
    f32 frame = 0.0f;
    if (variant == 0) {
        if (kind != 0) {
            if (kind == 1) {
                frame = 1.0f;
            } else {
                if (kind != 2) {
                    if (kind == 3) frame = 6.0f;
                    return frame;
                }
                frame = 2.0f;
            }
        }
    } else if (kind == 0) {
        frame = 3.0f;
    } else if (kind == 1) {
        frame = 4.0f;
    } else if (kind == 2) {
        frame = 5.0f;
    } else if (kind == 3) {
        frame = 7.0f;
    }
    return frame;
}

void RupeeBase::playBoundSound()
{
    if (mBounceNum < 4) {
        SoundHandle sound;
        playSE(sead::SafeString("SE_Rupee_BOUND"), &sound);
        if (sound.isAttached()) sound.setVolume(0, 1.0f - (f32)(u32)mBounceNum * 0.3f);
    }
}

void RupeeBase::enterBlow()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.3f;
    mVelocity.z = 0.0f;
}

void RupeeBase::enterFall()
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = -0.175f;
    mCollisionKind = 0;
    mWaitTimer.mDuration = 3;
    mWaitTimer.mRate = 0.33333334f;
    mWaitTimer.mTime = 0;
}

void RupeeBase::enterRock()
{

}

void RupeeBase::enterStop()
{
    sead::Vector3f* itemStopVelocity = getItemStopVelocity();
    f32 x = itemStopVelocity->x;
    f32 y = itemStopVelocity->y;
    mVelocity.z = itemStopVelocity->z;
    mVelocity.x = x;
    mVelocity.y = y;
    RupeeMode mode = mMode;
    if (mode != cRupeeMode_Placed && mode != cRupeeMode_Stay) startVanish(-1);
    mWaitTimer.mDuration = 3;
    mWaitTimer.mRate = 0.33333334f;
    mWaitTimer.mTime = 0;
}

void RupeeBase::enterTree()
{
    mCollisionMask = 0;
}

void RupeeBase::executeHappyLake()
{
    s32 effect[3];
    f32 velocityY = mVelocity.y - 0.03f;
    mVelocity.y = velocityY;
    if (velocityY <= -0.3f) velocityY = -0.3f;
    mVelocity.y = velocityY;
    mPosition.setAdd(mPosition, mVelocity);
    if (mPosition.y <= mStartPosition.y && getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        mStateMachine.change(cState_Shrink);
        return;
    }
    if (isOnGround()) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "WaterCrown");
        mStateMachine.change(cState_Erase);
    }
}

void RupeeBase::enterBound()
{
    unk427 = 1;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTimer.mDuration = 0x50;
    mTimer.mRate = 0.0125f;
    mTimer.mTime = 0;
    mPrevBoundHeight = 0.0f;
    mIsBoundSoundReady = true;
    mHasBounced = true;
}

void RupeeBase::enterCarry()
{

}

void RupeeBase::enterErase()
{
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mIsDead = true;
}

bool RupeeBase::usesGetDemo()
{
    RupeeKind kind = mKind;
    if (kind == cRupeeKind_Silver || kind == cRupeeKind_Gold) {
        RupeeMode mode = mMode;
        if (mode == cRupeeMode_Placed) {
            if ((u16)mArgs[0] != 0) return false;
        } else if (mode != cRupeeMode_Ku) {
            return false;
        }
        return true;
    }
    return false;
}

void RupeeBase::executeFloorBreak()
{
    f32 y;
    f32 velocityY = mVelocity.y - 0.03f;
    mVelocity.y = velocityY;
    f32 x2 = mPosition.y;
    f32 x3 = mStartPosition.y;
    if (velocityY <= -0.3f) velocityY = -0.3f;
    mVelocity.y = velocityY;
    if (x2 <= x3) {
        if (velocityY < 0.0f) mCollisionKind = 0;
        if (getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
            mStateMachine.change(cState_Shrink);
            return;
        }
    }
    if (isOnGround()) {
        y = mVelocity.y;
        if (0.0f > y) {
            mVelocity.y = -y;
            mVelocity.setMul(mVelocity, 0.5f);
            s32 bounceNum = (u8)(mBounceNum + 1);
            mBounceNum = bounceNum;
            if ((u32)bounceNum <= 2) return;
            goto L33;
        }
    }
    if (!touchesLava()) return;
    mCollisionKind = 2;
L33:;
    mStateMachine.change(cState_Stop);
}

void RupeeBase::enterShrink()
{
    mShadow->setVisible(false);
    s32 hasEffects = mMode == cRupeeMode_HappyLake ? 0 : 1;
    mFallMotion.mHasSound = hasEffects;
    mFallMotion.mPlaysValley = hasEffects;
    mFallMotion.startFall();
}

void RupeeBase::executeWaterFloat()
{

}

// Called through mGetDemoDelegate.
void RupeeBase::onGetDemoEnd()
{
    if (mFlagNums[0] != 0) setFlag(0, true);
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mStateMachine.change(cState_GetDemo);
}

void RupeeBase::enterGetDemo()
{

}

void RupeeBase::executeTreasureBox()
{
    updateRise();
}

void RupeeBase::executeRuralStadium()
{
    u8 stadiumStep = mStadiumStep;
    if (stadiumStep == 0) {
        f32 velocityY = mVelocity.y - 0.02f;
        mVelocity.y = velocityY;
        if (velocityY <= 0.0f) {
            mVelocity.y = 0.0f;
            mTimer.mDuration = 0x78;
            mTimer.mRate = 0.008333334f;
            mTimer.mTime = 0;
            mStadiumStep = 1;
        }
    } else if (stadiumStep == 1) {
        u32 time = mTimer.mTime;
        if (time < mTimer.mDuration) {
            mTimer.mTime = (s32)time + 1;
        } else {
            mIsDead = true;
        }
    }
}

void RupeeBase::onEventCalc(Event* event)
{
    if (mNeedsGetDemo) {
        bool isStarted = sPlayerMgr->startGetDemo((GetItem)(mKind == cRupeeKind_Silver ? 0x2E : 0x2D), (ObjPendantDelegate*)&mGetDemoDelegate);
        if (isStarted) mNeedsGetDemo = false;
    }
}

bool RupeeBase::onPlayerTouch(s32 hitKind)
{
    s32 effect[3];
    RupeeMode mode = mMode;
    if (mode != cRupeeMode_TreasureBox && mode != cRupeeMode_RuralStadium) {
        RupeeKind kind = mKind;
        if ((kind != cRupeeKind_Silver && kind != cRupeeKind_Gold) || mode != cRupeeMode_Placed || hitKind != 5) {
            RupeeKind v = kind;
            s32 v2 = 4;
            if (v != v2) {
                v = kind;
                v2 = 5;
            }
            if (v == v2) {
                if (mode == cRupeeMode_Placed) {
                    if ((u16)mArgs[0] != 0) goto L1A;
                } else if (mode != cRupeeMode_Ku) {
                    goto L1A;
                }
                if ((u8)mStateMachine.mState == cState_GetDemo) return false;
                mNeedsGetDemo = true;
                return false;
            }
        L1A:;
            if (sPlayerMgr->addRupees(mRupeeNum) != 0) {
                sSoundMgr->playSystemSE("SE_PL_RUPEE_GET", NULL);
                ((ActorParam*)&mParamProfile)->markRemoved();
                xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Get");
                mIsDead = true;
                return true;
            }
        }
    }
    return false;
}

void RupeeBase::executeKu()
{
    if (!mHasLanded) {
        u32 time = mTimer.mTime;
        u32 duration = mTimer.mDuration;
        if (time >= duration) {
            mHasLanded = true;
            playSE(sead::SafeString("SE_Rupee_BOUND_KU"), NULL);
            return;
        }
        mTimer.mTime = (s32)time + 1;
        s32 framesLeft = duration - ((s32)time + 1);
        s32 v2 = framesLeft <= 1 ? 1 : framesLeft;
        f32 x = 1.0f;
        if (framesLeft <= 1) framesLeft = 1;
        f32 x2 = mTargetPosition.x;
        u32 v3 = duration;
        s32 v4 = 0;
        if ((s32)v3 != v4) {
            v3 = (s32)time + 1;
            v4 = 0;
        }
        f32 x3 = mPosition.x;
        mPosition.x = x3 + (x2 - x3) * (x / (f32)v2);
        f32 z = mPosition.z;
        mPosition.z = z + (mTargetPosition.z - z) * (x / (f32)framesLeft);
        f32 x4 = (s32)v3 == v4 ? 0.0f : (duration <= (s32)time + 1 ? x : (f32)(u32)((s32)time + 1) * mTimer.mRate);
        u32 v5 = duration;
        s32 v6 = 0;
        if ((s32)v5 != v6) {
            v5 = (s32)time + 1;
            v6 = 0;
            if ((s32)v5 != v6) {
                v5 = duration;
                v6 = (s32)time + 1;
                goto L37;
            }
        }
        x = 0.0f;
    L37:;
        s32 flightAngle = toInt(x4 * 2147483648.0f);
        f32* p = &sSinCosTable[((u32)flightAngle >> 0x18) * 4];
        f32 flightY = mFlightStartY + (*p + p[1] * ((f32)(u32)(flightAngle & 0xFFFFFF) * 5.9604645e-8f)) * 10.0f;
        if (v5 > (u32)v6) x = (f32)(u32)((s32)time + 1) * mTimer.mRate;
        mPosition.y = flightY - mFlightDrop * x;
    }
}

void RupeeBase::calc()
{
    sead::Vector3f vector;
    s32 b20[1];
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    LightTransition* transition = sLightMgr->mTransition;
    if (transition) {
        DarkLightFollower* darkLights = transition->mDarkLights;
        if (darkLights && darkLights->mEntryNum != 0) {
            mIsInDark = !isLit();
            u32* constantColor = mModel->getConstantColor(0, 5);
            field<s32>(b20, 0x0) = *constantColor;
            u8 alpha = field<u8>(b20, 0x3);
            if (!mIsInDark) {
                if (alpha == 0xFF) goto L4D;
                field<u8>(b20, 0x3) = alpha >= 0xEF ? 0xFF : alpha + 16;
            } else {
                if (alpha == 0) goto L4D;
                if (alpha > 16) {
                    field<u8>(b20, 0x3) = alpha - 16;
                } else {
                    field<u8>(b20, 0x3) = 0;
                }
            }
            mModel->setConstantColor(0, 5, (u32*)b20);
        }
    }
L4D:;
    mPosition.setAdd(mPosition, mVelocity);
    if ((u8)mStateMachine.mState != cState_Bound || mWaitTimer.mTime < mWaitTimer.mDuration) mPosition.setAdd(mPosition, mGroundVelocity);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    updateItem();
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    vector.x = mPosition.x;
    vector.y = y;
    vector.z = z;
    vector.y = y + mBoundHeight;
    updateModel(mAngle, &vector);
}

void RupeeBase::onPullStart()
{
    mStateMachine.change(cState_Carry);
}

void RupeeBase::executeBlow()
{
    f32 velocityY = mVelocity.y - 0.03f;
    mVelocity.y = velocityY;
    if (velocityY <= 0.0f) mStateMachine.change(cState_Fall);
    if (mTouchesGround) {
        mVelocity.y = 0.0f;
        mStateMachine.change(cState_Fall);
    }
}

void RupeeBase::executeFall()
{
    u32 time = mWaitTimer.mTime;
    if (time >= mWaitTimer.mDuration) {
        if (mPosition.y <= mStartPosition.y && getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
            mStateMachine.change(cState_Shrink);
            return;
        }
        if (!touchesWater()) {
            if (touchesLava()) {
                mCollisionKind = 2;
            } else {
                if (!isOnGround() || (u8)mStateMachine.mState == cState_Shrink) return;
                if (!mHasBounced) {
                    mStateMachine.change(cState_Bound);
                    return;
                }
            }
        } else if (isInWater()) {
            mStateMachine.change(cState_WaterFloat);
            return;
        }
        mStateMachine.change(cState_Stop);
        return;
    }
    mWaitTimer.mTime = (s32)time + 1;
}

void RupeeBase::executeRock()
{
    f32 y;
    f32 velocityY = mVelocity.y - 0.03f;
    mVelocity.y = velocityY;
    if (velocityY <= -0.3f) velocityY = -0.3f;
    mVelocity.y = velocityY;
    mPosition.setAdd(mPosition, mVelocity);
    if (mPosition.y <= mStartPosition.y && getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        mStateMachine.change(cState_Shrink);
        return;
    }
    if (isOnGround()) {
        y = mVelocity.y;
        if (0.0f > y) {
            mVelocity.y = -y;
            mVelocity.setMul(mVelocity, 0.5f);
            playBoundSound();
            s32 bounceNum = (u8)(mBounceNum + 1);
            mBounceNum = bounceNum;
            if ((u32)bounceNum > 2) mStateMachine.change(cState_Stop);
        }
    }
}

void RupeeBase::executeStop()
{
    sead::Vector3f* itemStopVelocity = getItemStopVelocity();
    f32 x = itemStopVelocity->x;
    f32 y = itemStopVelocity->y;
    mVelocity.z = itemStopVelocity->z;
    mVelocity.x = x;
    mVelocity.y = y;
    u32 time = mWaitTimer.mTime;
    if (mWaitTimer.mDuration > time) {
        mWaitTimer.mTime = (s32)time + 1;
    } else if (isOnGround() || mMode == cRupeeMode_Placed) {
        if (touchesValley()) mStateMachine.change(cState_Shrink);
    } else {
        mStateMachine.change(cState_Fall);
    }
}

void RupeeBase::executeTree()
{
    f32 y;
    f32 velocityY = mVelocity.y - 0.03f;
    mVelocity.y = velocityY;
    if (velocityY <= -0.3f) velocityY = -0.3f;
    mVelocity.y = velocityY;
    if (velocityY < 0.0f) mCollisionMask = 0xFF;
    mPosition.setAdd(mPosition, mVelocity);
    if (mPosition.y <= mStartPosition.y && getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        mStateMachine.change(cState_Shrink);
        return;
    }
    if (isOnGround()) {
        y = mVelocity.y;
        if (0.0f > y) {
            mVelocity.y = -y;
            mVelocity.setMul(mVelocity, 0.5f);
            playBoundSound();
            s32 bounceNum = (u8)(mBounceNum + 1);
            mBounceNum = bounceNum;
            if ((u32)bounceNum > 2) mStateMachine.change(cState_Stop);
        }
    }
}

RupeeBase::RupeeBase(ActorParam* param)
    : PickupItem(param)
{
    s32 b1050[1];
    sead::Vector3f vector;
    f32 z;
    mStateMachine.mOwner = NULL;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    unk504 = 0.0f;
    mBoundHeight = 0.0f;
    mPrevBoundHeight = 0.0f;
    mRupeeNum = 1;
    mMode = cRupeeMode_Placed;
    mKind = cRupeeKind_Green;
    mBounceNum = 0;
    mAnimator = NULL;
    s32 v = data_006A27E4;
    s32 v2 = data_006A27E8;
    mGetDemoDelegate.mOwner = this;
    mGetDemoDelegate.mFunction[0] = v;
    mGetDemoDelegate.mFunction[1] = v2;
    mNeedsGetDemo = false;
    mIsBoundSoundReady = false;
    mStadiumStep = 0;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mTargetPosition.z = sead::Vector3f::zero.z;
    mTargetPosition.x = x;
    mTargetPosition.y = y;
    mHasLanded = false;
    mFlightStartY = 0.0f;
    mFlightDrop = 0.0f;
    mWaitTimer.mTime = 0;
    mWaitTimer.mDuration = 0;
    mWaitTimer.mRate = 1.0f;
    mHasBounced = false;
    mIsInDark = false;
    unk556 = 0;
    mShadow = createShadow(0);
    mModel = createModel(1, 0, 0, true, 0, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0x12;
    mStateMachine.initialize(this, 18);
    mStateMachine.registerState(cState_Bound, "cState_Bound", &RupeeBase::enterBound, &RupeeBase::executeBound, NULL);
    mStateMachine.registerState(cState_Blow, "cState_Blow", &RupeeBase::enterBlow, &RupeeBase::executeBlow, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &RupeeBase::enterFall, &RupeeBase::executeFall, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &RupeeBase::enterStop, &RupeeBase::executeStop, NULL);
    mStateMachine.registerState(cState_Carry, "cState_Carry", &RupeeBase::enterCarry, &RupeeBase::executeCarry, NULL);
    mStateMachine.registerState(cState_WaterFloat, "cState_WaterFloat", &RupeeBase::enterWaterFloat, &RupeeBase::executeWaterFloat, NULL);
    mStateMachine.registerState(cState_Shrink, "cState_Shrink", &RupeeBase::enterShrink, &RupeeBase::executeShrink, NULL);
    mStateMachine.registerState(cState_Rock, "cState_Rock", &RupeeBase::enterRock, &RupeeBase::executeRock, NULL);
    mStateMachine.registerState(cState_GetDemo, "cState_GetDemo", &RupeeBase::enterGetDemo, &RupeeBase::executeGetDemo, NULL);
    mStateMachine.registerState(cState_TreasureBox, "cState_TreasureBox", &RupeeBase::enterTreasureBox, &RupeeBase::executeTreasureBox, NULL);
    mStateMachine.registerState(cState_RuralStadium, "cState_RuralStadium", &RupeeBase::enterRuralStadium, &RupeeBase::executeRuralStadium, NULL);
    mStateMachine.registerState(cState_FloorBreak, "cState_FloorBreak", &RupeeBase::enterFloorBreak, &RupeeBase::executeFloorBreak, NULL);
    mStateMachine.registerState(cState_RuralColosseum, "cState_RuralColosseum", &RupeeBase::enterRuralColosseum, &RupeeBase::executeRuralColosseum, NULL);
    mStateMachine.registerState(cState_Ku, "cState_Ku", &RupeeBase::enterKu, &RupeeBase::executeKu, NULL);
    mStateMachine.registerState(cState_HappyLake, "cState_HappyLake", &RupeeBase::enterHappyLake, &RupeeBase::executeHappyLake, NULL);
    mStateMachine.registerState(cState_Tree, "cState_Tree", &RupeeBase::enterTree, &RupeeBase::executeTree, NULL);
    mStateMachine.registerState(cState_RupeeFountain, "cState_RupeeFountain", &RupeeBase::enterRupeeFountain, &RupeeBase::executeRupeeFountain, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &RupeeBase::enterErase, &RupeeBase::executeErase, NULL);
    if (!isFlagOn(0)) {
        if (mSerial >= 0) {
            mMode = cRupeeMode_Placed;
        } else {
            s32 mode = (u8)(u16)param->mArgs[0];
            mMode = (RupeeMode)mode;
            switch (mode) {
            case 0: case 10:
                break;
            case 1:
                mStateMachine.change(cState_Blow);
                goto L2A8;
            case 2:
                mStateMachine.change(cState_Rock);
                goto L2A8;
            case 3:
                mStateMachine.change(cState_TreasureBox);
                goto L2A8;
            case 4:
                mStateMachine.change(cState_FloorBreak);
                goto L2A8;
            case 5:
                mStateMachine.change(cState_RuralStadium);
                goto L2A8;
            case 6:
                mStateMachine.change(cState_RuralColosseum);
                goto L2A8;
            case 7:
                mFlags |= 2;
                mStateMachine.change(cState_Ku);
                goto L2A8;
            case 8:
                mStateMachine.change(cState_HappyLake);
                goto L2A8;
            case 9:
                mStateMachine.change(cState_Tree);
                goto L2A8;
            case 11:
                mStateMachine.change(cState_RupeeFountain);
                goto L2A8;
            default:
                goto L2A8;
            }
        }
        mStateMachine.change(cState_Stop);
    } else {
        mStateMachine.change(cState_Erase);
    }
L2A8:;
    f32 y2 = mPosition.y;
    z = mPosition.z;
    vector.x = mPosition.x;
    vector.y = y2;
    vector.z = z;
    vector.y = y2 + mBoundHeight;
    updateModel(mAngle, &vector);
    LightTransition* transition = sLightMgr->mTransition;
    if (transition) {
        DarkLightFollower* darkLights = transition->mDarkLights;
        if (darkLights && darkLights->mEntryNum != 0) {
            u32* constantColor = mModel->getConstantColor(0, 5);
            field<s32>(b1050, 0x0) = *constantColor;
            if (!isLit()) {
                mIsInDark = true;
                field<u8>(b1050, 0x3) = 0;
            } else {
                mIsInDark = false;
                field<u8>(b1050, 0x3) = 0xFF;
            }
            mModel->setConstantColor(0, 5, (u32*)b1050);
        }
    }
}
