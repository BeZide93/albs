#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemyMediumAnim.hpp"
#include "Actor/Boss/EnemyMediumState.hpp"
#include "Actor/Boss/LineXZ.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/MediumStunPhase.hpp"
#include "Actor/Enemy/EnemyMediumStick.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyMedium::exitDie(s32 next)
{

}

void EnemyMedium::enterDie()
{
    die(-1);
    sActorMgr->mTable.forEach((void*)&removeMediumMagic, NULL);
    sSoundMgr->stopSpecialBgm();
}

void EnemyMedium::executeWallOut()
{
    f32 rate;
    f32 y;
    u32 duration = mStateTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mStateTimer.mTime;
        if ((s32)time != 0) {
            if (duration <= time) {
                rate = 1.0f;
            } else {
                rate = (f32)(u32)time * mStateTimer.mRate;
                if (rate < 0.5f) goto L25;
            }
            f32 wallHeight = 2.0f;
            y = mStartPosition.y;
            f32 fallRate = (rate - 0.5f) * wallHeight;
            if ((u8)(u16)mArgs[1] != 0) wallHeight = 1.5f;
            mPosition.y = y + wallHeight * (1.0f - fallRate);
            mScale = 1.1f + fallRate * -0.100000024f;
        }
    }
L25:;
    if (getAnim() == 7) {
        u32 duration2 = mStateTimer.mDuration;
        u32 time2 = mStateTimer.mTime;
        if ((s32)time2 == (s32)((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)duration2)) >> 32) >> 1 << 1)) {
            mIsInWall = false;
        } else if (duration2 <= time2) {
            mVelocity.z = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.x = 0.0f;
            playAnimAt(cEnemyMediumAnim_EmergeEnd, -1, 0.0f);
        }
    } else if (isAnimEnd()) {
        mStateMachine.change(3);
    }
}

void EnemyMedium::executeAngryEnd()
{
    if (mAngryEvent.update()) {
        EnemyMedium* main = getMain();
        if (main && (u8)main->mStateMachine.mState != 0x16) main->mStateMachine.change(4);
    }
}

void EnemyMedium::exitHide(s32 next)
{
    enableContact();
    s32 v3 = (u8)(u16)mArgs[1];
    s32 v4 = (u32)v3 < 4 && (u32)v3 >= 2 ? v3 - 2 : -1;
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = (v4 >> 0x1F) + 1 == 0 ? enemyFlags | 7 : enemyFlags | 5;
}

void EnemyMedium::exitWait(s32 next)
{
    mAttacksNext = false;
}

void EnemyMedium::enterHide()
{
    changeAnim(1, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (stick) stick->changeAnim(1, -1);
    disableContact();
    mEnemyFlags &= ~7;
    mIsInWall = false;
    mTargetTiltBackRate = 1.0f;
}

void EnemyMedium::enterStartEventEndWait()
{
    enterWait();
}

void EnemyMedium::enterWait()
{
    if ((u8)mStateMachine.mState == 2) {
        playAnimAt(cEnemyMediumAnim_NpcWait, 0, mStartAnimFrame);
    } else {
        playAnimAt(cEnemyMediumAnim_Wait, -1, 0.0f);
    }
    if ((u8)(u16)mArgs[1] == 0) {
        s32 v5 = (s32)getRandom()->getU32(0xF) + 5;
        mAttackWaitTimer.mDuration = v5;
        if (v5 == 0) {
            mAttackWaitTimer.mRate = 0.0f;
        } else {
            mAttackWaitTimer.mRate = 1.0f / (f32)(u32)v5;
        }
        mAttackWaitTimer.mTime = 0;
    } else {
        mAttackWaitTimer.mDuration = 0;
        mAttackWaitTimer.mRate = 0.0f;
        mAttackWaitTimer.mTime = 0;
    }
    mIsInWall = false;
}

void EnemyMedium::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == 0) {
        if (mLife > 0) {
            MediumStunPhase stunPhase = mStunPhase;
            if (stunPhase == cMediumStunPhase_LimitReached) {
                if (!mIsAngry) {
                    EnemyMedium* main = getMain();
                    if (!main || main->getLifeRate() <= 0.6f) {
                        mStateMachine.change(0x19);
                        goto L45;
                    }
                }
                mStateMachine.change(4);
            L45:;
                if ((u8)(u16)mArgs[1] == 0) return;
            } else {
                if (stunPhase == cMediumStunPhase_Started || mStunPhaseTimer.mDuration > mStunPhaseTimer.mTime) {
                    mStateMachine.change(0x12);
                    return;
                }
                mStateMachine.change(0x13);
            }
            changeCloneStates(cEnemyMediumState_ChantToWall);
            return;
        }
        if (mFlagNums[1] == 0) {
            mStateMachine.change(0x15);
        } else {
            if ((u8)(u16)mArgs[1] == 0) mRequestsEndDemo = true;
            mStateMachine.change(1);
        }
        if ((u8)(u16)mArgs[1] != 0) changeCloneStates(cEnemyMediumState_Hide);
    }
}

void EnemyMedium::executeWallMove()
{
    sead::Vector3f halfDepth2;
    sead::Vector3f halfDepth;
    sead::Vector3f markFront;
    sead::Vector3f markBack;
    sead::Vector3f vector;
    sead::Vector3f effectPosition;
    sead::Vector3f wallNormal;
    sead::Matrix34f effectMatrix;
    f32 x;
    s32 other;
    f32 y;
    f32 z;
    sead::Vector3f* targetCenter = mWallRing.getWallCenter(mMoveTargetWall);
    sead::Vector3f* normal = mWallRing.getNormal(mMoveTargetWall);
    vector.setMul(*normal, 1.0f);
    halfDepth = vector;
    vector.setAdd(*targetCenter, halfDepth);
    markFront = vector;
    vector.setMul(*normal, 1.0f);
    halfDepth2 = vector;
    vector.setSub(*targetCenter, halfDepth2);
    markBack = vector;
    if (mIsOnWall) {
        if ((u32)mWallStuckFrames < 0x3C) {
            f32 movedX = mPrevWallTarget.x - mWallTarget.x;
            f32 movedZ = mPrevWallTarget.z - mWallTarget.z;
            if (!(0.0f < __builtin_sqrtf(movedX * movedX + movedZ * movedZ))) {
                f32 diffX = targetCenter->x - mWallPosition.x;
                f32 diffZ = targetCenter->z - mWallPosition.z;
                if (__builtin_sqrtf(diffX * diffX + diffZ * diffZ) >= 0.5f) goto L78;
                if ((u8)(u16)mArgs[1] != 0) goto L6C;
            } else {
                bool hasCrossed = LineXZ::isCrossing(&mPrevWallTarget, &mWallTarget, &markFront, &markBack);
                if (!hasCrossed) goto L78;
                if ((u8)(u16)mArgs[1] != 0) goto L6C;
            }
            mStateMachine.change(7);
            return;
        }
        if ((u8)(u16)mArgs[1] == 0) {
            mStateMachine.change(0xB);
            return;
        }
    L6C:;
        mStateMachine.change(9);
        return;
    }
L78:;
    if ((u8)(u16)mArgs[1] != 0 && mIsOnWall && !mIsPassChecked) {
        vector.x = flt((s32)getMain());
        vector.y = flt((s32)getClone(0));
        s32 i = 0;
        vector.z = flt((s32)getClone(1));
        for (;;) {
            other = field<s32>(&vector, i * 4);
            if (other != 0 && (u32)other != (u32)(s32)this && field<u8>(other, 0x9AC) != 0 && field<u8>(other, 0x8C0) == 0xA && field<u8>(other, 0xDF1) == 0) {
                f32 x23 = mWallPosition.x - field<f32>(other, 0x988);
                f32 x24 = mWallPosition.z - field<f32>(other, 0x990);
                if (__builtin_sqrtf(x23 * x23 + x24 * x24) < 0.2625f) {
                    bool isTurning = checkChance(0x3C);
                    if (isTurning) break;
                    mIsPassChecked = true;
                    field<u8>(other, 0xDF1) = 1;
                }
            }
            i++;
            if ((u32)i >= 3) goto LBF;
        }
        s32 moveTargetWall = mMoveTargetWall;
        s32 wallSpeed = bits(mWallSpeed);
        mMoveTargetWall = field<s32>(other, 0x914);
        mWallSpeed = field<f32>(other, 0x910);
        field<s32>(other, 0x910) = wallSpeed;
        field<s32>(other, 0x914) = moveTargetWall;
    }
LBF:;
    if (mAfterImageEffect.mEvent) {
        sead::Vector3f* normal7 = mWallRing.getNormal(mWallRing.findNearest(&mWallTarget, NULL));
        f32 x29 = normal7->x;
        y = normal7->y;
        wallNormal.z = normal7->z;
        wallNormal.x = x29;
        wallNormal.y = y;
        vector.y = flt(angleOf(wallNormal));
        vector.z = 0.0f;
        vector.x = 0.0f;
        f32 y2 = mStartPosition.y;
        f32 wallHeight = (u8)(u16)mArgs[1] == 0 ? 2.0f : 1.5f;
        z = mWallPosition.z;
        effectPosition.x = mWallPosition.x;
        effectPosition.y = wallHeight + y2;
        effectPosition.z = z;
        makeMatrixXYZ(&effectMatrix, (s32*)&vector, &effectPosition);
        xlink::EventELink* event = mAfterImageEffect.mEvent;
        if (event) {
            if (event->mId == mAfterImageEffect.mId) event->setMatrix(&effectMatrix);
        }
    }
}

void EnemyMedium::executeWallWait()
{
    f32 x;
    s32 v = (u8)(u16)mArgs[1];
    if (((u32)v >= 4 || (u32)v < 2 || v - 2 < 0) && mStateTimer.mTime >= mStateTimer.mDuration) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        s32 wall = mWallRing.findNearest(&mWallTarget, NULL);
        sead::Vector3f* wallCenter = mWallRing.getWallCenter(wall);
        f32 diffX = wallCenter->x - playerPosition->x;
        f32 diffZ = wallCenter->z - playerPosition->z;
        if (__builtin_sqrtf(diffX * diffX + diffZ * diffZ) <= 7.0f || isMagicActive() || ((u8)(u16)mArgs[1] == 0 && (u32)mWallMoveNum < 2)) {
            if ((u8)(u16)mArgs[1] == 0 && !isMagicActive() && (s32)mStateMachine.mTimer >= 0x64) {
                startWallMove(true);
                return;
            }
        } else {
            if (mEntryWall != wall) {
                mStateMachine.change(0xB);
                return;
            }
            if (!mCanLeaveEntryWall) return;
            mCanLeaveEntryWall = false;
        }
        startWallMove(false);
    }
}
