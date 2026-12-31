#include "Actor/Actor.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEvent.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/EnemySandBoss.hpp"
#include "Actor/Boss/EnemySandBossChildParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/SandBossPhase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void EnemySandBoss::executeAppearEnd()
{
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Wait);
}

void EnemySandBoss::executeBeamStart()
{
    if (isAnimEnd()) {
        mStateMachine.change(cState_Beam);
        mStateTimer.mDuration = 0x190;
        mStateTimer.mRate = 0.0025f;
        mStateTimer.mTime = 0;
        mBeamTimer.mDuration = 0x1E;
        mBeamTimer.mRate = 0.033333335f;
        mBeamTimer.mTime = 0;
    }
}

void EnemySandBoss::executeEntryWait()
{
    mBossEvent.updateEntry();
    if (isAnimEnd()) mStateMachine.change(cState_EntryDiveGround);
}

void EnemySandBoss::exitEntry(s32 next)
{

}

void EnemySandBoss::enterEntry()
{
    f32 x;
    mStateTimer.mDuration = 0x32;
    mStateTimer.mRate = 0.02f;
    mStateTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, 0, 0);
}

void EnemySandBoss::executeDemoAppear()
{
    f32 progress;
    mBossEvent.update();
    MainCamera* camera = sCameraMgr->mCamera;
    if (!camera || camera->mBlendFrames < 0) {
        u32 time = mStateTimer.mTime;
        if (mStateTimer.mDuration > time) {
            mStateTimer.mTime = (s32)time + 1;
        } else {
            bool hasAnimEnded = isAnimEnd();
            if (hasAnimEnded) mStateMachine.change(cState_DemoAppearEnd);
        }
        u32 duration = mStateTimer.mDuration;
        if ((s32)duration != 0) {
            u32 time2 = mStateTimer.mTime;
            if ((s32)time2 != 0) {
                progress = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
                goto L2E;
            }
        }
        progress = 0.0f;
    L2E:;
        if (progress > 0.0f) setAnimSpeed(1.0f);
        s32 remainingFrames = mStateTimer.mDuration - mStateTimer.mTime;
        if (remainingFrames <= 1) remainingFrames = 1;
        f32 y = mPosition.y;
        mPosition.y = y + (mUpperHeight - y) * (1.0f / (f32)remainingFrames);
    }
}

void EnemySandBoss::executeDiveGround()
{
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        if (mRestoresLife) {
            setLife(32);
            mRestoresLife = false;
        }
        mStateMachine.change(cState_MoveGround);
    }
    s32 remainingFrames = mStateTimer.mDuration - mStateTimer.mTime;
    if (remainingFrames <= 1) remainingFrames = 1;
    f32 y = mPosition.y;
    mPosition.y = y + (mLowerHeight - y) * (1.0f / (f32)remainingFrames);
}

void EnemySandBoss::exitAppear(s32 next)
{

}

void EnemySandBoss::exitCharge(s32 next)
{
    setAnimSpeed(1.0f);
}

void EnemySandBoss::enterAppear()
{
    if (mChangesPhase) mStateMachine.change(cState_DemoAppear);
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        mStateTimer.mDuration = 0x32;
        mStateTimer.mRate = 0.02f;
        mStateTimer.mTime = 0;
        playAnim(0, 0, 0);
        setAnimSpeed(0.0f);
        mPoint = mNextPoint;
    }
}

void EnemySandBoss::enterCharge()
{
    if ((u8)mStateMachine.mState == cState_Reaction) return;
    playAnim(6, 0, 0);
}

void EnemySandBoss::executeMoveGround()
{
    f32 diffX = mTargetPosition.x - mPosition.x;
    f32 diffZ = mTargetPosition.z - mPosition.z;
    if (diffX * diffX + diffZ * diffZ < 0.02f) {
        if (!mHasEndedRoaming) {
            mStateMachine.change(cState_StayInGround);
            return;
        }
        mStateMachine.change(cState_Appear);
    }
}

void EnemySandBoss::executeChargeStart()
{
    if (isAnimEnd()) {
        mStateMachine.change(cState_Charge);
        mStateTimer.mDuration = 0x3C;
        mStateTimer.mRate = 0.016666668f;
        mStateTimer.mTime = 0;
    }
}

void EnemySandBoss::executeCreateChild()
{
    s32 childAngle;
    sead::Vector3f handPosition;
    s32 throwsRight;
    f32 x;
    if (mCreatedChildNum >= 3) {
        mStateMachine.change(cState_CreateChildEnd);
    } else {
        if (isAnimFrame(4.0f)) {
            s32 handJoint = mHandJoint;
            sead::Matrix34f* handMatrix = &mModel->mSkeletonState->mMatrices[handJoint];
            handPosition.x = handMatrix->m[0][3];
            handPosition.y = handMatrix->m[1][3];
            handPosition.z = handMatrix->m[2][3];
            s32 childAngle2 = mAngle;
            u32 randomAngle = getRandom()->getU32(0x15555555);
            if (!mThrowsRight) {
                childAngle = (s32)(childAngle2 - randomAngle) + 0x40000000;
                throwsRight = 1;
            } else {
                childAngle = randomAngle + childAngle2 + (s32)(s32)0xC0000000;
                throwsRight = 0;
            }
            mThrowsRight = throwsRight;
            createEnemySandBossChild(&handPosition, &childAngle, mId);
        }
        if (isAnimFrame(getAnimFrameMax())) {
            s32 childNum = mCreatedChildNum + 1;
            mCreatedChildNum = childNum;
            if (childNum == 3) setAnimSpeed(0.0f);
        }
    }
}

void EnemySandBoss::enterBeamEnd()
{
    if ((u8)mStateMachine.mPrevState == cState_Reaction) return;
    playAnim(9, -1, 0);
}

void EnemySandBoss::enterReaction()
{

}

void EnemySandBoss::executeStayInGround()
{
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_MoveGround);
}

// The beam ends a second after it has hit something else than its children.
bool EnemySandBoss::onBeamHit(ContactInfo* contact)
{
    s32 isHit;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_EnemySandBossChild) {
            isHit = 0;
            return isHit;
        }
    }
    mStateTimer.mDuration = 0x3C;
    mStateTimer.mRate = 0.016666668f;
    isHit = 1;
    mStateTimer.mTime = 0;
    return isHit;
}

void EnemySandBoss::executeDemoAppearEnd()
{
    mBossEvent.update();
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mPhase = cSandBossPhase_Beam;
        mChangesPhase = false;
        mBossEvent.end();
        mBossEvent.update();
        mStateMachine.change(cState_Wait);
    }
}

void EnemySandBoss::exitAppearEnd(s32 next)
{

}

void EnemySandBoss::enterAppearEnd()
{
    mWallBody->mIsEnabled = true;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    f32 centerY = getShapeHalfSize(0, 1) + y;
    sead::Vector3f* wallPosition = &mWallShape->mPosition;
    wallPosition->x = x;
    wallPosition->y = centerY;
    wallPosition->z = z;
    mWallShape->update();
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        if (mPhase == cSandBossPhase_Beam) {
            changeAnim(1, 0, 0);
        } else {
            changeAnim(0xE, 0, 0);
        }
        s32 duration = toUInt(getAnimFrameMax());
        mStateTimer.mDuration = duration;
        if (duration == 0) {
            mStateTimer.mRate = 0.0f;
        } else {
            mStateTimer.mRate = 1.0f / (f32)(u32)duration;
        }
        mStateTimer.mTime = 0;
    }
}

void EnemySandBoss::enterBeamStart()
{
    if ((u8)mStateMachine.mPrevState == cState_Reaction) return;
    playAnim(7, -1, 0);
}

void EnemySandBoss::executeCreateChildEnd()
{
    if (mPhase == cSandBossPhase_CreateChild) {
        if (getAnim() == 0x14) {
            if (isAnimEnd()) {
                playAnim(16, 0, 0);
                mStateTimer.mDuration = 0xC8;
                mStateTimer.mRate = 0.005f;
                mStateTimer.mTime = 0;
            }
        } else {
            u32 time = mStateTimer.mTime;
            if (mStateTimer.mDuration <= time) {
                mStateMachine.change(cState_DiveGroundStart);
                return;
            }
            mStateTimer.mTime = (s32)time + 1;
        }
    } else if (isAnimEnd()) {
        mStateMachine.change(cState_ChargeStart);
    }
}

void EnemySandBoss::exitDiveGround(s32 next)
{

}

void EnemySandBoss::exitMoveGround(s32 next)
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mPoint = mNextPoint;
}

void EnemySandBoss::enterDemoAppear()
{
    setEffectHeight(4.0f);
    mCameraTarget = mPosition;
    mCameraTarget.y += 10.0f;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mCameraTarget;
    mBossEvent.start(0x19, 0x19, false);
    mStateTimer.mDuration = 0x32;
    mStateTimer.mRate = 0.02f;
    mStateTimer.mTime = 0;
    playAnim(0, 0, 0);
    setAnimSpeed(0.0f);
    mPoint = mNextPoint;
}

void EnemySandBoss::enterDiveGround()
{
    mWallBody->mIsEnabled = false;
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        playAnim(0x1B, 0, 0);
        mStateTimer.mDuration = 0x32;
        mStateTimer.mRate = 0.02f;
        mStateTimer.mTime = 0;
    }
}

void EnemySandBoss::enterMoveGround()
{
    sead::Vector3f target;
    f32 x;
    RailPoint** p;
    RailPoint* point;
    f32 z;
    mRoundStartLife = mLife;
    s32 nextPoint = chooseNextPoint(mHasEndedRoaming);
    mNextPoint = nextPoint;
    if (!mHasEndedRoaming) {
        Rail* roamRail = mRoamRail;
        p = roamRail->mPoints.ptrs();
        if (p && (u32)roamRail->mPoints.mPtrNum > (u32)nextPoint) goto L1C;
    } else {
        Rail* fightRail = mFightRail;
        p = fightRail->mPoints.ptrs();
        if (p && (u32)fightRail->mPoints.mPtrNum > (u32)nextPoint) goto L1C;
    }
    point = NULL;
    goto L1F;
L1C:;
    point = p[nextPoint];
L1F:;
    f32 x5 = point->mPosition.x;
    f32 y = point->mPosition.y;
    target.z = point->mPosition.z;
    target.x = x5;
    target.y = y;
    z = target.z;
    mTargetPosition.x = x5;
    mTargetPosition.y = y;
    mTargetPosition.z = z;
    target.y = mPosition.y;
    mMoveDirection.setSub(target, mPosition);
    mMoveDirection.normalize();
    mVelocity.setMul(mMoveDirection, 0.2f);
}

// A random point other than the present one and, in the fight, other than the one nearest to the player.
s32 EnemySandBoss::chooseNextPoint(bool isFighting)
{
    sead::Vector3f toPlayer;
    f32 x;
    RailPoint* fightEnd;
    u32 nextPoint = 0;
    u32 tries = nextPoint;
    u32 v3 = nextPoint;
    do {
        if (!isFighting) {
            Rail* roamRail = mRoamRail;
            RailPoint** p = roamRail->mPoints.ptrs();
            if (p) {
                s32 ptrNum = roamRail->mPoints.mPtrNum;
                if ((u32)ptrNum > (u32)(ptrNum - 1)) {
                    RailPoint* roamEnd = p[ptrNum - 1];
                    if (roamEnd) {
                        sead::Random* random = getRandom();
                        nextPoint = random->getU32(roamEnd->mIndex + 1);
                    }
                }
            }
            if (mPoint != (s32)nextPoint) break;
        } else {
            sead::Random* random2 = getRandom();
            nextPoint = random2->getU32(mFightPointNum);
            if (mPoint != (s32)nextPoint) {
                Rail* fightRail = mFightRail;
                s32 nearestPoint = 0;
                RailPoint** p3 = fightRail->mPoints.ptrs();
                sead::Vector3f* vector3f = &(p3 && fightRail->mPoints.mPtrNum != 0 ? *p3 : NULL)->mPosition;
                toPlayer.setSub(*vector3f, *Actor::getPlayerPosition());
                f32 x5 = toPlayer.x;
                Rail* fightRail2 = mFightRail;
                f32 y = toPlayer.y;
                f32 z = toPlayer.z;
                RailPoint** p4 = fightRail2->mPoints.ptrs();
                f32 nearestDistanceSq = x5 * x5 + y * y + z * z;
                if (p4) {
                    s32 ptrNum2 = fightRail2->mPoints.mPtrNum;
                    if ((u32)ptrNum2 > (u32)(ptrNum2 - 1)) {
                        fightEnd = p4[ptrNum2 - 1];
                        goto L33;
                    }
                }
                fightEnd = NULL;
            L33:;
                s32 v5 = fightEnd->mIndex - 1;
                for (s32 i = 1; i <= v5; i++) {
                    Rail* fightRail3 = mFightRail;
                    RailPoint** p5 = fightRail3->mPoints.ptrs();
                    sead::Vector3f* vector3f2 = &(p5 && (u32)fightRail3->mPoints.mPtrNum > (u32)i ? p5[i] : NULL)->mPosition;
                    toPlayer.setSub(*vector3f2, *Actor::getPlayerPosition());
                    f32 x11 = toPlayer.x;
                    f32 y2 = toPlayer.y;
                    f32 z2 = toPlayer.z;
                    f32 distanceSq = x11 * x11 + y2 * y2 + z2 * z2;
                    if (distanceSq < nearestDistanceSq) {
                        nearestDistanceSq = distanceSq;
                        nearestPoint = i;
                    }
                }
                if (nearestPoint != (s32)nextPoint) break;
            }
        }
        tries = (s32)tries + 1;
        v3 = (s32)v3 + 1;
    } while ((s32)tries < 0x1E);
    if ((s32)v3 == 0x1E) {
        s32 point = mPoint;
        nextPoint = point == mFightPointNum - 1 ? point - 1 : point + 1;
    }
    return nextPoint;
}

void EnemySandBoss::executeDiveGroundStart()
{
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_DiveGround);
}

void EnemySandBoss::executeEntryDiveGround()
{
    mBossEvent.updateEntry();
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_MoveGround);
        BossEvent::startFight();
        mBossEvent.endEntry();
        mBossEvent.updateEntry();
    }
    s32 remainingFrames = mStateTimer.mDuration - mStateTimer.mTime;
    if (remainingFrames <= 1) remainingFrames = 1;
    f32 y = mPosition.y;
    mPosition.y = y + (mLowerHeight - y) * (1.0f / (f32)remainingFrames);
}

void EnemySandBoss::executeEntryMoveGround()
{
    f32 x;
    mBossEvent.updateEntry();
    MainCamera* camera = sCameraMgr->mCamera;
    if (!camera || camera->mBlendFrames < 0) {
        mVelocity.setMul(mMoveDirection, 0.2f);
        f32 diffX = mTargetPosition.x - mPosition.x;
        f32 diffZ = mTargetPosition.z - mPosition.z;
        if (diffX * diffX + diffZ * diffZ < 0.02f) mStateMachine.change(cState_Entry);
    }
}

void EnemySandBoss::enterChargeStart()
{
    if (!isPlayerInRange(20.0f, 0.0f)) {
        mStateMachine.change(cState_DiveGroundStart);
        return;
    }
    if ((u8)mStateMachine.mPrevState == cState_CreateChild) {
        playAnim(5, 0xC, 0);
        return;
    }
    changeAnim(5, 0xC, 0);
}

void EnemySandBoss::enterCreateChild()
{
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        if (mPhase == cSandBossPhase_Beam) {
            changeAnim(0xB, 0, 0);
        } else {
            changeAnim(0x13, 0, 0);
        }
        mCreatedChildNum = 0;
    }
}

void EnemySandBoss::executeCreateChildStart()
{
    if (isAnimEnd()) mStateMachine.change(cState_CreateChild);
}

void EnemySandBoss::enterStayInGround()
{
    playAnim(0x1B, 0, 0);
    mStateTimer.mDuration = 0xB4;
    mStateTimer.mRate = 0.0055555557f;
    mStateTimer.mTime = 0;
}

void EnemySandBoss::enterDemoAppearEnd()
{
    mRoundStartLife = mLife;
    playAnim(0x15, -1, 0);
    s32 duration = toUInt(getAnimFrameMax());
    mStateTimer.mDuration = duration;
    if (duration == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mStateTimer.mTime = 0;
}

void EnemySandBoss::enterCreateChildEnd()
{
    if ((u8)mStateMachine.mPrevState == cState_Reaction) {
        if (getAnim() == 0x11) {
            changeAnim(16, 0xC, 0);
            return;
        }
        changeAnim(4, 0, 0);
        return;
    }
    setAnimSpeed(1.0f);
    if (mPhase == cSandBossPhase_CreateChild) {
        changeAnim(0x14, 0, 0);
        return;
    }
    changeAnim(0xC, 0, 0);
}

void EnemySandBoss::exitDiveGroundStart(s32 next)
{

}

void EnemySandBoss::enterDiveGroundStart()
{
    if ((u8)mStateMachine.mPrevState != cState_Reaction || mIsHurt == 1 || mDivesAfterReaction == 1) {
        SandBossPhase phase = mPhase;
        mIsHurt = false;
        mDivesAfterReaction = false;
        if (phase == cSandBossPhase_Beam) {
            playAnim(0x1A, 0xC, 0);
        } else {
            playAnim(0x19, 0, 0);
        }
        s32 duration = toUInt(getAnimFrameMax());
        mStateTimer.mDuration = duration;
        if (duration == 0) {
            mStateTimer.mRate = 0.0f;
        } else {
            mStateTimer.mRate = 1.0f / (f32)(u32)duration;
        }
        mStateTimer.mTime = 0;
    }
}

void EnemySandBoss::enterEntryDiveGround()
{
    playAnim(0x1B, 0, 0);
    s32 duration = toUInt(getAnimFrameMax());
    mStateTimer.mDuration = duration;
    if (duration == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mStateTimer.mTime = 0;
}

void EnemySandBoss::enterEntryMoveGround()
{
    sead::Vector3f target;
    f32 z;
    mNextPoint = 4;
    Rail* fightRail = mFightRail;
    RailPoint** p = fightRail->mPoints.ptrs();
    RailPoint* railPoint = p && (u32)fightRail->mPoints.mPtrNum > 4 ? p[4] : NULL;
    f32 x = railPoint->mPosition.x;
    f32 y = railPoint->mPosition.y;
    target.z = railPoint->mPosition.z;
    target.x = x;
    target.y = y;
    z = target.z;
    mTargetPosition.x = x;
    mTargetPosition.y = y;
    mTargetPosition.z = z;
    target.y = mPosition.y;
    mMoveDirection.setSub(target, mPosition);
    mMoveDirection.normalize();
}

void EnemySandBoss::enterCreateChildStart()
{
    if ((u8)mStateMachine.mPrevState == cState_Reaction) return;
    if (mPhase == cSandBossPhase_Beam) {
        changeAnim(0xA, 0, 0);
        return;
    }
    changeAnim(0x12, 0, 0);
}
