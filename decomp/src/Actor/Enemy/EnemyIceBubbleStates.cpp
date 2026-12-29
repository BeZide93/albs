#include "Actor/Enemy/EnemyIceBubbleStates.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyIceBubble.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionShape.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyIceBubble::executeEscape()
{
    s32 effect[2];
    f32 x;
    xlink::UserInstanceELink* effectUser;
    chaseRate(&mModelAngle, mAngle, 0x2D82D82, 0x7FFFFFFF, 0.1f);
    u8 waitTimer = mWaitTimer;
    if (waitTimer != 0) {
        mWaitTimer = waitTimer - 1;
    } else {
        mBounceFrame += 1.0f;
        s32 isBounceOver = updateEscapeBounce();
        s32 bounceFrame = bits(mBounceFrame);
        if (bounceFrame == 0x41900000 || bounceFrame == 0x41E00000) mBounceSpeed *= 0.5f;
        if (isBounceOver == 0) {
            if (mIsReflected) {
                s32 reflectAngle = mReflectAngle;
                mAngle = reflectAngle;
                mModelAngle = reflectAngle;
                mIsReflected = false;
            }
            if (bounceFrame != 0x41900000 && bounceFrame != 0x41E00000) goto L59;
        } else {
            mAngle = ((u32)(getAngleToPlayer() + (s32)(s32)0xC0000000) >> 0x1E << 0x1E) + (s32)(s32)0xE0000000;
        }
        ((xlink::HandleELink*)effect)->mEvent = NULL;
        if (tryFall(0, NULL, false, (s32)((xlink::HandleELink*)effect)->mEvent)) {
            mStateMachine.change(cState_Reaction);
            return;
        }
        effectUser = mEventPlayer.mEffects;
        if (effectUser) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effectUser, "Land");
        if (bits(mBounceFrame) == 0x41900000) playSE(sead::SafeString("SE_Bubble_LAND"), NULL);
    L59:;
        s32 angle = mAngle;
        f32* sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
        f32 bounceSpeed = mBounceSpeed;
        mPosition.x = mPosition.x + (*sinCos + sinCos[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * bounceSpeed;
        mPosition.z = mPosition.z + (sinCos[2] + sinCos[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * bounceSpeed;
        if (isBounceOver != 0) {
            s32 newCounter = (u8)(mCounter + 1);
            mCounter = newCounter;
            if ((u32)newCounter >= 3) {
                mStateMachine.change(cState_Revival);
                return;
            }
            mWaitTimer = 0x1E;
            mBounceSpeed = 0.2f;
        }
    }
}

void EnemyIceBubble::enterDie()
{
    die(-1);
}

void EnemyIceBubble::executeRevival()
{
    chaseRate(&mModelAngle, 0, 0x2D82D82, 0x7FFFFFFF, 0.3f);
    if (isAnimEnd()) {
        mStateMachine.change(cState_Move);
        return;
    }
    f32 x5 = getAnimFrame();
    f32 height = 0.5f;
    if (x5 > 67.0f) {
        if (x5 > 77.0f) {
            if (x5 <= 87.0f) height = getFallingHeight(1.4f, 0.5f, x5, 77.0f, 87.0f);
        } else {
            height = getRisingHeight(1.4f, 0.5f, x5, 67.0f, 77.0f);
        }
    }
    mModelOffset.y = height;
}

void EnemyIceBubble::executeTornado()
{
    u8 counter = mCounter;
    if (counter >= 0x3C) {
        if (tryFall(0, NULL, false, 0)) {
            mStateMachine.change(cState_Reaction);
            return;
        }
        mStateMachine.change(cState_Fall);
        playSE(sead::SafeString("SE_Bubble_DOWN"), NULL);
        return;
    }
    mCounter = counter + 1;
    f32 newFrame = mBounceFrame + 1.0f;
    f32 height = 0.5f;
    mBounceFrame = newFrame;
    if (newFrame > 30.0f) {
        if (newFrame <= 60.0f) height = getFallingHeight(8.0f, 0.5f, newFrame, 30.0f, 60.0f);
    } else {
        height = getRisingHeight(8.0f, 0.5f, newFrame, 0.0f, 30.0f);
    }
    mModelOffset.y = height;
}

void EnemyIceBubble::executeFall()
{
    if (!isAnimEnd()) {
        updateFallBounce();
        return;
    }
    u8 counter = mCounter;
    if (counter < 0x1E) {
        mCounter = counter + 1;
    } else {
        mStateMachine.change(cState_Escape);
    }
}

void EnemyIceBubble::updateFallBounce()
{
    f32 x = 11.0f;
    f32 frame = getAnimFrame() + x;
    f32 height = 0.5f;
    if (frame > 11.0f) {
        f32 x3 = 19.0f;
        f32 top = 1.3f;
        if (frame > 19.0f) {
            x = 26.0f;
            if (frame > 26.0f) {
                x3 = 31.0f;
                top = 1.1f;
                if (frame <= 31.0f) goto L35;
                x = 37.0f;
                if (frame > 37.0f) {
                    x3 = 40.0f;
                    top = 0.9f;
                    if (frame <= 40.0f) goto L35;
                    if (frame > 43.0f) goto L45;
                    height = getFallingHeight(top, 0.5f, frame, x3, 43.0f);
                    goto L45;
                }
            }
            height = getFallingHeight(top, 0.5f, frame, x3, x);
            goto L45;
        }
    L35:;
        height = getRisingHeight(top, 0.5f, frame, x, x3);
    } else {
        height = getFallingHeight(1.4f, 0.5f, frame, 0.0f, x);
    }
L45:;
    mModelOffset.y = height;
}

void EnemyIceBubble::enterFall()
{
    playAnim(2, -1, 0);
    mCounter = 0;
}

void EnemyIceBubble::enterMove()
{
    playAnim(0, -1, 0);
    changeHitAttr(mBurningHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x20000;
    mModelAngle = 0;
    mModelOffset.y = 0.5f;
}

void EnemyIceBubble::executeReaction()
{
    chaseRate(&mModelAngle, mAngle, 0x2D82D82, 0x7FFFFFFF, 0.3f);
    if ((u8)mReaction->mStateMachine.mState == cState_Move) {
        mStateMachine.change(mLife <= 0 ? 6 : 3);
        return;
    }
    f32 y = mModelOffset.y;
    if (bits(y) != 0x3F000000) {
        f32 newOffsetY = 0.5f;
        f32 offsetLeft = newOffsetY - y;
        if (offsetLeft > 1.0f) {
            newOffsetY = y + 1.0f;
        } else if (offsetLeft < -1.0f) {
            newOffsetY = y - 1.0f;
        }
        mModelOffset.y = newOffsetY;
    }
}

f32 getFallingHeight(f32 top, f32 bottom, f32 frame, f32 startFrame, f32 endFrame)
{
    s32 angle = toInt((frame - startFrame) / (endFrame - startFrame) * 1073741824.0f);
    f32* cosine = &sSinCosTable[((u32)angle >> 0x18) * 4 + 2];
    return bottom + (top - bottom) * (*cosine + cosine[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f));
}

f32 getRisingHeight(f32 top, f32 bottom, f32 frame, f32 startFrame, f32 endFrame)
{
    s32 angle = toInt((frame - startFrame) / (endFrame - startFrame) * 1073741824.0f);
    f32* sine = &sSinCosTable[((u32)angle >> 0x18) * 4];
    return bottom + (top - bottom) * (*sine + sine[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f));
}

bool EnemyIceBubble::updateEscapeBounce()
{
    f32 bounceFrame = mBounceFrame;
    f32 height = 0.5f;
    s32 isOver = 0;
    if (bounceFrame > 9.0f) {
        f32 x = 18.0f;
        if (bounceFrame > 18.0f) {
            f32 x2 = 23.0f;
            if (bounceFrame > 23.0f) {
                x = 28.0f;
                if (bounceFrame <= 28.0f) {
                    height = getFallingHeight(1.0f, 0.5f, bounceFrame, x2, x);
                    goto L4B;
                }
                x2 = 33.0f;
                if (bounceFrame > 33.0f) {
                    if (bounceFrame <= 38.0f) {
                        height = getFallingHeight(1.0f, 0.5f, bounceFrame, x2, 38.0f);
                        goto L4B;
                    }
                    isOver = 1;
                    mBounceFrame = 0.0f;
                    goto L4B;
                }
            }
            height = getRisingHeight(1.0f, 0.5f, bounceFrame, x, x2);
        } else {
            height = getFallingHeight(2.0f, 0.5f, bounceFrame, 9.0f, x);
        }
    } else {
        height = getRisingHeight(2.0f, 0.5f, bounceFrame, 0.0f, 9.0f);
    }
L4B:;
    mModelOffset.y = height;
    return isOver;
}
