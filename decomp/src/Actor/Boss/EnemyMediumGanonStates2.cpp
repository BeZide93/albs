#include "Actor/Boss/EnemyMediumGanonStates2.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonBallStates.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Object/CastToFlatLightArrow.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjFlatLightArrow.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersAreaCameraOffset.hpp"
#include "Types.hpp"

void EnemyMediumGanon::exitRallyWait(s32 next)
{
    mGravity = getGravity();
}

void EnemyMediumGanon::exitShootBall(s32 next)
{
    mGravity = getGravity();
}

void EnemyMediumGanon::exitWallWait2(s32 next)
{
    mIsInWall = false;
    enableContact();
    mEnemyFlags |= 7;
}

void EnemyMediumGanon::enterAppear1st()
{
    mFlags |= 2;
    mCameraStep = 0;
    mEvent.mCameraMode = cBossCameraMode_Delegate;
    mEvent.mCameraDelegate = (BossCameraDelegate*)&mAppearCameraDelegate;
    mEvent.setActorsActive(cActorId_ObjMediumGanonTrident);
    mEvent.startEntry(30, 30);
    mStep = 0;
    mStateTimer.start(0);
    playAnim(2, 0, false);
    playMaterialAnim(1, false);
    setMaterialAnimFrame(0.0f);
    setMaterialAnimSpeed(0.0f);
    mEnemyFlags |= 0x200;
}

void EnemyMediumGanon::enterAppear2nd()
{
    mFlags |= 2;
    mCameraStep = 0;
    mEvent.mCameraMode = cBossCameraMode_Delegate;
    mEvent.mCameraDelegate = (BossCameraDelegate*)&mAppearCameraDelegate;
    mEvent.mCameraEvent->mPriority = 12;
    mEvent.setActorsActive(cActorId_ObjMediumGanonTrident);
    mEvent.startEntry(0, 30);
    mEvent.mCanInterrupt = true;
    mStep = 0;
    mStateTimer.start(0);
    playAnim(26, 0, false);
    changeMaterialAnim(2, false);
    mEnemyFlags |= 0x200;
    startQuake(250, 0.15f, 100.0f);
}

void EnemyMediumGanon::enterRallyWait()
{
    f32 x;
    f32 x14;
    s32 v11;
    setShapeAttribute(mBodyShape, 7, 0, 1);
    setShapeAttribute(mBody2Shape, 7, 0, 1);
    changeHitAttr(mGuardHitAttr);
    disableAttack();
    mEnemyFlags |= 0x87;
    changeAnim(0x18, -1, 0);
    changeMaterialAnim(2, false);
    mEnemyFlags |= 0x200;
    s8 prevState = mStateMachine.mPrevState;
    if (prevState == 1) {
        x14 = 0.016666668f;
        v11 = 0;
        mStateTimer.mDuration = 0x3C;
    } else {
        if (prevState == 0xA || prevState == 32) {
            mFloatRate = 0.0f;
            mCameraAddDistance = 0.0f;
        }
        v11 = 0;
        x14 = 0.033333335f;
        mStateTimer.mDuration = 0x1E;
    }
    mStateTimer.mRate = x14;
    mStateTimer.mTime = v11;
    mGravity = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyMediumGanon::enterShootBall()
{
    sead::Vector3f vector;
    s32 b14;
    f32 x;
    setShapeAttribute(mBodyShape, 7, 0, 1);
    setShapeAttribute(mBody2Shape, 7, 0, 1);
    changeHitAttr(mGuardHitAttr);
    disableAttack();
    mEnemyFlags |= 0x87;
    mSwingsRight = true;
    changeAnim(0x1B, -1, 0);
    mStateTimer.mDuration = 0xB4;
    mStateTimer.mRate = 0.0055555557f;
    mStateTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 tridentJoint = mTridentJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[tridentJoint];
    vector.x = matrix34f->m[0][3];
    vector.y = matrix34f->m[1][3];
    vector.z = matrix34f->m[2][3];
    vector.y = mPosition.y + 0.55f;
    b14 = mId;
    spawnMediumGanonBall(&vector, &b14, mPhase, 0);
    mIsHitByBall[0] = false;
    mIsHitByBall[1] = false;
    mFloatHeight = 2.0f;
    mGravity = 0.0f;
}

void EnemyMediumGanon::enterWallWait2()
{
    mIsInWall = true;
    disableContact();
    mEnemyFlags &= ~7;
    if ((u8)mStateMachine.mPrevState == cState_WallAttack) {
        mStep = 1;
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!sPlayerMgr2 || !sPlayerMgr2->isPlayerState(0x6A)) mIsFlatMirrored = !mIsFlatMirrored ? 1 : 0;
        AnimRequest animRequest(1, 0, false);
        mFlatAnimator->play(&animRequest);
        mStateTimer.mDuration = 0x1E;
        mStateTimer.mRate = 0.033333335f;
        mStateTimer.mTime = 0;
        return;
    }
    s32 v5 = (s32)sPadMgr->mRandom.getU32(0x1FE) + 0x5A;
    mStateTimer.mDuration = v5;
    if (v5 == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)v5;
    }
    mStateTimer.mTime = 0;
    mIsFlatMirrored = true;
    mWallSpeed = 0.0f;
    mStep = 0;
    unkC24 = 0;
    AnimRequest animRequest2(1, 0, false);
    mFlatAnimator->play(&animRequest2);
}

void EnemyMediumGanon::executeWallWaitFirst()
{
    sead::Vector3f toWallPosition;
    sead::Vector3f toWallPosition4;
    s32 isPlayerInWall;
    f32 x;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && sPlayerMgr2->isPlayerScaled()) {
        isPlayerInWall = 1;
    } else {
        isPlayerInWall = 0;
    }
    updateWaitAngle(false);
    toWallPosition4.setSub(mWallPosition, mWallRing.mCenter);
    s32 wallAngle = angleOf(toWallPosition4);
    toWallPosition.setSub(*Actor::getPlayerPosition(), mWallRing.mCenter);
    s32 angleDiff = angleOf(toWallPosition) - wallAngle;
    s32 anim = mFlatAnimator->mTracks->mAnim;
    if (mHasGuardedArrow == 1) {
        mArrowGuardTimer.mDuration = 0x104;
        mArrowGuardTimer.mRate = 0.0038461538f;
        mArrowGuardTimer.mTime = 0;
        mStep = 1;
        mWallSpeed = mIsFlatMirrored ? -0.03f : 0.03f;
    }
    s32 walkPhase = sMediumGanonWallWalkPhaseSpeed + mWalkPhase;
    mWalkPhase = walkPhase;
    f32* sinCos = &sSinCosTable[((u32)walkPhase >> 0x18) * 4];
    f32 wallSpeed = -0.043750003f * (sinCos[2] + sinCos[3] * ((f32)(u32)(walkPhase & 0xFFFFFF) * 5.9604645e-8f) - -1.0f) / 2.0f + 0.175f;
    if (anim == 6) {
        Animator* flatAnimator = mFlatAnimator;
        wallSpeed = 0.0f;
        AnimTrack* tracks = flatAnimator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) goto L7C;
            } else if (frame != tracks->mEndFrame) {
                goto L7C;
            }
            AnimRequest animRequest(0, 0, false);
            mFlatAnimator->play(&animRequest);
            goto L8E;
        }
    L7C:;
        f32* trackFrame = &flatAnimator->mTracks->mFrame;
        bool isHitFrame = AnimTrack::isFramePassed(14.0f, *trackFrame, trackFrame[1], trackFrame[3]);
        if (isHitFrame && isPlayerInWall != 0) {
            sPlayerMgr2->forceOutOfWall(-8);
            mVsCameraTimer.mDuration = 0;
            mVsCameraTimer.mRate = 0.0f;
            mVsCameraTimer.mTime = 0;
        }
    }
L8E:;
    s32 step = mStep;
    if (step == 0) {
        if (isPlayerInWall == 0) {
            u32 time = mStateTimer.mTime;
            if (mStateTimer.mDuration > time) {
                mStateTimer.mTime = (s32)time + 1;
            } else {
                s32 turnFrames = (s32)sPadMgr->mRandom.getU32(0x1FE) + 0x5A;
                mStateTimer.mDuration = turnFrames;
                if (turnFrames == 0) {
                    mStateTimer.mRate = 0.0f;
                } else {
                    mStateTimer.mRate = 1.0f / (f32)(u32)turnFrames;
                }
                mStateTimer.mTime = 0;
                mIsFlatMirrored = !mIsFlatMirrored ? 1 : 0;
            }
        } else {
            mIsFlatMirrored = angleDiff < 0 ? 1 : 0;
            if ((angleDiff ^ angleDiff >> 0x1F) - (angleDiff >> 0x1F) < sMediumGanonFirstWallAttackRange && anim != 6) {
                mWallSpeed = 0.3f;
                if (!mIsFlatMirrored) mWallSpeed = -0.3f;
                AnimRequest animRequest3(6, 0, false);
                mFlatAnimator->play(&animRequest3);
                playSEAt("SE_MediumGanonFlat_ATTACK", &mWallPosition, NULL);
            }
        }
        if (!mIsFlatMirrored) wallSpeed = -wallSpeed;
        chaseRate(&mWallSpeed, wallSpeed, 0.25f, 0.0f, 0.01f);
    } else if (step == 1) {
        Animator* flatAnimator2 = mFlatAnimator;
        s32 anim2 = flatAnimator2->mTracks->mAnim;
        if (anim2 == 3 || anim2 == 5) {
            AnimTrack* tracks2 = flatAnimator2->mTracks;
            if (!tracks2->mIsLoop) {
                f32 frame2 = tracks2->mFrame;
                if (!(tracks2->mSpeed >= 0.0f)) {
                    if (!(frame2 <= 0.0f)) goto L12A;
                } else if (frame2 != tracks2->mEndFrame) {
                    goto L12A;
                }
                AnimRequest animRequest2(4, 0, false);
                mFlatAnimator->play(&animRequest2);
            }
        }
    L12A:;
        ObjFlatLightArrow* objFlatLightArrow = castToFlatLightArrow(sActorMgr->mTable.findById(mGuardedArrowId));
        if (mArrowGuardTimer.mTime <= 0xFA) {
            if (objFlatLightArrow) {
                f32 arrowX = objFlatLightArrow->mPosition.x - mWallPosition.x;
                f32 arrowY = objFlatLightArrow->mPosition.y - mWallPosition.y;
                f32 arrowZ = objFlatLightArrow->mPosition.z - mWallPosition.z;
                chaseRate(&mGuardedArrowSpeed, (0.25f + (__builtin_sqrtf(arrowX * arrowX + arrowY * arrowY + arrowZ * arrowZ) - 2.5f) * 3.5f) * mWallSpeed, 0.5f, 0.0f, 0.5f);
                objFlatLightArrow->mBalanceSpeed = mGuardedArrowSpeed;
                objFlatLightArrow->mBalanceSpeedY = 0.0f;
                playSENum("SE_MediumGanonFLAT_GARD_FX", &mWallPosition, 0, NULL);
            }
        } else {
            chaseRate(&mWallSpeed, 0.0f, 0.1f, 0.0f, 0.01f);
            if (objFlatLightArrow) reflectArrow(objFlatLightArrow);
        }
        u32 time2 = mArrowGuardTimer.mTime;
        if (time2 < mArrowGuardTimer.mDuration) {
            mArrowGuardTimer.mTime = (s32)time2 + 1;
        } else {
            mArrowGuardTimer.mDuration = 0x104;
            mArrowGuardTimer.mRate = 0.0038461538f;
            mArrowGuardTimer.mTime = 0;
            AnimRequest animRequest4(0, 0, false);
            mFlatAnimator->play(&animRequest4);
            mStep = 0;
        }
    }
    mVelocity.y = 0.0f;
}

void EnemyMediumGanon::exitPreHitBall(s32 next)
{
    mGravity = getGravity();
}

void EnemyMediumGanon::exitRallyMBall(s32 next)
{
    mGravity = getGravity();
}

void EnemyMediumGanon::exitShootMBall(s32 next)
{
    mGravity = getGravity();
}

void EnemyMediumGanon::exitWallAttack(s32 next)
{
    mIsInWall = false;
    enableContact();
    mEnemyFlags |= 7;
}

void EnemyMediumGanon::enterPreHitBall()
{
    mEnemyFlags |= 0x87;
    mStateTimer.mDuration = 0x1E;
    mStateTimer.mRate = 0.033333335f;
    mStateTimer.mTime = 0;
    s32 anim = getAnim();
    if (anim != 0x1B && anim != 0x1C && anim != 0x1D) playAnim(0x18, -1, 0);
    mGravity = 0.0f;
}

void EnemyMediumGanon::enterRallyMBall()
{
    mEnemyFlags |= 0x87;
    mStateTimer.mDuration = 0x1E;
    mStateTimer.mRate = 0.033333335f;
    mStateTimer.mTime = 0;
    s32 anim = getAnim();
    if (anim != 0x1E && anim != 0x1C && anim != 0x1D) playAnim(0x18, -1, 0);
    mGravity = 0.0f;
}

void EnemyMediumGanon::enterShootMBall()
{
    s32 b101c;
    sead::Vector3f vector;
    s32 b1c;
    f32 x;
    setShapeAttribute(mBodyShape, 7, 0, 1);
    setShapeAttribute(mBody2Shape, 7, 0, 1);
    changeHitAttr(mGuardHitAttr);
    disableAttack();
    mEnemyFlags |= 0x87;
    mSwingsRight = true;
    changeAnim(0x1E, -1, 0);
    mStateTimer.mDuration = 0xFFFF;
    mStateTimer.mRate = 0.000015259022f;
    mStateTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 tridentJoint = mTridentJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[tridentJoint];
    vector.x = matrix34f->m[0][3];
    vector.y = matrix34f->m[1][3];
    vector.z = matrix34f->m[2][3];
    vector.y = mPosition.y + 0.55f;
    b1c = mId;
    spawnMediumGanonMultiBall(&vector, &b1c, mPhase, 0);
    b101c = mId;
    spawnMediumGanonMultiBall(&vector, &b101c, mPhase, 1);
    mIsHitByBall[0] = false;
    mIsHitByBall[1] = false;
    mFloatHeight = 2.0f;
    mGravity = 0.0f;
}

void EnemyMediumGanon::enterWallAttack()
{
    mIsInWall = true;
    disableContact();
    mEnemyFlags &= ~7;
    mStep = 0;
    AnimRequest animRequest(0, 0, false);
    mFlatAnimator->play(&animRequest);
}
