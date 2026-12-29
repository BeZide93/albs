#include "Actor/Boss/EnemySandBossParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossDieStep.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/EnemySandBoss.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/SandBossPhase.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

extern f32 data_00698ED4;
extern f32 data_00698ED8;
extern u8 data_00698EDC[];
extern s32 data_00698EE4;
extern s32 data_00698EE8;
extern s32 data_00698EEC;
extern s32 data_00698EF0;
extern s32 data_00698EF4;
extern s32 data_00698EF8;

void EnemySandBoss::init()
{

}

bool EnemySandBoss::preCalc()
{
    return Actor::preCalc();
}

void EnemySandBoss::executeAppear()
{
    f32 progress;
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        bool hasAnimEnded = isAnimEnd();
        if (hasAnimEnded) mStateMachine.change(cState_AppearEnd);
    }
    u32 duration = mStateTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time2 = mStateTimer.mTime;
        if ((s32)time2 != 0) {
            progress = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
            goto L22;
        }
    }
    progress = 0.0f;
L22:;
    if (progress > 0.0f) setAnimSpeed(1.0f);
    s32 remainingFrames = mStateTimer.mDuration - mStateTimer.mTime;
    if (remainingFrames <= 1) remainingFrames = 1;
    f32 y = mPosition.y;
    mPosition.y = y + (mUpperHeight - y) * (1.0f / (f32)remainingFrames);
}

void EnemySandBoss::executeCharge()
{
    f32 animSpeed_ = getAnimSpeed();
    s32 remainingFrames = mStateTimer.mDuration - mStateTimer.mTime;
    if (remainingFrames <= 1) remainingFrames = 1;
    setAnimSpeed(animSpeed_ + (2.5f - animSpeed_) * (1.0f / (f32)remainingFrames));
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_BeamStart);
    }
}

void EnemySandBoss::postCalc(s32 result)
{
    sead::Vector3f focus;
    if (!mHasEndedRoaming) {
        EnemyBase::postCalc(result);
        return;
    }
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 2 && state != 3 && state != 4) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && !sPlayerMgr2->isPlayerScaled()) {
            CameraMgr* sCameraMgr2 = sCameraMgr;
            if (!sCameraMgr2) return;
            MainCamera* camera = sCameraMgr2->mCamera;
            if (camera) {
                focus = mPosition;
                focus.y = mStartPosition.y + 4.5f;
                camera->addFocus(&focus, 1);
            }
        }
        EnemyBase::postCalc(result);
    }
}

void EnemySandBoss::updateAngle()
{
    sead::Vector3f toPlayer3;
    sead::Vector3f toPlayer2;
    sead::Vector3f toPlayer;
    f32 x;
    u32 time;
    bool turnsBeamBack;
    f32 distanceRate;
    f32 x19;
    f32 y;
    f32 z;
    f32 speedRate;
    s32 angle;
    s32 turn;
    mAngleSpeed = 0;
    switch ((u8)mStateMachine.mState) {
    case 1: case 2: case 3: case 4: case 21:
        chase(&mAngle, 0, 0x2222222);
        return;
    case 5: case 8: case 9: case 17: case 19:
        break;
    case 10:
        if ((s32)mStateTimer.mTime != 0) return;
        break;
    case 12:
        time = mStateTimer.mTime;
        if ((s32)time == 0x3C) {
            toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
            s32 angleToPlayer = angleOf(toPlayer2);
            if (mAngle - angleToPlayer > 0) {
                mTurnsBeamBack = true;
            } else {
                mTurnsBeamBack = false;
            }
            return;
        }
        if (time <= 0x3C) return;
        toPlayer3.setSub(*Actor::getPlayerPosition(), mPosition);
        x19 = toPlayer3.x;
        y = toPlayer3.y;
        z = toPlayer3.z;
        turnsBeamBack = mTurnsBeamBack;
        distanceRate = (x19 * x19 + y * y + z * z) * 0.01f;
        if (distanceRate > 1.0f) distanceRate = 1.0f;
        speedRate = 1.0f - distanceRate;
        if (speedRate < 0.6f) speedRate = 0.6f;
        angle = mAngle;
        turn = toInt((f32)sSandBossBeamTurnSpeed * speedRate);
        mAngle = turnsBeamBack ? angle - turn : turn + angle;
        return;
    case 0: case 6: case 7: case 11: case 13: case 14: case 15: case 16: case 18: case 20: default:
        return;
    }
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 targetAngle = angleOf(toPlayer);
    mAngleSpeed = toInt((f32)(targetAngle - mAngle) * 0.05f);
}

void EnemySandBoss::updateBeam()
{
    sead::Vector3f vector2;
    sead::Vector3f offset2;
    sead::Vector3f vector;
    sead::Vector3f beamStart;
    sead::Vector3f beamEnd;
    sead::Vector3f direction;
    sead::Vector3f offset;
    sead::Matrix34f matrix;
    f32 y;
    f32 z;
    f32 x;
    if ((u8)mStateMachine.mState == cState_Beam) {
        makeMatrix(&matrix, mBeamPitch, mAngle, &mRotorPosition);
        direction.x = matrix.m[0][1];
        direction.y = matrix.m[1][1];
        direction.z = matrix.m[2][1];
        s32 remainingFrames = mBeamTimer.mDuration - mBeamTimer.mTime;
        if (remainingFrames <= 1) remainingFrames = 1;
        f32 beamLength = mBeamLength;
        mBeamLength = beamLength + (10.0f - beamLength) * (1.0f / (f32)remainingFrames);
        beamStart = mRotorPosition;
        offset.setMul(direction, 1.5f);
        vector = offset;
        beamStart.setAdd(beamStart, vector);
        beamEnd = mRotorPosition;
        offset2.setMul(direction, mBeamLength);
        vector2 = offset2;
        beamEnd.setAdd(beamEnd, vector2);
        s32 capsule = (s32)((u8*)mBeamShape + 0x58);
        f32 x19 = beamEnd.x;
        y = beamEnd.y;
        z = beamEnd.z;
        f32 y2 = beamStart.y;
        f32 z2 = beamStart.z;
        field<f32>(capsule, 0x0) = beamStart.x;
        field<f32>(capsule, 0x4) = y2;
        field<f32>(capsule, 0x8) = z2;
        field<f32>(capsule, 0xC) = x19;
        field<f32>(capsule, 0x10) = y;
        field<f32>(capsule, 0x14) = z;
        field<f32>(capsule, 0x18) = 1.3f;
        mBeamShape->update();
        u32 time = mBeamTimer.mTime;
        if (time < mBeamTimer.mDuration) mBeamTimer.mTime = (s32)time + 1;
    }
}

void EnemySandBoss::updateHittable(s32 state)
{
    f32 progress;
    s32 newFlags;
    s32 enemyFlags = mEnemyFlags;
    if (state != 0xF && state != 0x11) {
        if (state == 0x13) {
            u32 duration = mStateTimer.mDuration;
            if ((s32)duration != 0) {
                u32 time = mStateTimer.mTime;
                if ((s32)time != 0) {
                    progress = duration <= time ? 1.0f : (f32)(u32)time * mStateTimer.mRate;
                    goto L16;
                }
            }
            progress = 0.0f;
        L16:;
            if (!(progress > 0.0f)) goto L19;
        }
        newFlags = enemyFlags | 128;
        goto L1A;
    }
L19:;
    newFlags = enemyFlags & ~128;
L1A:;
    mEnemyFlags = newFlags;
    if (!mHasEndedRoaming) mEnemyFlags &= ~128;
}

void EnemySandBoss::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)damage->mKind == 0x12) {
        if (mPhase == cSandBossPhase_Beam) {
            playAnim(0xD, 0, 0);
        } else {
            playAnim(0x11, 0, 0);
        }
        mDivesAfterReaction = true;
    }
}

void EnemySandBoss::updateKnockBackAnim(s32 state)
{
    switch (state - 6) {
    case 0: case 1: case 3: case 4: case 5: case 7: case 9: case 10: case 13: case 14:
        break;
    case 2:
        if (mPhase == cSandBossPhase_Beam) goto L24;
        goto L21;
    case 6:
        if (mStateTimer.mTime > 0x3C) goto L24;
        break;
    case 8: case 11: case 12: default:
        if (mPhase == cSandBossPhase_Beam) goto L24;
        goto L21;
    }
    setKnockBackAnim(-1, 0, 0x7FFF);
    return;
L24:;
    setKnockBackAnim(0xD, 0, 0x7FFF);
    return;
L21:;
    setKnockBackAnim(0x11, 0, 0x7FFF);
}

EnemyReactionKind EnemySandBoss::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s8 state = mStateMachine.mState;
    s32 v = state;
    s32 v2 = 0xF;
    if (v != v2) {
        v = state;
        v2 = 16;
    }
    if (v == v2 && mLife <= 0) {
        setLife(1);
        mRestoresLife = true;
    }
    s32 v4 = (u8)reaction - 0xE;
    s32 v5 = (u8)reaction;
    s32 v6 = 0x1E;
    s16 life = mLife;
    if (v5 != v6) {
        v5 = v4;
        v6 = 3;
    }
    s8 kind = damage->mKind;
    if (life <= 0 && ((u32)v5 <= (u32)v6 ? 1 : 0) != 0) {
        mEnemyFlags |= 0x4000;
        mBossEvent.startDie();
        return cRT_None;
    }
    SandBossPhase phase = mPhase;
    if (phase == cSandBossPhase_Dive || phase == cSandBossPhase_CreateChild) {
        if (!mIsHurt) {
            s8 state2 = mStateMachine.mState;
            if (state2 != 0xF && state2 != 16 && state2 != 0x13 && state2 != 0x14 && damage->mDamage != 0) {
                mIsHurt = true;
                mHurtTimer.mDuration = 0x64;
                mHurtTimer.mRate = 0.01f;
                mHurtTimer.mTime = 0;
            }
        } else {
            u32 time = mHurtTimer.mTime;
            if (mHurtTimer.mDuration <= time) return (EnemyReactionKind)33;
            mHurtTimer.mTime = (s32)time + 1;
        }
    }
    if ((u8)reaction == 0x1E || (u32)v4 <= 3) {
        s16 life2 = mLife;
        if (life2 > 0) {
            s8 state7 = mStateMachine.mState;
            if (state7 == 0x17) {
                s32 roundStartLife = mRoundStartLife;
                if (roundStartLife - life2 >= 0x78) {
                    setLife(roundStartLife - 0x78);
                    return (EnemyReactionKind)33;
                }
            }
            s32 v9 = state7;
            s32 v10 = 0xF;
            if (v9 != v10) {
                v9 = state7;
                v10 = 16;
            }
            if (v9 == v10) return cRT_ZeroKnockBack;
            goto L64;
        }
    }
    if (kind == 0xA || kind == 9) {
        showHit(mHit, 0xC, 1, 1);
        return (EnemyReactionKind)33;
    }
    if (kind == 16) {
        s8 state3 = mStateMachine.mState;
        if (state3 == 0xF || state3 == 16) return cRT_ZeroKnockBack;
    } else {
        if (kind != 2) {
            if (reaction == cRT_DalianFaint) {
                s8 state5 = mStateMachine.mState;
                if (state5 != 0xF && state5 != 16 && state5 != 0x13) goto L64;
            } else {
                if (reaction == cRT_Launch) {
                    s8 state6 = mStateMachine.mState;
                    if (state6 != 0xF && state6 != 16) goto L64;
                    return cRT_ZeroKnockBack;
                }
                if (reaction != cRT_AttackBack) return reaction;
            }
            return cRT_None;
        }
        s8 state4 = mStateMachine.mState;
        if (state4 == 0xF || state4 == 16) return cRT_ZeroKnockBack;
    }
L64:;
    playSE(sead::SafeString("SE_EN_DAMAGE_VOICE_EnemySandBoss"), NULL);
    return cRT_ZeroKnockBack;
}

void EnemySandBoss::startDie()
{
    mStateMachine.change(cState_Die);
}

bool EnemySandBoss::onCollide(ContactInfo* contact)
{
    return EnemyBase::onCollide(contact);
}

void EnemySandBoss::calc()
{
    s32 newFlags;
    s16 life = mLife;
    if (life > 0x7A) {
        if (life <= 0xF4) mPulseKind = 1;
    } else {
        mPulseKind = life <= 0 ? 0 : 2;
    }
    if (mIsHurt) {
        u32 time = mHurtTimer.mTime;
        if (mHurtTimer.mDuration > time) mHurtTimer.mTime = (s32)time + 1;
    }
    updateAngle();
    s16 life2 = mLife;
    if ((u32)(life2 - 0x1CC) < 0x64) {
        mPhase = cSandBossPhase_CreateChild;
    } else if ((u32)life2 >= 0x1CC) {
        mPhase = cSandBossPhase_Dive;
    } else if (mPhase != cSandBossPhase_Beam && !mChangesPhase) {
        mChangesPhase = true;
        s8 state = mStateMachine.mState;
        if (state != 0xF && state != 16 && state != 0x17 && state != 0x18) mStateMachine.changeTo(cState_DiveGroundStart);
    }
    bool v5 = updateDamage();
    if (!v5) return;
    s8 state2 = mStateMachine.mState;
    if (state2 != 0x17 && state2 != 0x18 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    if (mIsHurt && mHurtTimer.mDuration <= mHurtTimer.mTime) {
        s8 state3 = mStateMachine.mState;
        if (state3 != 0xF && state3 != 16 && state3 != 0x17) {
            mIsHurt = false;
            mStateMachine.changeTo(cState_DiveGroundStart);
        }
    }
    if (!mHasEndedRoaming && mFlagNums[1] != 0 && isFlagOn(1)) {
        mStateMachine.change(cState_Stay);
        mHasEndedRoaming = true;
    }
    s32 state4 = (u8)mStateMachine.mState;
    if (state4 == 0x13) {
        enableAttack();
    } else {
        disableAttack();
    }
    if (!mHasEndedRoaming) disableAttack();
    updateHittable(state4);
    switch (state4 - 5) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 15: case 18:
        newFlags = mEnemyFlags | 0x30;
        break;
    case 11: case 12: case 13: case 14: case 16: case 17: default:
        newFlags = mEnemyFlags & ~0x30;
        break;
    }
    mEnemyFlags = newFlags;
    updateKnockBackAnim(state4);
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
    updateBeam();
}

void EnemySandBoss::executeDie()
{
    if (getAnim() == 0x16 && isAnimEnd()) playAnim(0x17, -1, 0);
    mBossEvent.updateDie();
    if (mBossEvent.mExplosionTimer.mTime >= mBossEvent.mExplosionTimer.mDuration) mEnemyFlags &= ~3;
    if (mBossEvent.mDieStep == cBossDieStep_Done) mEnemyFlags |= 0x2000;
}

void EnemySandBoss::executeBeam()
{
    f32 x;
    s32 rotorJoint = mRotorJoint;
    sead::Matrix34f* rotorMatrix = &mModel->mSkeletonState->mMatrices[rotorJoint];
    mRotorPosition.x = rotorMatrix->m[0][3];
    mRotorPosition.y = rotorMatrix->m[1][3];
    mRotorPosition.z = rotorMatrix->m[2][3];
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_BeamEnd);
}

void EnemySandBoss::executeStay()
{
    if (mFlagNums[0] != 0 && isFlagOn(0)) {
        mBossEvent.mCameraMode = cBossCameraMode_Target;
        mBossEvent.mCameraTarget = &mCameraTarget;
        mBossEvent.startEntry(-1, -1);
        mStateMachine.change(cState_EntryMoveGround);
    }
}

void EnemySandBoss::executeStun()
{
    if (mRoundStartLife - mLife >= 0x78) mStateMachine.change(cState_DiveGroundStart);
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_DiveGroundStart);
    }
}

void EnemySandBoss::executeWait()
{
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        if (mPhase == cSandBossPhase_Dive) {
            mStateMachine.change(cState_DiveGroundStart);
            return;
        }
        mStateMachine.change(cState_CreateChildStart);
    }
}

EnemySandBoss::EnemySandBoss(ActorParam* param)
    : EnemyBase(param, &sEnemySandBossParam), mBossEvent(this, true)
{
    s32 b58;
    s32 b3c;
    f32 z;
    s32 lastHeap;
    void* rail;
    void* rail2;
    mAnimHeap.mHeap = NULL;
    mStateMachine.mOwner = NULL;
    mPhase = cSandBossPhase_Dive;
    f32 x = data_00698ED4;
    f32 x2 = data_00698ED8;
    (f32&)mBossEvent.mDieFunction[0] = x;
    (f32&)mBossEvent.mDieFunction[1] = x2;
    mBeamShape = NULL;
    mBeamAttack = NULL;
    mWallShape = createShape(2);
    mWallBody = new CollisionBody();
    mFightRail = NULL;
    mRoamRail = NULL;
    mFightPointNum = 0;
    mPoint = 0;
    mNextPoint = 0;
    mTargetPosition = *&sead::Vector3f::zero;
    mMoveDirection = *&sead::Vector3f::zero;
    unkA2C = 0.0f;
    unkA30 = 0.0f;
    unkA34 = 0.0f;
    mRotorJoint = 0;
    mRotorPosition = *&sead::Vector3f::zero;
    mBeamPitch = 0x40000000;
    mBeamLength = 0.0f;
    mBeamHitAttr = NULL;
    mUpperHeight = 0.0f;
    mLowerHeight = 0.0f;
    f32 x11 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mCameraTarget.z = sead::Vector3f::zero.z;
    mCameraTarget.x = x11;
    mCameraTarget.y = y;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mHurtTimer.mTime = 0;
    mHurtTimer.mDuration = 0;
    mHurtTimer.mRate = 1.0f;
    mBeamTimer.mTime = 0;
    mBeamTimer.mDuration = 0;
    mBeamTimer.mRate = 1.0f;
    mChildArea.mMin.x = 3.40282347e38f;
    mChildArea.mMin.y = 3.40282347e38f;
    mChildArea.mMin.z = 3.40282347e38f;
    mChildArea.mMax.x = -3.40282347e38f;
    mChildArea.mMax.y = -3.40282347e38f;
    mChildArea.mMax.z = -3.40282347e38f;
    mStartBodyOffset = mBodyOffset;
    mRoundStartLife = 0;
    mCreatedChildNum = 0;
    mHandJoint = 0;
    copy<2>((void*)mBeamDelegate.mFunction, (void*)data_00698EDC);
    mBeamDelegate.mOwner = this;
    s32 v3 = data_00698EE4;
    s32 v4 = data_00698EE8;
    mHurtDelegate.mOwner = this;
    mHurtDelegate.mFunction[0] = v3;
    mHurtDelegate.mFunction[1] = v4;
    s32 v5 = data_00698EEC;
    s32 v6 = data_00698EF0;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v5;
    mCollideDelegate.mFunction[1] = v6;
    s32 v7 = data_00698EF4;
    s32 v8 = data_00698EF8;
    mFilterDelegate.mOwner = this;
    mFilterDelegate.mFunction[0] = v7;
    mFilterDelegate.mFunction[1] = v8;
    mIsHurt = false;
    mHasEndedRoaming = false;
    mRestoresLife = false;
    mChangesPhase = false;
    mThrowsRight = false;
    mTurnsBeamBack = false;
    mDivesAfterReaction = false;
    bool isErased = param->isEraseFlagOn();
    if (!isErased) {
        f32 x12 = mPosition.x;
        f32 y2 = mPosition.y;
        z = mPosition.z;
        f32 x13 = getShapeHalfSize(0, 1) + y2;
        sead::Vector3f* vector3f = &mWallShape->mPosition;
        vector3f->x = x12;
        vector3f->y = x13;
        vector3f->z = z;
        mWallShape->update();
        mWallBody->mShape = mWallShape;
        b3c = mId;
        mWallBody->setOwner(&b3c);
        mWallBody->mShape->mAttribute = 0x245;
        mWallBody->mRoom = (u16)mRoom;
        sCollisionMgr->addBody(mWallBody, 2);
        mContactDelegate = (ContactDelegate*)&mCollideDelegate;
        mHitCallback = (EnemyBaseDelegate*)&mHurtDelegate;
        mHitFilter = (EnemyBaseDelegate*)&mFilterDelegate;
        mAnimHeap.create(false);
        sead::Heap* heap = mAnimHeap.mHeap;
        if (!heap) {
            lastHeap = 1;
        } else {
            lastHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        createAnim(0x1C);
        for (s32 i = 0; i < 0x1C; i++) {
            addAnim(i, sEnemySandBossAnimNames[i]);
        }
        startAnim();
        sead::Heap* heap2 = (sead::Heap*)lastHeap;
        if (lastHeap != 1) sHeapMgr->setCurrentHeap(heap2);
        createMaterialAnim(1);
        addMaterialAnim(0, sEnemySandBossMaterialAnimNames[0]);
        startMaterialAnim();
        setMaterialAnimSpeed(0.0f);
        updateModel(NULL, 0);
        mEnemyFlags |= 0x8000;
        s32 fightRailIndex = param->mRails[0];
        if (fightRailIndex >= 0) {
            MapMgr* sMapMgr2 = sMapMgr;
            bool v38 = sMapMgr2->hasRails();
            if ((v38 ^ 1) == 0) {
                sead::PtrArrayImpl* mapRails = sMapMgr2->getRails();
                if ((u32)mapRails->mPtrNum > (u32)fightRailIndex) {
                    rail = mapRails->mPtrs[fightRailIndex];
                    goto L109;
                }
            }
            rail = NULL;
        L109:;
            mFightRail = (Rail*)rail;
            if (rail) mFightPointNum = field<s32>(rail, 0x20) - 1;
        }
        s32 roamRailIndex = param->mRails[2];
        if (roamRailIndex >= 0) {
            MapMgr* sMapMgr3 = sMapMgr;
            bool v39 = sMapMgr3->hasRails();
            if ((v39 ^ 1) == 0) {
                sead::PtrArrayImpl* mapRails2 = sMapMgr3->getRails();
                if ((u32)mapRails2->mPtrNum > (u32)roamRailIndex) {
                    rail2 = mapRails2->mPtrs[roamRailIndex];
                    goto L133;
                }
            }
            rail2 = NULL;
        L133:;
            mRoamRail = (Rail*)rail2;
        }
        Rail* fightRail = mFightRail;
        RailPoint** p2 = fightRail->mPoints.ptrs();
        RailPoint* railPoint = p2 && (u32)fightRail->mPoints.mPtrNum > 4 ? p2[4] : NULL;
        RailPoint* railPoint2 = p2 && (u32)fightRail->mPoints.mPtrNum > 4 ? p2[4] : NULL;
        f32 x50 = railPoint->mPosition.z - 12.5f;
        f32 x51 = railPoint2->mPosition.x + 11.0f;
        f32 x52 = railPoint2->mPosition.y + 14.0f;
        f32 x53 = railPoint2->mPosition.z + 15.0f;
        f32 y3 = railPoint->mPosition.y;
        mChildArea.mMin.x = railPoint->mPosition.x - 15.0f;
        mChildArea.mMin.y = y3;
        mChildArea.mMin.z = x50;
        mChildArea.mMax.x = x51;
        mChildArea.mMax.y = x52;
        mChildArea.mMax.z = x53;
        mHandJoint = mModel->findJoint("hand_l");
        s32 rotorJoint = mModel->findJoint("rotor");
        mRotorJoint = rotorJoint;
        sead::Matrix34f* rotorMatrix = &mModel->mSkeletonState->mMatrices[rotorJoint];
        mRotorPosition.x = rotorMatrix->m[0][3];
        mRotorPosition.y = rotorMatrix->m[1][3];
        mRotorPosition.z = rotorMatrix->m[2][3];
        CollisionShape* beamShape = createShape(1);
        beamShape->update();
        mBeamShape = beamShape;
        Collider* p3 = new Collider();
        mBeamAttack = p3;
        b58 = mId;
        initCollider(p3, mBeamShape, mHitAttr, &b58, mRoom, (ContactDelegate*)&mBeamDelegate, 0xFFFF);
        HitAttr* hitAttr = getHitAttr(1);
        mBeamHitAttr = hitAttr;
        setHitAttr(mBeamAttack, hitAttr);
        mPoint = 4;
        Rail* fightRail2 = mFightRail;
        RailPoint** p4 = fightRail2->mPoints.ptrs();
        RailPoint* railPoint3 = p4 && (u32)fightRail2->mPoints.mPtrNum > 4 ? p4[4] : NULL;
        f32 x76 = railPoint3->mPosition.x;
        f32 y4 = railPoint3->mPosition.y;
        mPosition.z = railPoint3->mPosition.z;
        mPosition.x = x76;
        mPosition.y = y4;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        f32 y5 = mPosition.y;
        f32 upperHeight = y5 + 5.0f;
        mUpperHeight = upperHeight;
        mLowerHeight = upperHeight - 9.0f;
        mPosition.y = y5 - 1.5f;
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 0x19;
        mStateMachine.initialize(this, 25);
        mStateMachine.registerState(cState_Stay, "cState_Stay", &EnemySandBoss::enterStay, &EnemySandBoss::executeStay, &EnemySandBoss::exitStay);
        mStateMachine.registerState(cState_EntryMoveGround, "cState_EntryMoveGround", &EnemySandBoss::enterEntryMoveGround, &EnemySandBoss::executeEntryMoveGround, NULL);
        mStateMachine.registerState(cState_Entry, "cState_Entry", &EnemySandBoss::enterEntry, &EnemySandBoss::executeEntry, &EnemySandBoss::exitEntry);
        mStateMachine.registerState(cState_EntryWait, "cState_EntryWait", &EnemySandBoss::enterEntryWait, &EnemySandBoss::executeEntryWait, NULL);
        mStateMachine.registerState(cState_EntryDiveGround, "cState_EntryDiveGround", &EnemySandBoss::enterEntryDiveGround, &EnemySandBoss::executeEntryDiveGround, NULL);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemySandBoss::enterWait, &EnemySandBoss::executeWait, NULL);
        mStateMachine.registerState(cState_CreateChildStart, "cState_CreateChildStart", &EnemySandBoss::enterCreateChildStart, &EnemySandBoss::executeCreateChildStart, NULL);
        mStateMachine.registerState(cState_CreateChild, "cState_CreateChild", &EnemySandBoss::enterCreateChild, &EnemySandBoss::executeCreateChild, NULL);
        mStateMachine.registerState(cState_CreateChildEnd, "cState_CreateChildEnd", &EnemySandBoss::enterCreateChildEnd, &EnemySandBoss::executeCreateChildEnd, NULL);
        mStateMachine.registerState(cState_ChargeStart, "cState_ChargeStart", &EnemySandBoss::enterChargeStart, &EnemySandBoss::executeChargeStart, NULL);
        mStateMachine.registerState(cState_Charge, "cState_Charge", &EnemySandBoss::enterCharge, &EnemySandBoss::executeCharge, &EnemySandBoss::exitCharge);
        mStateMachine.registerState(cState_BeamStart, "cState_BeamStart", &EnemySandBoss::enterBeamStart, &EnemySandBoss::executeBeamStart, NULL);
        mStateMachine.registerState(cState_Beam, "cState_Beam", &EnemySandBoss::enterBeam, &EnemySandBoss::executeBeam, &EnemySandBoss::exitBeam);
        mStateMachine.registerState(cState_BeamEnd, "cState_BeamEnd", &EnemySandBoss::enterBeamEnd, &EnemySandBoss::executeBeamEnd, NULL);
        mStateMachine.registerState(cState_Stun, "cState_Stun", &EnemySandBoss::enterStun, &EnemySandBoss::executeStun, &EnemySandBoss::exitStun);
        mStateMachine.registerState(cState_DiveGroundStart, "cState_DiveGroundStart", &EnemySandBoss::enterDiveGroundStart, &EnemySandBoss::executeDiveGroundStart, &EnemySandBoss::exitDiveGroundStart);
        mStateMachine.registerState(cState_DiveGround, "cState_DiveGround", &EnemySandBoss::enterDiveGround, &EnemySandBoss::executeDiveGround, &EnemySandBoss::exitDiveGround);
        mStateMachine.registerState(cState_MoveGround, "cState_MoveGround", &EnemySandBoss::enterMoveGround, &EnemySandBoss::executeMoveGround, &EnemySandBoss::exitMoveGround);
        mStateMachine.registerState(cState_StayInGround, "cState_StayInGround", &EnemySandBoss::enterStayInGround, &EnemySandBoss::executeStayInGround, NULL);
        mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemySandBoss::enterAppear, &EnemySandBoss::executeAppear, &EnemySandBoss::exitAppear);
        mStateMachine.registerState(cState_AppearEnd, "cState_AppearEnd", &EnemySandBoss::enterAppearEnd, &EnemySandBoss::executeAppearEnd, &EnemySandBoss::exitAppearEnd);
        mStateMachine.registerState(cState_DemoAppear, "cState_DemoAppear", &EnemySandBoss::enterDemoAppear, &EnemySandBoss::executeDemoAppear, NULL);
        mStateMachine.registerState(cState_DemoAppearEnd, "cState_DemoAppearEnd", &EnemySandBoss::enterDemoAppearEnd, &EnemySandBoss::executeDemoAppearEnd, NULL);
        mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemySandBoss::enterReaction, &EnemySandBoss::executeReaction, NULL);
        mStateMachine.registerState(cState_Die, "cState_Die", &EnemySandBoss::enterDie, &EnemySandBoss::executeDie, NULL);
        mStateMachine.change(cState_MoveGround);
        setEffectHeight(4.0f);
        setDieKnockBack(-1, -1, -1, 0.0f, 0.0f, -1, false, 1 * 0x7FFF);
        mBeamAttack->mIsEnabled = false;
        setMoveKind(1);
        mIsBoss = true;
        mEnemyFlags &= ~0x80000;
        setFaintKnockBackRate(0.0f);
        disablePush();
        setLife(0x262);
    } else {
        mIsDead = true;
        ((ActorParam*)&mParamProfile)->markRemoved();
    }
}

EnemySandBoss::~EnemySandBoss()
{

}
