#include "Actor/Boss/EnemyBlackShueyesRecover.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BlackShueyesFormationState.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/EnemyBlackShueyesStates.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyBlackShueyes::executeRecoverMove()
{
    u8 step = mStep;
    if (step == 2) {
        if (isAnimEnd()) {
            mBodyScale = 1.3f;
            mPrevPosition = mTargetPosition;
            mPosition = mTargetPosition;
            mAngle = 0;
            mStep = 3;
            mEnemyFlags &= ~1;
            mParts.showModels(false);
            mTimer = 0;
            mEnemyFlags &= ~2;
            mParts.showShadows(false);
        }
    } else if (step == 3) {
        s32 frames = mTimer + 1;
        mTimer = frames;
        if ((u32)frames >= 5) {
            if (!mIsTransforming) {
                changeAnim(0x12, 0, 0);
            } else {
                changeAnim(0x13, 0, 0);
                playMaterialAnim(2, 0);
            }
            mEnemyFlags |= 1;
            mParts.showModels(true);
            mStep = 4;
        }
    } else if (isAnimEnd()) {
        mStateMachine.change(cState_RecoverIce);
    }
}

bool EnemyBlackShueyes::findEscapePoint()
{
    s32 angleDiff;
    sead::Vector3f point;
    s32 nextPoint;
    s32 prevPoint;
    s32 nearestPoint = -1;
    s32 angleMin = 0x40000000;
    f32 distanceSqMin = 100000000.0f;
    s32 ptrNum = mEscapeRail->mPoints.mPtrNum;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    s32 playerAngle = getAngleToPlayer();
    for (;;) {
        for (s32 i = 0; i < ptrNum; i++) {
            Rail* escapeRail = mEscapeRail;
            RailPoint** p = escapeRail->mPoints.ptrs();
            if (p && (u32)escapeRail->mPoints.mPtrNum > (u32)i) {
                RailPoint* p2 = p[i];
                if (p2) {
                    f32 pointX = p2->mPosition.x;
                    f32 pointZ = p2->mPosition.z;
                    point.y = p2->mPosition.y;
                    point.x = pointX;
                    point.z = pointZ;
                    angleDiff = playerAngle - getAngleTo(&mPosition, &point, mAngle);
                    s32 absAngleDiff = absAngle(&angleDiff);
                    if ((u32)angleMin <= (u32)absAngleDiff) {
                        f32 distanceX = point.x - mPosition.x;
                        f32 distanceZ = point.z - mPosition.z;
                        f32 distanceSq = distanceX * distanceX + distanceZ * distanceZ;
                        if (distanceSq < distanceSqMin) {
                            distanceSqMin = distanceSq;
                            nearestPoint = i;
                        }
                    }
                }
            }
        }
        angleMin >>= 1;
        if (nearestPoint >= 0) break;
        if (angleMin < 0x71C71C7) return false;
    }
    Rail* escapeRail2 = mEscapeRail;
    RailPoint** p3 = escapeRail2->mPoints.ptrs();
    if (p3) p3 = (u32)escapeRail2->mPoints.mPtrNum > (u32)nearestPoint ? (RailPoint**)p3[nearestPoint] : NULL;
    f32 targetX = flt((s32)p3[6]);
    f32 targetZ = flt((s32)p3[8]);
    f32 targetY = flt((s32)p3[7]);
    f32 targetDistanceX = targetX - mPosition.x;
    f32 targetDistanceZ = targetZ - mPosition.z;
    if (__builtin_sqrtf(targetDistanceX * targetDistanceX + targetDistanceZ * targetDistanceZ) >= 2.0f) {
        mTargetPosition.x = targetX;
        mTargetPosition.y = targetY;
        mTargetPosition.z = targetZ;
    } else {
        f32 nextDistanceSq = -1.0f;
        f32 prevDistanceSq = nextDistanceSq;
        if (!p3[37]) {
            nextPoint = 0;
        } else {
            nextPoint = bits(p3[39]->mScale.x);
            if (nextPoint != 0) {
                f32 x11 = field<f32>(nextPoint, 0x18) - playerPosition->x;
                f32 x12 = field<f32>(nextPoint, 0x20) - playerPosition->z;
                nextDistanceSq = x11 * x11 + x12 * x12;
            }
        }
        if (!p3[40]) {
            prevPoint = 0;
        } else {
            prevPoint = bits(p3[42]->mScale.x);
            if (prevPoint != 0) {
                f32 x14 = field<f32>(prevPoint, 0x18) - playerPosition->x;
                f32 x15 = field<f32>(prevPoint, 0x20) - playerPosition->z;
                prevDistanceSq = x14 * x14 + x15 * x15;
            }
        }
        if (!(nextDistanceSq >= prevDistanceSq)) {
            f32 x16 = field<f32>(prevPoint, 0x18);
            f32 x17 = field<f32>(prevPoint, 0x1C);
            mTargetPosition.z = field<f32>(prevPoint, 0x20);
            mTargetPosition.x = x16;
            mTargetPosition.y = x17;
        } else {
            f32 x18 = field<f32>(nextPoint, 0x18);
            f32 x19 = field<f32>(nextPoint, 0x1C);
            mTargetPosition.z = field<f32>(nextPoint, 0x20);
            mTargetPosition.x = x18;
            mTargetPosition.y = x19;
        }
    }
    return true;
}

bool EnemyBlackShueyes::updateRecoverIce()
{
    f32 shadowScale;
    u8 step = mStep;
    if (step == 5) {
        s32 timer = mTimer;
        if (timer != 0) {
            mTimer = timer - 1;
        } else {
            mStep = 6;
        }
    } else {
        s32 sBlackShueyesRecoverSpinAcceleration2 = sBlackShueyesRecoverSpinAcceleration;
        if (step == 6) {
            s32 newSpinSpeed = mSpinSpeed + sBlackShueyesRecoverSpinAcceleration2;
            mSpinSpeed = newSpinSpeed;
            s32 sBlackShueyesRecoverSpinMax2 = sBlackShueyesRecoverSpinMax;
            if ((u32)newSpinSpeed >= (u32)sBlackShueyesRecoverSpinMax2) {
                mStep = 7;
                mSpinSpeed = sBlackShueyesRecoverSpinMax2;
                mTimer = 0x78;
            }
        } else {
            if (step != 7) {
                if (step != 8) return false;
                s32 spinSpeed = mSpinSpeed;
                if (spinSpeed >= sBlackShueyesTurnStep << 1) {
                    mSpinSpeed = spinSpeed - sBlackShueyesRecoverSpinAcceleration2;
                    mAngle = mAngle + (spinSpeed - sBlackShueyesRecoverSpinAcceleration2);
                    return false;
                }
                s32 angle = mAngle;
                s32 turnStep = toUInt(flt(__aeabi_l2f(join(-angle, 1 - ((0 >= (u32)angle) ^ 1)))) * 0.25f);
                if ((u32)turnStep < (u32)spinSpeed) spinSpeed = (u32)sBlackShueyesRecoverSpinAcceleration2 >= (u32)turnStep ? sBlackShueyesRecoverSpinAcceleration2 : turnStep;
                mAngle = angle + spinSpeed;
                if ((u32)(angle + spinSpeed) > (u32)angle) return false;
                mSpinSpeed = 0;
                mAngle = 0;
                changeAnim(5, 16, 0);
                return true;
            }
            s32 framesLeft = mTimer - 1;
            mTimer = framesLeft;
            if (framesLeft == 0x5A) {
                mBoxModel->setScale(0.65f);
                ActorModel* shadowModel = mShadowModel;
                if (shadowModel) shadowModel->setScale(0.65f);
                mBoxShadowScale = 0.9f;
                playMaterialAnim(3, 0);
            } else {
                if (framesLeft == 0x3C) {
                    mBoxModel->setScale(0.97499996f);
                    ActorModel* shadowModel2 = mShadowModel;
                    if (shadowModel2) shadowModel2->setScale(0.97499996f);
                    shadowScale = 1.3499999f;
                } else {
                    if (framesLeft != 0x1E) {
                        if (framesLeft != 0) goto L26;
                        mStep = 8;
                        changeAnim(0xB, 16, 0);
                        goto L26;
                    }
                    mBoxModel->setScale(1.3f);
                    ActorModel* shadowModel3 = mShadowModel;
                    if (shadowModel3) shadowModel3->setScale(1.3f);
                    shadowScale = 1.8f;
                }
                mBoxShadowScale = shadowScale;
            }
        }
    L26:;
        mAngle = mSpinSpeed + mAngle;
    }
    return false;
}

void EnemyBlackShueyes::executeBodyAttackEd()
{
    playSE2(sead::SafeString("SE_BlackShueyes_BODY_ATTACK"), NULL);
    BlackShueyesFormationState state = mMainBalls.mFormation.mState;
    BlackShueyesFormationState v3 = state;
    s32 v4 = 9;
    if (v3 != v4) {
        v3 = state;
        v4 = 0xA;
    }
    if (v3 != v4) {
        BlackShueyesFormationState state2 = mSubBalls.mFormation.mState;
        if (state2 != cBlackShueyesFormationState_LineUp && state2 != cBlackShueyesFormationState_Line) goto L26;
    }
    if (mMainBalls.mShotBallNum == 0 && mSubBalls.mShotBallNum == 0) {
        mMainBalls.mFormation.changeState(cBlackShueyesFormationState_BackToRing, mMainBalls.mOwner);
        mSubBalls.mFormation.changeState(cBlackShueyesFormationState_BackToRing, mSubBalls.mOwner);
    }
L26:;
    s32* shotBallNum = (s32*)getAnim();
    s32 hasArrived = 1;
    if ((u32)(s32)shotBallNum == (u32)0xC) {
        if (!mIsSpinInterrupted) {
            shotBallNum = &mSpinSpeed;
            s32 brakeTimer = mBrakeTimer + 1;
            mBrakeTimer = brakeTimer;
            if ((u32)brakeTimer >= (u32)mBrakeStart) {
                s32 spinSpeed = mSpinSpeed;
                s32 angle = mAngle;
                s32 targetAngle = mTargetAngle;
                if (spinSpeed <= toInt((f32)sBlackShueyesSpinSpeedMax * 0.3f)) {
                    if ((u32)targetAngle <= (u32)angle) {
                        shotBallNum = (s32*)(angle - targetAngle);
                        if ((u32)(s32)shotBallNum < (u32)(s32)(s32)0x95555555) goto L78;
                    } else {
                        shotBallNum = (s32*)(targetAngle - angle);
                        if ((u32)(s32)shotBallNum >= (u32)0x6AAAAAAA) goto L78;
                    }
                    if ((u32)spinSpeed < 0x38E38E3) spinSpeed = 0x38E38E3;
                    if ((u32)targetAngle >= (u32)angle) {
                        s32 turnStep = toUInt((f32)(u32)(targetAngle - angle) * 0.25f);
                        if ((u32)turnStep < 0x16C16C1) {
                            turnStep = 0x16C16C1;
                        } else if ((u32)spinSpeed < (u32)turnStep) {
                            turnStep = spinSpeed;
                        }
                        s32 v12 = angle;
                        shotBallNum = (s32*)angle;
                        if ((u32)v12 >= (u32)targetAngle) {
                            if ((u32)v12 <= (u32)targetAngle) goto L9F;
                            angle = (s32)((u8*)shotBallNum + -turnStep);
                            if ((u32)angle <= (u32)targetAngle || (u32)angle > (u32)(s32)shotBallNum) goto L93;
                        } else {
                            angle = (s32)((u8*)shotBallNum + turnStep);
                            if ((u32)targetAngle <= (u32)angle || (u32)(s32)shotBallNum > (u32)angle) goto L93;
                        }
                        hasArrived = 0;
                        goto L9F;
                    L93:;
                        angle = targetAngle;
                    } else {
                        shotBallNum = (s32*)toUInt(flt(__aeabi_l2f(join(targetAngle - angle, -(((u32)targetAngle >= (u32)angle) ^ 1) + ((u32)(targetAngle - angle) < (u32)0) + 1))) * 0.25f);
                        if ((u32)(s32)shotBallNum >= (u32)spinSpeed) {
                            shotBallNum = (s32*)spinSpeed;
                        } else if ((u32)0x16C16C1 >= (u32)(s32)shotBallNum) {
                            shotBallNum = (s32*)0x16C16C1;
                        }
                        angle = (s32)((u8*)shotBallNum + angle);
                        hasArrived = angle == targetAngle ? 1 : 0;
                    }
                L9F:;
                    mAngle = angle;
                    if (hasArrived == 0) return;
                    shotBallNum = (s32*)mMainBalls.mShotBallNum;
                    mSpinSpeed = 0;
                    if (shotBallNum) return;
                    shotBallNum = (s32*)mSubBalls.mShotBallNum;
                    if (shotBallNum) return;
                    if (mMainBalls.mFormation.mIsActive) {
                        shotBallNum = (s32*)mMainBalls.mFormation.mIsDone;
                        if (!shotBallNum) return;
                    }
                    if (!mSubBalls.mFormation.mIsActive) goto LB6;
                    shotBallNum = (s32*)mSubBalls.mFormation.mIsDone;
                    if (!shotBallNum) return;
                    goto LB6;
                }
                *shotBallNum = spinSpeed - mBrakeStep;
            }
        L78:;
            mAngle = mSpinSpeed + mAngle;
            return;
        }
        if (mAngle != mTargetAngle || mMainBalls.mShotBallNum != 0 || mSubBalls.mShotBallNum != 0 || (mMainBalls.mFormation.mIsActive && !mMainBalls.mFormation.mIsDone) || (mSubBalls.mFormation.mIsActive && !mSubBalls.mFormation.mIsDone)) {
            enterBodyAttackEd();
            return;
        }
    LB6:;
        mStateMachine.change(cState_Move);
        return;
    }
    mIsSpinInterrupted = hasArrived;
}

void EnemyBlackShueyes::executeBodyAttackSt()
{
    playSE2(sead::SafeString("SE_BlackShueyes_BODY_ATTACK"), NULL);
    s32 spinSpeed = mSpinSpeed;
    if (sBlackShueyesSpinSpeedMax <= spinSpeed) {
        if ((!mMainBalls.mFormation.mIsActive || mMainBalls.mFormation.mIsDone) && (!mSubBalls.mFormation.mIsActive || mSubBalls.mFormation.mIsDone)) mStateMachine.change(cState_BodyAttack);
    } else {
        s32 newSpinSpeed = spinSpeed + sBlackShueyesSpinAcceleration;
        mSpinSpeed = newSpinSpeed;
        s32 sBlackShueyesSpinSpeedMax2 = sBlackShueyesSpinSpeedMax;
        if ((u32)newSpinSpeed >= (u32)sBlackShueyesSpinSpeedMax2) {
            mSpinSpeed = sBlackShueyesSpinSpeedMax2;
            mMainBalls.mFormation.startLineUp(mMainBalls.mOwner);
            mSubBalls.mFormation.startLineUp(mSubBalls.mOwner);
        }
    }
    if (getAnim() == 0xC) mAngle = mSpinSpeed + mAngle;
}

void EnemyBlackShueyes::enterAttackEd()
{
    mTimer = 0x5A;
}

void EnemyBlackShueyes::enterAttackSt()
{
    f32 x;
    mTiltsWithGround = true;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mMainBalls.mFormation.mTurnsToTarget = true;
    mMainBalls.mFormation.mTurnsForTriangle = true;
    mMainBalls.mFormation.mIsDone = false;
    s32 angleTo = getAngleTo(&mMainBalls.mFormation.mCenter, sPlayerMgr->mPlayerPosition, 0);
    mMainBalls.mFormation.mTargetAngle = angleTo;
    if (!mMainBalls.mFormation.mIsMain) mMainBalls.mFormation.mTargetAngle = angleTo + (s32)(s32)0x80000000;
    mMainBalls.mFormation.mTargetAngle += 0x2AAAAAAA;
    mMainBalls.mTriangleCollider->mIsEnabled = false;
    mSubBalls.mFormation.mTurnsToTarget = true;
    mSubBalls.mFormation.mTurnsForTriangle = true;
    mSubBalls.mFormation.mIsDone = false;
    s32 angleTo7 = getAngleTo(&mSubBalls.mFormation.mCenter, sPlayerMgr->mPlayerPosition, 0);
    mSubBalls.mFormation.mTargetAngle = angleTo7;
    if (!mSubBalls.mFormation.mIsMain) mSubBalls.mFormation.mTargetAngle = angleTo7 + (s32)(s32)0x80000000;
    mSubBalls.mFormation.mTargetAngle += 0x2AAAAAAA;
    mSubBalls.mTriangleCollider->mIsEnabled = false;
    changeAnim(0xF, 16, 0);
    mIdleAnim = 0xF;
}

void EnemyBlackShueyes::enterReaction()
{
    mTiltsWithGround = true;
}
