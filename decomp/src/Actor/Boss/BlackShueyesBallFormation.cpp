#include "Actor/Boss/BlackShueyesBallFormation.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BlackShueyesBallEffect.hpp"
#include "Actor/Boss/BlackShueyesFormationState.hpp"
#include "Actor/Boss/BlackShueyesFormationStateInfo.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

void BlackShueyesBallFormation::calcBallPosition(sead::Vector3f* outPosition, s32 ball)
{
    f32 radius;
    f32 x;
    s32 line;
    f32 lineX;
    f32 lineY;
    switch (mState - 5) {
    case 4: case 5: case 6:
        line = (s32)((u8*)this + ball * 12);
        lineX = field<f32>(line, 0x1C);
        lineY = field<f32>(line, 0x20);
        outPosition->z = field<f32>(line, 0x24);
        outPosition->x = lineX;
        outPosition->y = lineY;
        return;
    case 0: case 1: case 2: case 3: default:
        radius = mRadius;
        outPosition->x = 0.0f;
        outPosition->y = 0.0f;
        outPosition->z = radius;
        rotateY(outPosition, mAngleStep * ball + mAngle);
        outPosition->setAdd(*outPosition, mCenter);
        return;
    }
}

void BlackShueyesBallFormation::executeRing(EnemyBlackShueyes* boss)
{
    f32 x;
    s32 isAtTarget;
    chaseRate(&mRadius, getRingRadius(boss), 0.3f, 0.01f, 3.40282347e38f);
    mCenter.x = boss->mPosition.x;
    mCenter.z = boss->mPosition.z;
    s32 turnsToTarget = mTurnsToTarget;
    if (turnsToTarget == 0) {
        mAngle = mTurnSpeed + mAngle;
    } else {
        s32 angle = mAngle;
        s32 targetAngle = mTargetAngle;
        s32 turnSpeed = mTurnSpeed;
        if ((u32)targetAngle >= (u32)angle) {
            s32 step = toUInt((f32)(u32)(targetAngle - angle) * 0.25f);
            if ((u32)step < 0x5B05B0) {
                step = 0x5B05B0;
            } else if ((u32)turnSpeed < (u32)step) {
                step = turnSpeed;
            }
            s32 oldAngle = angle;
            turnsToTarget = angle;
            isAtTarget = 1;
            if ((u32)oldAngle >= (u32)targetAngle) {
                if ((u32)oldAngle <= (u32)targetAngle) goto L4E;
                angle = turnsToTarget - step;
                if ((u32)angle <= (u32)targetAngle || (u32)angle > (u32)turnsToTarget) goto L42;
            } else {
                angle = turnsToTarget + step;
                if ((u32)targetAngle <= (u32)angle || (u32)turnsToTarget > (u32)angle) goto L42;
            }
            isAtTarget = 0;
            goto L4E;
        L42:;
            angle = targetAngle;
        } else {
            turnsToTarget = toUInt(flt(__aeabi_l2f(join(targetAngle - angle, -(((u32)targetAngle >= (u32)angle) ^ 1) + ((u32)(targetAngle - angle) < (u32)0) + 1))) * 0.25f);
            if ((u32)turnsToTarget >= (u32)turnSpeed) {
                turnsToTarget = turnSpeed;
            } else if (0x5B05B0 >= (u32)turnsToTarget) {
                turnsToTarget = 0x5B05B0;
            }
            angle += turnsToTarget;
            isAtTarget = angle == targetAngle ? 1 : 0;
        }
    L4E:;
        mIsDone = isAtTarget;
        mAngle = angle;
        if (isAtTarget != 0) changeState(cBlackShueyesFormationState_Stop, boss);
    }
}

void BlackShueyesBallFormation::executeTriangleAttack(EnemyBlackShueyes* boss)
{
    sead::Vector3f effectPosition;
    s32 sound2[2];
    s32 sound1[2];
    s32 sound3[2];
    s32 handle[2];
    f32 x;
    mTimer++;
    s32 id = 0;
    (mIsMain ? boss->mMainBalls.mTriangleCollider : boss->mSubBalls.mTriangleCollider)->mIsEnabled = id;
    s32 timer = mTimer;
    xlink::EventELink* event = (xlink::EventELink*)data_006F5988;
    if (timer == 0x19) {
        field<s32>(((sead::SafeString*)sound1), 0x0) = (s32)event;
        ((sead::SafeString*)sound1)->mStringTop = "SE_BlackShueyes_BEAM_1";
        boss->playSE((*(sead::SafeString*)sound1), NULL);
        boss->flashTriangle(mIsMain, 0x14, false);
    } else {
        if (timer == 0x1E) {
            field<s32>(((sead::SafeString*)sound2), 0x0) = (s32)event;
            ((sead::SafeString*)sound2)->mStringTop = "SE_BlackShueyes_BEAM_2";
            boss->playSE((*(sead::SafeString*)sound2), NULL);
            boss->flashTriangle(mIsMain, 0x14, false);
            return;
        }
        if (timer == 0x50) {
            field<s32>(((sead::SafeString*)sound3), 0x0) = (s32)event;
            ((sead::SafeString*)sound3)->mStringTop = "SE_BlackShueyes_BEAM_3";
            boss->playSE((*(sead::SafeString*)sound3), NULL);
            boss->flashTriangle(mIsMain, 0x1E, true);
            (mIsMain ? &boss->mMainBalls : &boss->mSubBalls)->startTriangleAttack();
            event = (xlink::EventELink*)id;
            xlink::UserInstanceELink* elinkUser = boss->mEventPlayer.mEffects;
            const char* effectName = mIsMain ? "TriAttack" : "TriAttackSmall";
            if (elinkUser) {
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), elinkUser, effectName);
                event = ((xlink::HandleELink*)handle)->mEvent;
                id = ((xlink::HandleELink*)handle)->mId;
            }
            f32 y = mTarget.y;
            f32 z = mTarget.z;
            effectPosition.x = mTarget.x;
            effectPosition.y = y;
            effectPosition.z = z;
            effectPosition.y = y + 1.0f;
            if (event) {
                if (event->mId == id) event->setPosition(&effectPosition);
            }
        } else if (timer == 0x6E) {
            changeState(cBlackShueyesFormationState_TriangleAttackReturn, boss);
        }
    }
}

void BlackShueyesBallFormation::executeAppear(EnemyBlackShueyes* boss)
{
    f32 height;
    f32 ringRadius2 = getRingRadius(boss);
    f32 radius = mRadius;
    f32 difference = ringRadius2 - radius;
    if (difference > 0.24f) {
        ringRadius2 = radius + 0.24f;
    } else if (difference < -0.24f) {
        ringRadius2 = radius - 0.24f;
    }
    mRadius = ringRadius2;
    s32 timer = mTimer;
    if (timer == 0) {
        s32 startTurnSpeed = mStartTurnSpeed;
        if (startTurnSpeed < mTurnSpeed) {
            s32 newTurnSpeed = sBlackShueyesRingAcceleration + startTurnSpeed;
            mStartTurnSpeed = newTurnSpeed;
            s32 turnSpeed = mTurnSpeed;
            if (newTurnSpeed >= turnSpeed) mStartTurnSpeed = turnSpeed;
        }
        mAngle = mStartTurnSpeed + mAngle;
        if (mStartTurnSpeed == mTurnSpeed) {
            f32 y = boss->mStartPosition.y;
            f32 y2 = mCenter.y;
            if (y - y2 > 0.075f) {
                height = y2 + 0.075f;
            } else {
                if (!(y - y2 < -0.075f)) {
                    mCenter.y = y;
                    changeState(cBlackShueyesFormationState_Ring, boss);
                    return;
                }
                height = y2 - 0.075f;
            }
            mCenter.y = height;
        }
    } else {
        mTimer = timer - 1;
        if (timer - 1 == 0x3A) boss->setBallEffect(mIsMain, cBlackShueyesBallEffect_Wait);
    }
}

void EnemyBlackShueyes::exitBodyAttack(s32 nextState)
{
    if (nextState == 9) return;
    if (nextState != 6) {
        mMainBalls.cancelAttack();
        mSubBalls.cancelAttack();
        return;
    }
    mTiltsWithGround = true;
    mSpinSpeed = 0;
    field<u8>(this, 0xC92) = 0;
    mMainBalls.mFormation.changeState(cBlackShueyesFormationState_Ring, mMainBalls.mOwner);
    mSubBalls.mFormation.changeState(cBlackShueyesFormationState_Ring, mSubBalls.mOwner);
}

void BlackShueyesBallFormation::changeState(BlackShueyesFormationState state, EnemyBlackShueyes* boss)
{
    s32 isActive;
    if ((u32)state >= 5) {
        isActive = mIsActive;
        if (isActive == 0) return;
    }
    BlackShueyesFormationState oldState = mState;
    BlackShueyesFormationStateInfo* newInfo = &sBlackShueyesFormationStates[state];
    BlackShueyesFormationStateInfo* oldInfo = &sBlackShueyesFormationStates[oldState];
    if (oldInfo->mExit[0] == 0) {
        s32 oldAdjust = oldInfo->mExit[1];
        if ((oldAdjust & 1) == 0 || oldAdjust == 0) goto L20;
    }
    pcall<void>(this, (void*)oldInfo->mExit, state, (s32)boss);
L20:;
    mState = state;
    if (newInfo->mEnter[0] == 0) {
        isActive = newInfo->mEnter[1];
        if ((isActive & 1) == 0 || isActive == 0) return;
    }
    pcall<void>(this, newInfo, (s32)boss);
    return;
}

void BlackShueyesBallFormation::executeReappear(EnemyBlackShueyes* boss)
{
    f32 height;
    BlackShueyesFormationState state = boss->mMainBalls.mFormation.mState;
    if (state != cBlackShueyesFormationState_Appear && state != cBlackShueyesFormationState_Reappear) {
        s32 timer = mTimer;
        if (timer == 0) {
            s32 isAtHeight = 0;
            s32 newAngle = mStartTurnSpeed + mAngle;
            mAngle = newAngle;
            bool alignsWithMain = mAlignsWithMain;
            s32 isAtSpeed = mStartTurnSpeed != mTurnSpeed ? 0 : 1;
            if (alignsWithMain) {
                s32 angle = boss->mMainBalls.mFormation.mAngle;
                if (newAngle - angle != (s32)(s32)0x80000000) {
                    s32 isAligned = 0;
                    if ((u32)(0x55555555 - (0x55555555 >> 1)) <= (u32)(newAngle - angle + (s32)(s32)0xAAAAAAAB)) {
                        mAngle = newAngle + 0x4444444;
                    } else {
                        s32 angleLeft = (s32)(s32)0x80000000 - (newAngle - angle);
                        s32 step = toInt((f32)(u32)angleLeft * 0.1f);
                        if (step > 0xB60B60) {
                            mAngle = step + newAngle;
                        } else if ((u32)angleLeft > 0xB60B60) {
                            mAngle = newAngle + 0xB60B60;
                        } else {
                            mAlignsWithMain = isAtHeight;
                            isAligned = 1;
                            mAngle = angle + (s32)(s32)0x80000000;
                        }
                    }
                    isAtSpeed &= isAligned;
                }
            }
            bool isAtRadius = chaseRate(&mRadius, getRingRadius(boss), 0.1f, 0.01f, 0.24f);
            f32 y = boss->mStartPosition.y;
            f32 y2 = mCenter.y;
            s32 isTurnDone = isAtRadius & isAtSpeed;
            if (y - y2 > 0.075f) {
                height = y2 + 0.075f;
            } else {
                if (!(y - y2 < -0.075f)) {
                    isAtHeight = 1;
                    mCenter.y = y;
                    goto L69;
                }
                height = y2 - 0.075f;
            }
            mCenter.y = height;
        L69:;
            if ((isTurnDone & isAtHeight) != 0) changeState(cBlackShueyesFormationState_Ring, boss);
        } else {
            if (timer == 0x3C) {
                boss->setBallEffect(mIsMain, cBlackShueyesBallEffect_Wait);
                mAlignsWithMain = mAngle - boss->mMainBalls.mFormation.mAngle != (s32)(s32)0x80000000 ? 1 : 0;
            }
            mTimer--;
        }
    }
}

void BlackShueyesBallFormation::executeTriangleAttackReturn(EnemyBlackShueyes* boss)
{
    s32 timer = mTimer;
    if (timer != 0) {
        mTimer = timer - 1;
        if ((u32)(timer - 1) > 16) return;
    }
    f32 ringRadius2 = getRingRadius(boss);
    s32 timer2 = mTimer;
    s32 framesLeft = timer2;
    s32 frames = timer2;
    if (framesLeft <= 1) timer2 = 1;
    f32 radius = mRadius;
    mRadius = radius + (ringRadius2 - radius) * (1.0f / (f32)timer2);
    f32 x = mCenter.x;
    mCenter.x = x + (boss->mPosition.x - x) * (1.0f / (f32)(framesLeft <= 1 ? 1 : frames));
    f32 z = mCenter.z;
    mCenter.z = z + (boss->mPosition.z - z) * (1.0f / (f32)(framesLeft <= 1 ? 1 : frames));
    approachIn(&mAngle, mSavedAngle, frames);
    if (mTimer == 0) changeState(cBlackShueyesFormationState_TriangleAttackEnd, boss);
}

void BlackShueyesBallFormation::executeTriangleAttackStart(EnemyBlackShueyes* boss)
{
    s32 timer = mTimer - 1;
    mTimer = timer;
    if ((u32)(timer - 7) < 16) {
        f32 radius = mRadius;
        mRadius = radius + (mTargetRadius - radius) * (1.0f / (f32)(timer - 7 > 1 ? timer - 7 : 1));
        f32 x = mCenter.x;
        mCenter.x = x + (mTarget.x - x) * (1.0f / (f32)(timer - 7 <= 1 ? 1 : timer - 7));
        f32 z = mCenter.z;
        mCenter.z = z + (mTarget.z - z) * (1.0f / (f32)(timer - 7 <= 1 ? 1 : timer - 7));
        approachIn(&mAngle, mTargetAngle, timer - 7);
        if (mTimer == 7) boss->warpBalls(mIsMain, false);
    }
    if (mTimer != 0) return;
    changeState(cBlackShueyesFormationState_TriangleAttack, boss);
}

void BlackShueyesBallFormation::enterStop(EnemyBlackShueyes* boss)
{

}

void BlackShueyesBallFormation::executeLine(EnemyBlackShueyes* boss)
{
    if (!mIsCanceled) return;
    changeState(cBlackShueyesFormationState_BackToRing, boss);
}

void BlackShueyesBallFormation::executeReturnToBoss(EnemyBlackShueyes* boss)
{
    f32 x;
    chaseRate(&mRadius, getRingRadius(boss), 0.3f, 0.01f, 3.40282347e38f);
    chaseRate(&mCenter.x, boss->mPosition.x, 0.1f, 0.01f, 3.40282347e38f);
    chaseRate(&mCenter.z, boss->mPosition.z, 0.1f, 0.01f, 3.40282347e38f);
}

void BlackShueyesBallFormation::enterRing(EnemyBlackShueyes* boss)
{
    mTurnsToTarget = false;
    mTurnsForTriangle = false;
    mIsCanceled = false;
    mIsDone = false;
    mCenter.x = boss->mPosition.x;
    mCenter.z = boss->mPosition.z;
}

void BlackShueyesBallFormation::enterTriangleAttack(EnemyBlackShueyes* boss)
{
    mTimer = 0;
    (mIsMain ? boss->mMainBalls.mTriangleModel : boss->mSubBalls.mTriangleModel)->setVisible(true);
}

void BlackShueyesBallFormation::enterAppear(EnemyBlackShueyes* boss)
{
    mRadius = 0.0f;
    f32 y = boss->mPosition.y;
    f32 z = boss->mPosition.z;
    mCenter.x = boss->mPosition.x;
    mCenter.y = y;
    mCenter.z = z;
    bool isMain = mIsMain;
    mIsActive = true;
    mStartTurnSpeed = 0;
    mAngle = (s32)(isMain ? (void*)0x2AAAAAAA : (void*)(s32)0xAAAAAAAA);
    mTimer = 0x3C;
}

void BlackShueyesBallFormation::executeTriangleAttackEnd(EnemyBlackShueyes* boss)
{
    s32 timer = mTimer;
    if (timer != 0) {
        mTimer = timer - 1;
        return;
    }
    bool isCanceled = mIsCanceled;
    mIsDone = true;
    if (isCanceled) changeState(cBlackShueyesFormationState_ReturnToBoss, boss);
    boss->setBallEffect(mIsMain, cBlackShueyesBallEffect_Wait);
}

void BlackShueyesBallFormation::enterReappear(EnemyBlackShueyes* boss)
{
    mRadius = 4.5f;
    f32 y = boss->mPosition.y;
    f32 z = boss->mPosition.z;
    mCenter.x = boss->mPosition.x;
    mCenter.y = y;
    mCenter.z = z;
    mAngle = (s32)(s32)0xAAAAAAAA;
    mStartTurnSpeed = mTurnSpeed;
    mIsActive = true;
    mTimer = 0x3C;
}

f32 BlackShueyesBallFormation::getRingRadius(EnemyBlackShueyes* boss)
{
    return (boss->mBoxModel->mScale.x - 0.0f) / 1.3f * 2.8f;
}

void BlackShueyesBallFormation::executeBackToRing(EnemyBlackShueyes* boss)
{
    sead::Vector3f ringPosition;
    f32 x;
    s32 isAtZ;
    f32 newZ;
    f32 newX;
    s32 isAtX;
    f32 z;
    chaseRate(&mRadius, getRingRadius(boss), 0.3f, 0.01f, 3.40282347e38f);
    s32 isDone = 1;
    mCenter.x = boss->mPosition.x;
    s32 i = 0;
    s32 notReached = i;
    s32 reached = isDone;
    mCenter.z = boss->mPosition.z;
    do {
        makeVector(&ringPosition, mAngleStep * i + mAngle, mRadius);
        ringPosition.setAdd(ringPosition, mCenter);
        f32 targetX = ringPosition.x;
        s32 line = (s32)((u8*)this + i * 12);
        f32 lineX = field<f32>(line, 0x1C);
        f32 stepX = (targetX - lineX) * 0.1f;
        if (!(stepX > 0.0f)) stepX = -stepX;
        if (stepX < 0.01f) {
            stepX = 0.01f;
        } else if (stepX > 3.40282347e38f) {
            stepX = 3.40282347e38f;
        }
        if (!(lineX < targetX)) {
            if (!(lineX > targetX)) {
                isAtX = reached;
                goto L4D;
            }
            newX = lineX - stepX;
            if (!(newX <= targetX) && !(newX > lineX)) goto L4B;
        } else {
            newX = lineX + stepX;
            if (!(targetX <= newX) && !(lineX > newX)) goto L4B;
        }
        isAtX = reached;
        field<f32>(line, 0x1C) = targetX;
        goto L4D;
    L4B:;
        isAtX = notReached;
        field<f32>(line, 0x1C) = newX;
    L4D:;
        z = ringPosition.z;
        f32 lineZ = field<f32>(line, 0x24);
        s32 isDoneX = isDone & isAtX;
        f32 stepZ = (z - lineZ) * 0.1f;
        if (!(stepZ > 0.0f)) stepZ = -stepZ;
        if (stepZ < 0.01f) {
            stepZ = 0.01f;
        } else if (stepZ > 3.40282347e38f) {
            stepZ = 3.40282347e38f;
        }
        if (!(lineZ < z)) {
            if (!(lineZ > z)) {
                isAtZ = reached;
                goto L78;
            }
            newZ = lineZ - stepZ;
            if (!(newZ <= z) && !(newZ > lineZ)) goto L76;
        } else {
            newZ = lineZ + stepZ;
            if (!(z <= newZ) && !(lineZ > newZ)) goto L76;
        }
        isAtZ = reached;
        field<f32>(line, 0x24) = z;
        goto L78;
    L76:;
        isAtZ = notReached;
        field<f32>(line, 0x24) = newZ;
    L78:;
        i++;
        isDone = isDoneX & isAtZ;
    } while ((u32)i < 3);
    mIsDone = isDone;
}

void BlackShueyesBallFormation::executeLineUp(EnemyBlackShueyes* boss)
{
    s32 offsets[9];
    sead::Vector3f sideOffset;
    sead::Vector3f lineCenter;
    f32 x;
    s32 isAtX;
    f32 newX;
    f32 z;
    f32 newZ;
    s32 isAtZ;
    s32 i;
    s32 isDone;
    sead::Vector3f* offset;
L0_0:;
    bool isSecondPhase = boss->mIsSecondPhase;
    field<f32>(offsets, 0x0) = 1.5f;
    field<f32>(offsets, 0x4) = 0.0f;
    field<f32>(offsets, 0x8) = 0.0f;
    field<f32>(offsets, 0xC) = 0.0f;
    field<f32>(offsets, 0x10) = 0.0f;
    field<f32>(offsets, 0x14) = 0.0f;
    field<f32>(offsets, 0x18) = -1.5f;
    field<f32>(offsets, 0x1C) = 0.0f;
    field<f32>(offsets, 0x20) = 0.0f;
    makeVector(&lineCenter, mTargetAngle, mTargetRadius);
    lineCenter.setAdd(lineCenter, mCenter);
    if (!isSecondPhase) goto L1D_1;
    goto L20;
L1D_1:;
    isDone = 1;
    i = 0;
    goto L3B;
L20:;
    sideOffset.x = 0.75f;
    sideOffset.y = 0.0f;
    sideOffset.z = 0.0f;
    rotateY(&sideOffset, mTargetAngle);
    if (!mIsMain) goto L2F;
    goto L2D;
L2F:;
    lineCenter.setAdd(lineCenter, sideOffset);
    goto L31;
L2D:;
    lineCenter.setSub(lineCenter, sideOffset);
L31:;
    isDone = 1;
    i = 0;
L36:;
    offset = (sead::Vector3f*)((s32)offsets + i * 0xC);
    offset->setMul(*offset, 2.0f);
L3B:;
L3F:;
    s32 word = i * 3;
    sead::Vector3f* target = (sead::Vector3f*)((s32)offsets + (word << 2));
    rotateY(target, mTargetAngle);
    target->setAdd(*target, lineCenter);
    s32 line = (s32)((u8*)this + word * 4);
    f32 targetX = target->x;
    f32 lineX = field<f32>(line, 0x1C);
    f32 stepX = (targetX - lineX) * 0.1f;
    if (!(stepX > 0.0f)) goto L52_1;
    goto L53;
L52_1:;
    stepX = -stepX;
L53:;
    if (stepX < 0.01f) goto L55_1;
    goto L57;
L55_1:;
    stepX = 0.01f;
    goto L5B;
L57:;
    if (stepX > 3.40282347e38f) goto L5A_1;
    goto L5B;
L5A_1:;
    stepX = 3.40282347e38f;
L5B:;
    if (!(lineX < targetX)) goto L66;
    goto L5E;
L66:;
    if (!(lineX > targetX)) goto L66_1;
    goto L68;
L66_1:;
    isAtX = 1;
    goto L74;
L68:;
    newX = lineX - stepX;
    if (!(newX <= targetX) && !(newX > lineX)) goto L72;
    goto L6F;
L5E:;
    newX = lineX + stepX;
    if (targetX <= newX || lineX > newX) goto L6F;
    goto L72;
L6F:;
    isAtX = 1;
    field<f32>(line, 0x1C) = targetX;
    goto L74;
L72:;
    isAtX = 0;
    field<f32>(line, 0x1C) = newX;
L74:;
    z = target->z;
    f32 lineZ = field<f32>(line, 0x24);
    s32 isDoneX = isDone & isAtX;
    f32 stepZ = (z - lineZ) * 0.1f;
    if (!(stepZ > 0.0f)) goto L7D_1;
    goto L7E;
L7D_1:;
    stepZ = -stepZ;
L7E:;
    if (stepZ < 0.01f) goto L80_1;
    goto L82;
L80_1:;
    stepZ = 0.01f;
    goto L86;
L82:;
    if (stepZ > 3.40282347e38f) goto L85_1;
    goto L86;
L85_1:;
    stepZ = 3.40282347e38f;
L86:;
    if (!(lineZ < z)) goto L91;
    goto L89;
L91:;
    if (!(lineZ > z)) goto L91_1;
    goto L93;
L91_1:;
    isAtZ = 1;
    goto L9F;
L93:;
    newZ = lineZ - stepZ;
    if (!(newZ <= z) && !(newZ > lineZ)) goto L9D;
    goto L9A;
L89:;
    newZ = lineZ + stepZ;
    if (z <= newZ || lineZ > newZ) goto L9A;
    goto L9D;
L9A:;
    isAtZ = 1;
    field<f32>(line, 0x24) = z;
    goto L9F;
L9D:;
    isAtZ = 0;
    field<f32>(line, 0x24) = newZ;
L9F:;
    i++;
    isDone = isDoneX & isAtZ;
    if ((u32)i < 3) goto L34;
    goto LA3;
L34:;
    if (!isSecondPhase) goto L3F;
    goto L36;
LA3:;
    if (isDone == 0) goto LAC;
LA5:;
    if (!mIsCanceled) goto LB0;
    goto LA9;
LB0:;
    changeState(cBlackShueyesFormationState_Line, boss);
    goto LAC;
LA9:;
    changeState(cBlackShueyesFormationState_BackToRing, boss);
LAC:;
}

void BlackShueyesBallFormation::enterTriangleAttackReturn(EnemyBlackShueyes* boss)
{
    mTurnsToTarget = false;
    mTurnsForTriangle = false;
    mIsDone = false;
    boss->warpBalls(mIsMain, true);
    mTimer = 0x17;
}

void BlackShueyesBallFormation::enterTriangleAttackStart(EnemyBlackShueyes* boss)
{
    sead::Vector3f toTarget;
    sead::Vector3f toPlayer;
    f32 x;
    f32 radius;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    sead::Vector3f* target;
    mTurnsToTarget = false;
    mTurnsForTriangle = false;
    mIsDone = false;
    boss->setBallEffect(mIsMain, cBlackShueyesBallEffect_Triangle);
    if (!mIsMain) {
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        toTarget.setSub(boss->mAttackTarget, boss->mStartPosition);
        toPlayer.setSub(*playerPosition, boss->mStartPosition);
        f32 x13 = toTarget.x;
        f32 x14 = toPlayer.x;
        if (x13 == x14 && toTarget.z == toPlayer.z) {
            targetX = boss->mAttackTarget.x;
            targetY = boss->mAttackTarget.y;
            targetZ = boss->mAttackTarget.z;
            target = &mTarget;
        } else {
            toPlayer.y = 0.0f;
            toTarget.y = 0.0f;
            if (!(toTarget.z * x14 - x13 * toPlayer.z > 0.0f)) {
                rotateY(&toTarget, -sBlackShueyesSubAttackAngle);
            } else {
                rotateY(&toTarget, sBlackShueyesSubAttackAngle);
            }
            toTarget.normalize();
            f32 toPlayerX = toPlayer.x;
            f32 toPlayerZ = toPlayer.z;
            toTarget.setMul(toTarget, __builtin_sqrtf(toPlayerX * toPlayerX + toPlayerZ * toPlayerZ));
            toTarget.setAdd(toTarget, boss->mStartPosition);
            targetX = toTarget.x;
            targetY = boss->mAttackTarget.y;
            targetZ = toTarget.z;
            target = &mTarget;
        }
        target->x = targetX;
        target->y = targetY;
        target->z = targetZ;
        radius = 4.0f;
        mTargetAngle = getAngleTo(&mCenter, target, 0) + (s32)(s32)0xAAAAAAAA;
    } else {
        sead::Vector3f* playerPosition2 = sPlayerMgr->mPlayerPosition;
        f32 playerX = playerPosition2->x;
        f32 playerY = playerPosition2->y;
        f32 playerZ = playerPosition2->z;
        mTarget.z = playerZ;
        mTarget.x = playerX;
        mTarget.y = playerY;
        f32 x38 = mTarget.x;
        f32 y3 = mTarget.y;
        boss->mAttackTarget.z = playerZ;
        boss->mAttackTarget.x = x38;
        boss->mAttackTarget.y = y3;
        mTargetAngle = getAngleTo(&mCenter, &mTarget, 0) + 0x2AAAAAAA;
        radius = (f32)(u32)sPadMgr->mRandom.getU32(3) + 6.0f;
    }
    mTargetRadius = radius;
    mSavedAngle = mAngle;
    mTimer = 0x1E;
    boss->warpBalls(mIsMain, true);
}

void BlackShueyesBallFormation::startLineUp(EnemyBlackShueyes* boss)
{
    f32 radius2;
    f32 radius;
    f32 x;
    mTurnsToTarget = true;
    mTurnsForTriangle = false;
    mIsDone = false;
    mTargetAngle = getAngleTo(&mCenter, sPlayerMgr->mPlayerPosition, 0);
    for (s32 i = 0; (u32)i < 3; i++) {
        sead::Vector3f* position = &mLinePositions[i];
        switch (mState - 5) {
        case 0: case 1: case 2: case 3:
            radius = mRadius;
            position->x = 0.0f;
            position->y = 0.0f;
            position->z = radius;
            rotateY(position, mAngleStep * i + mAngle);
            position->setAdd(*position, mCenter);
            break;
        case 4: case 5: case 6:
            break;
        default:
            radius2 = mRadius;
            position->x = 0.0f;
            position->y = 0.0f;
            position->z = radius2;
            rotateY(position, mAngleStep * i + mAngle);
            position->setAdd(*position, mCenter);
            break;
        }
    }
    mTargetRadius = getRingRadius(boss) + 0.5f;
    changeState(cBlackShueyesFormationState_LineUp, boss);
}

void BlackShueyesBallFormation::enterLine(EnemyBlackShueyes* boss)
{
    mTurnsToTarget = false;
    mIsDone = true;
    mTurnsForTriangle = false;
}

void BlackShueyesBallFormation::enterReturnToBoss(EnemyBlackShueyes* boss)
{
    mTurnsToTarget = false;
    mTurnsForTriangle = false;
    mIsCanceled = false;
}

void BlackShueyesBallFormation::enterTriangleAttackEnd(EnemyBlackShueyes* boss)
{
    boss->warpBalls(mIsMain, false);
    mTimer = 7;
}

void BlackShueyesBallFormation::enterBackToRing(EnemyBlackShueyes* boss)
{
    bool isMain = mIsMain;
    mIsDone = false;
    bool isCanceled = mIsCanceled;
    mAngle = (s32)(isMain ? (void*)0x2AAAAAAA : (void*)(s32)0xAAAAAAAA);
    if (isCanceled) {
        mIsCanceled = false;
        boss->returnBalls(isMain);
    }
    boss->setBallEffect(mIsMain, cBlackShueyesBallEffect_Wait);
}

void BlackShueyesBallFormation::executeStop(EnemyBlackShueyes* boss)
{

}
