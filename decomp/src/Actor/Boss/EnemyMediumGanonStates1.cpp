#include "Actor/Boss/EnemyMediumGanonStates1.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonBall.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/MathHermitePivotLookAt.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Interpolation.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/MediumGanonBgm.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006981BC;
extern s32 data_006981C0;
extern s32 data_006981C4;
extern s32 data_006981C8;

void EnemyMediumGanon::exitToWall(s32 next)
{
    mEnemyFlags |= 0xB0;
    setExtraSphere(&sMediumGanonExtraSphereOffset, 0, 2.2f);
    mGravity = getGravity();
    s32 v2 = data_006981BC;
    s32 v3 = data_006981C0;
    mBodyHitDelegate.mOwner = this;
    mBodyHitDelegate.mFunction[0] = v2;
    mBodyHitDelegate.mFunction[1] = v3;
    s32 v4 = data_006981C4;
    s32 v5 = data_006981C8;
    mBodyFilterDelegate.mOwner = this;
    mBodyFilterDelegate.mFunction[0] = v4;
    mBodyFilterDelegate.mFunction[1] = v5;
}

void EnemyMediumGanon::exitWallIn(s32 next)
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    setAlpha(0.0f);
    enableContact();
}

void EnemyMediumGanon::enterToWall()
{
    sead::Vector3f vector;
    f32 x;
    mCameraAddDistance = 0.0f;
    mEvent.mEventCameraParam = 0x2A;
    mEvent.mCameraMode = cBossCameraMode_Delegate;
    mEvent.mCameraDelegate = (BossCameraDelegate*)&mWallCameraDelegate;
    mEvent.start(0, 0, true);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~128;
    Actor* actor = sActorMgr->mTable.findById(mTridentId);
    if (actor) ((StateMachine<ObjMediumGanonTrident>*)((u8*)actor + 0x40C))->change(ObjMediumGanonTrident::cState_Hide);
    playAnim(0x1F, -1, 0);
    playMaterialAnim(3, 0);
    startQuake(0x28, 0.15f, 75.0f);
    mJointCallback.setMode(0);
    vector.setSub(mWallPosition, mWallRing.mCenter);
    mWallRing.castRayFromCenter(angleOf(vector), &mWall);
    mExtraSphereMask &= ~1;
    mWallMoveStart = mPosition;
    mStateTimer.mDuration = 0x5F;
    mStateTimer.mRate = 0.010526316f;
    mStateTimer.mTime = 0;
    mGravity = 0.0f;
    mStep = 0;
}

void EnemyMediumGanon::enterWallIn()
{
    sead::Vector3f vector;
    f32 x;
    disableContact();
    mIsInWall = false;
    mIsFlatMirrored = false;
    s32 v3 = mWallRing.getAngle(mWall) + (s32)(s32)0x80000000;
    mWallOutPosition = mPosition;
    makeVector(&vector, v3, 4.5f);
    vector.y = 0.0f;
    mWallMoveStart.setAdd(vector, mPosition);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStep = 0;
    mWallInTimer.mDuration = 0x1E;
    mWallInTimer.mRate = 0.033333335f;
    mWallInTimer.mTime = 0;
    AnimRequest animRequest(0xB, 0, false);
    mFlatAnimator->play(&animRequest);
    setMediumGanonBgmInWall();
}

void EnemyMediumGanon::executePreHitBall()
{
    f32 x;
    ObjMediumGanonBall* objMediumGanonBall = getBall(0);
    updateRallyMove(true);
    if (objMediumGanonBall) {
        f32 distanceX = mPosition.x - objMediumGanonBall->mPosition.x;
        f32 distanceZ = mPosition.z - objMediumGanonBall->mPosition.z;
        if (4.0f > distanceX * distanceX + distanceZ * distanceZ && !objMediumGanonBall->mHitsGanon) {
            mFloatHeight = 4.0f + -2.0f * objMediumGanonBall->getRallyRate();
            mStateMachine.change(cState_HitBall);
            return;
        }
    }
    s32 anim = getAnim();
    if ((anim == 0x1B || anim == 0x1C || anim == 0x1D) && isAnimEnd()) playAnim(0x18, -1, 0);
}

void EnemyMediumGanon::executeRallyMBall()
{
    f32 x;
    f32 z;
    ObjMediumGanonBall* objMediumGanonBall = getBall(0);
    ObjMediumGanonBall* objMediumGanonBall2 = getBall(1);
    updateRallyMove(true);
    ObjMediumGanonBall* objMediumGanonBall3 = objMediumGanonBall;
    s32 v3 = 0;
    if ((u32)(s32)objMediumGanonBall3 != (u32)v3) {
        objMediumGanonBall3 = objMediumGanonBall2;
        v3 = 0;
    }
    if ((u32)(s32)objMediumGanonBall3 == (u32)v3) {
        if (mIsDodging == 1) {
            mIsDodging = false;
            mStateMachine.change(cState_WarpAway2nd);
            return;
        }
    } else {
        for (s32 i = 0; i < 2; i++) {
            s32 ballIds = 0;
            if (i == 0) {
                ballIds = mBallIds[0];
            } else if (i == 1) {
                ballIds = mBallIds[1];
            }
            Actor* actor = sActorMgr->mTable.findById(ballIds);
            if (actor) {
                f32 x9 = mPosition.x - actor->mPosition.x;
                f32 x10 = mPosition.z - actor->mPosition.z;
                if (4.0f > x9 * x9 + x10 * x10 && field<u8>(actor, 0x511) == 0) {
                    mFloatHeight = 4.0f + ((ObjMediumGanonBall*)actor)->getRallyRate() * -2.0f;
                    if (!mSwingsRight) {
                        changeAnim(0x1C, 2, 0);
                        mSwingsRight = true;
                    } else {
                        changeAnim(0x1D, 2, 0);
                        mSwingsRight = false;
                    }
                    ((ObjMediumGanonBall*)actor)->hitBack();
                    f32 x23 = actor->mVelocity.x;
                    f32 y = actor->mVelocity.y;
                    z = actor->mVelocity.z;
                    mRecoilVelocity.z = z;
                    mRecoilVelocity.x = x23;
                    mRecoilVelocity.y = y;
                    f32 x24 = __builtin_sqrtf(x23 * x23 + y * y + z * z);
                    if (x24 > 0.0f) {
                        f32 x25 = -0.08f / x24;
                        mRecoilVelocity.x = x23 * x25;
                        mRecoilVelocity.y = y * x25;
                        mRecoilVelocity.z = z * x25;
                    }
                    mRecoilRate = 0.96f;
                }
            }
        }
        s32 anim = getAnim();
        if ((anim == 0x1C || anim == 0x1D || anim == 0x1E) && isAnimEnd()) changeAnim(0x18, -1, 0);
    }
    if (mIsHitByBall[0] && mIsHitByBall[1]) mStateMachine.change(cState_ToWall);
}

void EnemyMediumGanon::executeShootMBall()
{
    chaseRate(&mFloatHeight, 4.0f, 0.1f, 0.0f, 0.1f);
    updateRallyMove(true);
    s32 v4 = 0;
    s32 v5 = v4;
    if (getAnim() == 0x1E) {
        if (isAnimFrame(30.0f)) mEvent.shakeCamera(2);
        if (isAnimFrame(80.0f)) {
            v5 = 1;
        } else if (isAnimFrame(110.0f)) {
            v4 = 1;
        }
        if (isAnimEnd() || getAnimFrame() > 125.0f) mStateMachine.change(cState_RallyMBall);
        if (v4 != 0) {
            ObjMediumGanonBall* ball = getBall(0);
            if (ball) ball->shoot();
        }
        if (v5 != 0) {
            ObjMediumGanonBall* ball3 = getBall(1);
            if (ball3) ball3->shoot();
        }
    }
}

void EnemyMediumGanon::executeWallAttack()
{
    s32 animRequest3[23];
    sead::Vector3f toWallPosition;
    sead::Vector3f toPlayer;
    s32 animRequest2[23];
    s32 isPlayerInWall;
    f32 x6;
    f32* walkSinCos;
    f32 stepSpeed;
    f32* trackFrame;
    bool isStep;
    s32 walkPhase;
    f32 runSpeed;
    f32 wallSpeed3;
    u32 time3;
    s32 nextStep;
    f32 wallSpeed;
    f32 x;
    s32 waitFrames;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && sPlayerMgr2->isPlayerScaled()) {
        isPlayerInWall = 1;
    } else {
        isPlayerInWall = 0;
    }
    s32 step = mStep;
    if (step != 0) {
        if (step == 1) {
            u32 time = mStateTimer.mTime;
            if (time < mStateTimer.mDuration) {
                mStateTimer.mTime = (s32)time + 1;
                if (!mHasGuardedArrow) {
                    if (isPlayerInWall == 0 && sActorMgr->countActors(cActorId_ObjFlatLightArrow) == 0) goto L14A;
                    u32 duration = mStateTimer.mDuration;
                    if ((s32)duration != 0) {
                        u32 time2 = mStateTimer.mTime;
                        if ((s32)time2 != 0) {
                            x6 = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
                            goto L8A;
                        }
                    }
                    x6 = 0.0f;
                L8A:;
                    mFlatAnimator->mTracks->mSpeed = hermite(1.0f, 1.0f, 2.0f, 0.0f, x6);
                    toPlayer.setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
                    s32 playerAngle = angleOf(toPlayer);
                    toWallPosition.setSub(mWallPosition, mWallRing.mCenter);
                    s32 angleDiff = playerAngle - angleOf(toWallPosition);
                    s32 sMediumGanonWallAttackRange2 = sMediumGanonWallAttackRange;
                    s32 attackAngle = angleDiff > 0 ? angleDiff - sMediumGanonWallAttackRange2 : angleDiff + sMediumGanonWallAttackRange2;
                    f32* sinCos = &sSinCosTable[((u32)attackAngle >> 0x18) * 4];
                    f32 wallSpeed2 = mWallSpeed;
                    mWallSpeed = wallSpeed2 + ((*sinCos + sinCos[1] * ((f32)(u32)(attackAngle & 0xFFFFFF) * 5.9604645e-8f)) * -0.75f - wallSpeed2) * 0.5f;
                    goto L155;
                }
            }
            mWalkPhase = 0;
            mStateTimer.mDuration = 0x5A;
            mStateTimer.mRate = 0.011111111f;
            mStateTimer.mTime = 0;
            AnimRequest animRequest(1, 0, false);
            mFlatAnimator->play(&animRequest);
            mStep = 2;
            mRunSpeed = 1.25f;
            mWallSpeed = -0.2f;
            if (mIsFlatMirrored) goto L155;
            mWallSpeed = 0.2f;
            goto L155;
        }
        if (step != 2) {
            if (step != 3) goto L155;
            AnimTrack* tracks = mFlatAnimator->mTracks;
            if (!tracks->mIsLoop) {
                f32 frame = tracks->mFrame;
                if (!(tracks->mSpeed >= 0.0f)) {
                    if (frame <= 0.0f) goto L14A;
                } else if (frame == tracks->mEndFrame) {
                    goto L14A;
                }
            }
            chaseRate(&mWallSpeed, 0.0f, 0.05f, 0.0f, 0.05f);
            goto L155;
        }
        walkPhase = sMediumGanonWallAttackPhaseSpeed + mWalkPhase;
        mWalkPhase = walkPhase;
        runSpeed = mRunSpeed;
        walkSinCos = &sSinCosTable[((u32)walkPhase >> 0x18) * 4];
        stepSpeed = (runSpeed * 0.25f - runSpeed) * (walkSinCos[2] + walkSinCos[3] * ((f32)(u32)(walkPhase & 0xFFFFFF) * 5.9604645e-8f) - -1.0f) / 2.0f + runSpeed;
        mRunSpeed = runSpeed + (1.25f - runSpeed) * 0.05f;
        trackFrame = &mFlatAnimator->mTracks->mFrame;
        isStep = AnimTrack::isFramePassed(1.0f, *trackFrame, trackFrame[1], trackFrame[3]);
        if (isStep) mWalkPhase = 0;
        if (!mIsFlatMirrored) stepSpeed = -stepSpeed;
        if (isPlayerInWall == 0) {
            if (sPlayerMgr2 && sPlayerMgr2->isPlayerState(0x6A)) goto L14A;
            if ((s32)(mStateTimer.mDuration - mStateTimer.mTime) > 0x28) {
                mStateTimer.mDuration = 0x28;
                mStateTimer.mRate = 0.025f;
                mStateTimer.mTime = 0;
            }
        }
        wallSpeed3 = mWallSpeed;
        mWallSpeed = wallSpeed3 + (stepSpeed - wallSpeed3) * 0.5f;
        time3 = mStateTimer.mTime;
        if (time3 < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time3 + 1;
            goto L155;
        }
        new (((AnimRequest*)animRequest3)) AnimRequest(0xA, 0, false);
        mFlatAnimator->play(((AnimRequest*)animRequest3));
        playSEAt("SE_MediumGanonFlat_BRAKE", &mWallPosition, NULL);
        nextStep = 3;
        goto L135;
    L14A:;
        mStateMachine.change(cState_WallWait2);
        return;
    }
    wallSpeed = mWallSpeed;
    x = wallSpeed + -wallSpeed * 0.125f;
    mWallSpeed = x;
    if (x >= 0.1f) goto L155;
    mWallSpeed = 0.0f;
    new (((AnimRequest*)animRequest2)) AnimRequest(9, 0, false);
    mFlatAnimator->play(((AnimRequest*)animRequest2));
    waitFrames = (s32)sPadMgr->mRandom.getU32(0x3C) + 0x5A;
    mStateTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    nextStep = 1;
    mStateTimer.mTime = 0;
L135:;
    mStep = nextStep;
L155:;
    mVelocity.y = 0.0f;
}
