#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBubble.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionShape.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyBubble::executeEvent()
{
    if (!sEventMgr->mCurrent) {
        mTimer = 0;
    } else {
        mKeepsCameraFocus = true;
        if (!mIsCameraFocused) return;
        u32 timer = mTimer;
        if ((s32)timer != 0) {
            mTimer = (s32)timer - 1;
            return;
        }
    }
    mStateMachine.change(cState_Revival);
}

void EnemyBubble::executeEscape()
{
    s32 landEffect[2];
    f32 x;
    xlink::UserInstanceELink* effectUser;
    chaseRate(&mModelAngle, mAngle, 0x2D82D82, 0x7FFFFFFF, 0.1f);
    s32 hopWaitFrames = mHopWaitFrames;
    if (hopWaitFrames != 0) {
        mHopWaitFrames = hopWaitFrames - 1;
    } else {
        mHopTime += 1.0f;
        s32 isHopEnd = updateHopHeight();
        s32 hopTime = bits(mHopTime);
        if (hopTime == 0x41900000 || hopTime == 0x41E00000) mHopSpeed *= 0.5f;
        if (isHopEnd == 0) {
            if (mHasBounced) {
                s32 bounceAngle = mBounceAngle;
                mAngle = bounceAngle;
                mModelAngle = bounceAngle;
                mHasBounced = false;
            }
            if (hopTime != 0x41900000 && hopTime != 0x41E00000) goto L57;
        } else {
            mAngle = ((u32)(getAngleToPlayer() + (s32)(s32)0xC0000000) >> 0x1E << 0x1E) + (s32)(s32)0xE0000000;
        }
        ((xlink::HandleELink*)landEffect)->mEvent = NULL;
        if (tryFall(0, NULL, false, (s32)((xlink::HandleELink*)landEffect)->mEvent)) {
            mStateMachine.change(cState_Reaction);
            return;
        }
        effectUser = mEventPlayer.mEffects;
        if (effectUser) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)landEffect), effectUser, "Land");
        if (bits(mHopTime) == 0x41900000) playSE(sead::SafeString("SE_Bubble_LAND"), NULL);
    L57:;
        s32 angle = mAngle;
        f32* table = &sSinCosTable[((u32)angle >> 0x18) * 4];
        f32 hopSpeed = mHopSpeed;
        mPosition.x = mPosition.x + (*table + table[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * hopSpeed;
        mPosition.z = mPosition.z + (table[2] + table[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * hopSpeed;
        if (isHopEnd != 0) {
            s32 hopNum = (s32)mTimer + 1;
            mTimer = hopNum;
            if ((u32)hopNum >= 3) {
                mStateMachine.change(cState_Revival);
                return;
            }
            mHopWaitFrames = 0x1E;
            mHopSpeed = 0.2f;
        }
    }
}

void EnemyBubble::enterDie()
{
    die(-1);
}

void EnemyBubble::executeRevival()
{
    chaseRate(&mModelAngle, 0, 0x2D82D82, 0x7FFFFFFF, 0.3f);
    if (isAnimEnd()) {
        mStateMachine.change(cState_Move);
        return;
    }
    if (mIsCameraFocused) mKeepsCameraFocus = true;
    f32 x5 = getAnimFrame();
    f32 height = 0.5f;
    if (x5 > 67.0f) {
        if (x5 > 77.0f) {
            if (x5 <= 87.0f) height = EnemyBubble::getFallHeight(1.4f, 0.5f, x5, 77.0f, 87.0f);
        } else {
            height = EnemyBubble::getRiseHeight(1.4f, 0.5f, x5, 67.0f, 77.0f);
        }
    }
    mModelOffset.y = height;
}

void EnemyBubble::executeTornado()
{
    u32 timer = mTimer;
    if (timer >= 0x3C) {
        if (tryFall(0, NULL, false, 0)) {
            mStateMachine.change(cState_Reaction);
            return;
        }
        mStateMachine.change(cState_Fall);
        playSE(sead::SafeString("SE_Bubble_DOWN"), NULL);
        return;
    }
    mTimer = (s32)timer + 1;
    f32 time = mHopTime + 1.0f;
    f32 height = 0.5f;
    mHopTime = time;
    if (time > 30.0f) {
        if (time <= 60.0f) height = EnemyBubble::getFallHeight(8.0f, 0.5f, time, 30.0f, 60.0f);
    } else {
        height = EnemyBubble::getRiseHeight(8.0f, 0.5f, time, 0.0f, 30.0f);
    }
    mModelOffset.y = height;
}

void EnemyBubble::executeFall()
{
    if (!isAnimEnd()) {
        updateFallHeight();
        return;
    }
    u32 timer = mTimer;
    if (timer < 0x1E) {
        mTimer = (s32)timer + 1;
    } else {
        mStateMachine.change(cState_Escape);
    }
}

void EnemyBubble::updateFallHeight()
{
    f32 phaseStart = 11.0f;
    f32 frame = getAnimFrame() + phaseStart;
    f32 height = 0.5f;
    if (frame > 11.0f) {
        f32 phaseTop = 19.0f;
        f32 top = 1.3f;
        if (frame > 19.0f) {
            phaseStart = 26.0f;
            if (frame > 26.0f) {
                phaseTop = 31.0f;
                top = 1.1f;
                if (frame <= 31.0f) goto L35;
                phaseStart = 37.0f;
                if (frame > 37.0f) {
                    phaseTop = 40.0f;
                    top = 0.9f;
                    if (frame <= 40.0f) goto L35;
                    if (frame > 43.0f) goto L45;
                    height = EnemyBubble::getFallHeight(top, 0.5f, frame, phaseTop, 43.0f);
                    goto L45;
                }
            }
            height = EnemyBubble::getFallHeight(top, 0.5f, frame, phaseTop, phaseStart);
            goto L45;
        }
    L35:;
        height = EnemyBubble::getRiseHeight(top, 0.5f, frame, phaseStart, phaseTop);
    } else {
        height = EnemyBubble::getFallHeight(1.4f, 0.5f, frame, 0.0f, phaseStart);
    }
L45:;
    mModelOffset.y = height;
}

void EnemyBubble::enterFall()
{
    playAnim(2, -1, 0);
    mTimer = 0;
}

void EnemyBubble::enterMove()
{
    playAnim(0, -1, 0);
    changeHitAttr(mBurningHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x20000;
    mModelAngle = 0;
    mModelOffset.y = 0.5f;
}

void EnemyBubble::executeReaction()
{
    chaseRate(&mModelAngle, mAngle, 0x2D82D82, 0x7FFFFFFF, 0.3f);
    if ((u8)mReaction->mStateMachine.mState == cState_Move) {
        mStateMachine.change(mLife <= 0 ? 7 : 3);
        return;
    }
    f32 y = mModelOffset.y;
    if (bits(y) != 0x3F000000) {
        f32 height = 0.5f;
        f32 heightDiff = height - y;
        if (heightDiff > 1.0f) {
            height = y + 1.0f;
        } else if (heightDiff < -1.0f) {
            height = y - 1.0f;
        }
        mModelOffset.y = height;
    }
}

f32 EnemyBubble::getFallHeight(f32 top, f32 bottom, f32 time, f32 startTime, f32 endTime)
{
    s32 angle = toInt((time - startTime) / (endTime - startTime) * 1073741824.0f);
    f32* table = &sSinCosTable[((u32)angle >> 0x18) * 4 + 2];
    return bottom + (top - bottom) * (*table + table[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f));
}

f32 EnemyBubble::getRiseHeight(f32 top, f32 bottom, f32 time, f32 startTime, f32 endTime)
{
    s32 angle = toInt((time - startTime) / (endTime - startTime) * 1073741824.0f);
    f32* table = &sSinCosTable[((u32)angle >> 0x18) * 4];
    return bottom + (top - bottom) * (*table + table[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f));
}

void EnemyBubble::enterEvent()
{
    playAnim(2, 0, 0);
    setAnimFrame(getAnimFrameMax());
    mIsCameraFocused = false;
    s32 order = mArgs[2] - 1;
    mTimer = order * 0xA;
    mModelOffset.y = 0.5f;
}

// One big hop and two small ones; true once they are over.
bool EnemyBubble::updateHopHeight()
{
    f32 hopTime = mHopTime;
    f32 height = 0.5f;
    s32 isEnd = 0;
    if (hopTime > 9.0f) {
        f32 x = 18.0f;
        if (hopTime > 18.0f) {
            f32 x2 = 23.0f;
            if (hopTime > 23.0f) {
                x = 28.0f;
                if (hopTime <= 28.0f) {
                    height = EnemyBubble::getFallHeight(1.0f, 0.5f, hopTime, x2, x);
                    goto L4B;
                }
                x2 = 33.0f;
                if (hopTime > 33.0f) {
                    if (hopTime <= 38.0f) {
                        height = EnemyBubble::getFallHeight(1.0f, 0.5f, hopTime, x2, 38.0f);
                        goto L4B;
                    }
                    isEnd = 1;
                    mHopTime = 0.0f;
                    goto L4B;
                }
            }
            height = EnemyBubble::getRiseHeight(1.0f, 0.5f, hopTime, x, x2);
        } else {
            height = EnemyBubble::getFallHeight(2.0f, 0.5f, hopTime, 9.0f, x);
        }
    } else {
        height = EnemyBubble::getRiseHeight(2.0f, 0.5f, hopTime, 0.0f, 9.0f);
    }
L4B:;
    mModelOffset.y = height;
    return isEnd;
}
