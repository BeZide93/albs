#include "Actor/Boss/EnemyHagureBossParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Actor/Boss/EnemyHagureBossHitSide.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjLynelFire.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/TransformTracker.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Library/AppletInquiry.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

// Returns whether the alpha has reached its goal. If not isAppearing, the goal depends on the phase.
bool EnemyHagureBoss::updateAlpha(bool isAppearing)
{
    f32 newAlpha;
    f32 alpha = mAlpha;
    if (!isAppearing) {
        mTargetAlpha = 1.0f;
        u8 phase = mPhase;
        if (phase == 2 || (phase != 3 && phase != 4)) mTargetAlpha = 0.45f;
        f32 targetAlpha = mTargetAlpha;
        f32 step = (targetAlpha - alpha) * 0.1f;
        if (!(step > 0.0f)) step = -step;
        if (step < 0.01f) {
            step = 0.01f;
        } else if (step > 0.1f) {
            step = 0.1f;
        }
        if (!(alpha < targetAlpha)) {
            if (!(alpha > targetAlpha)) goto L3E;
            newAlpha = alpha - step;
            if (!(newAlpha <= targetAlpha) && !(newAlpha > alpha)) goto L42;
        } else {
            newAlpha = alpha + step;
            if (!(targetAlpha <= newAlpha) && !(alpha > newAlpha)) goto L42;
        }
        mAlpha = targetAlpha;
    L3E:;
        mAlpha = mTargetAlpha;
        return true;
    L42:;
        mAlpha = newAlpha;
        return false;
    }
    f32 raisedAlpha = alpha + (1.0f - alpha) * 0.1f;
    mAlpha = raisedAlpha;
    if (raisedAlpha < 0.9f) return false;
    mAlpha = 1.0f;
    return true;
}

void EnemyHagureBoss::executeAttack()
{
    s32 newFlags;
    if (getAnim() == 5) {
        u32 time = mStateTimer.mTime;
        if (time >= mStateTimer.mDuration) {
            mStateMachine.change(cState_Move);
            return;
        }
        mStateTimer.mTime = (s32)time + 1;
    } else if (isAnimEnd()) {
        mStateTimer.mDuration = 0x64;
        mStateTimer.mRate = 0.01f;
        mStateTimer.mTime = 0;
        playAnim(5, -1, 0);
    }
    approachPlayer(false);
    if (getAnim() == 5) {
        updateAlpha(true);
        return;
    }
    if (getAnimFrame() <= 66.0f) {
        updateAlpha(false);
    } else {
        updateAlpha(true);
    }
    if (getAnimFrame() >= 50.0f && getAnimFrame() <= 80.0f) {
        newFlags = mEnemyFlags | 8;
    } else {
        newFlags = mEnemyFlags & ~8;
    }
    mEnemyFlags = newFlags;
}

void EnemyHagureBoss::postCalc(s32 result)
{
    sead::Vector3f focus;
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 0xE && state != 0xF && state != 0x12) {
        PlayerMgr* playerMgr = sPlayerMgr;
        if (playerMgr && !playerMgr->isPlayerScaled()) {
            CameraMgr* cameraMgr = sCameraMgr;
            if (cameraMgr) {
                MainCamera* camera = cameraMgr->mCamera;
                if (camera) {
                    focus = mPosition;
                    focus.setAdd(focus, sEnemyHagureBossFocusOffset);
                    camera->addFocus(&focus, 1);
                }
            }
        }
    }
    EnemyBase::postCalc(result);
}

void EnemyHagureBoss::updateWeapons()
{
    s32 ba0[31];
    f32 x;
    f32 y;
    f32 z;
    if (!mHasLostShield) {
        s32 leftWristJoint = mLeftWristJoint;
        sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[leftWristJoint];
        makeQuat((sead::Quatf*)ba0, matrix34f);
        f32 x5 = field<f32>(ba0, 0xC);
        f32 x6 = field<f32>(ba0, 0x0);
        f32 x7 = field<f32>(ba0, 0x4);
        f32 x8 = field<f32>(ba0, 0x8);
        f32 length = __builtin_sqrtf(x5 * x5 + x6 * x6 + x7 * x7 + x8 * x8);
        if (length > 0.0f) {
            f32 scale = 1.0f / length;
            field<f32>(ba0, 0xC) = x5 * scale;
            field<f32>(ba0, 0x8) = x8 * scale;
            field<f32>(ba0, 0x0) = x6 * scale;
            field<f32>(ba0, 0x4) = x7 * scale;
        }
        makeMatrix((sead::Matrix33f*)((s32)ba0 + 16), (sead::Quatf*)ba0);
        field<s32>(ba0, 0x4C) = bits(matrix34f->m[0][3]);
        field<s32>(ba0, 0x50) = bits(matrix34f->m[1][3]);
        field<s32>(ba0, 0x54) = bits(matrix34f->m[2][3]);
        ActorModel* shieldModel = mShieldModel;
        shieldModel->mFlags |= 0x40000000;
        makeMatrix(&shieldModel->mMatrix, (sead::Matrix33f*)((s32)ba0 + 16), (sead::Vector3f*)((s32)ba0 + 0x4C));
        mShieldModel->updateMatrix();
    }
    ActorModel* swordModel = mSwordModel;
    swordModel->mFlags |= 0x40000000;
    s32 rightWristJoint = mRightWristJoint;
    copyMatrix(&swordModel->mMatrix, &mModel->mSkeletonState->mMatrices[rightWristJoint]);
    mSwordModel->updateMatrix();
    s32 rightWristJoint2 = mRightWristJoint;
    nn::math::MTX34Copy((sead::Matrix34f*)ba0, &mModel->mSkeletonState->mMatrices[rightWristJoint2]);
    copy<3>((void*)((s32)ba0 + 0x4C), (void*)&sEnemyHagureBossSwordBaseOffset);
    mSwordBase.x = field<f32>(ba0, 0xC);
    mSwordBase.y = field<f32>(ba0, 0x1C);
    mSwordBase.z = field<f32>(ba0, 0x2C);
    rotateVector((sead::Vector3f*)((s32)ba0 + 0x4C), (sead::Matrix34f*)ba0, (sead::Vector3f*)((s32)ba0 + 0x4C));
    mSwordBase.setAdd(mSwordBase, *(sead::Vector3f*)((s32)ba0 + 0x4C));
    copy<3>((void*)((s32)ba0 + 0x58), (void*)&sEnemyHagureBossSwordTipOffset);
    rotateVector((sead::Vector3f*)((s32)ba0 + 0x58), (sead::Matrix34f*)ba0, (sead::Vector3f*)((s32)ba0 + 0x58));
    mSwordTip.setAdd(mSwordBase, *(sead::Vector3f*)((s32)ba0 + 0x58));
    f32 x51 = mSwordTip.x;
    y = mSwordTip.y;
    z = mSwordTip.z;
    f32 y2 = mSwordBase.y;
    f32 z2 = mSwordBase.z;
    sead::Vector3f* vector3f = &mSwordShape->mStart;
    field<f32>(vector3f, 0xC) = mSwordBase.x;
    field<f32>(vector3f, 0x10) = y2;
    vector3f->x = x51;
    vector3f->y = y;
    vector3f->z = z;
    field<f32>(vector3f, 0x14) = z2;
    field<f32>(vector3f, 0x18) = 0.6f;
    mSwordShape->update();
    f32 x56 = mSwordTip.x;
    f32 y3 = mSwordTip.y;
    f32 z3 = mSwordTip.z;
    f32 y4 = mSwordBase.y;
    f32 z4 = mSwordBase.z;
    sead::Vector3f* vector3f2 = &mSwordHitShape->mStart;
    field<f32>(vector3f2, 0xC) = mSwordBase.x;
    field<f32>(vector3f2, 0x10) = y4;
    vector3f2->x = x56;
    vector3f2->y = y3;
    vector3f2->z = z3;
    field<f32>(vector3f2, 0x14) = z4;
    field<f32>(vector3f2, 0x18) = 0.6f;
    mSwordHitShape->update();
    copy<3>((void*)((s32)ba0 + 0x58), (void*)&sead::Vector3f::zero);
    ((sead::Vector3f*)((s32)ba0 + 0x58))->setSub(*Actor::getPlayerPosition(), mPrevPosition);
    sead::Vector3f* vector3f3 = &mSwordCollider->mAttr.mAttackDirection;
    makeVector(vector3f3, angleOf(*(sead::Vector3f*)((s32)ba0 + 0x58)), 1.0f);
    vector3f3->y = 0.0f;
    sead::Vector3f* vector3f4 = &mAttack->mAttr.mAttackDirection;
    makeVector(vector3f4, angleOf(*(sead::Vector3f*)((s32)ba0 + 0x58)), 1.0f);
    vector3f4->y = 0.0f;
}

bool EnemyHagureBoss::canBlock()
{
    s32 v;
    if (bits(mAlpha) == 0x3F800000) {
        u8 phase = mPhase;
        if (phase != 0 && phase != 3 && phase != 4) {
            s8 state = mStateMachine.mState;
            if (state != 0xD && state != 16 && state != 0x11 && state != 2 && state != 0xE && state != 0xF && state != 0x12 && getAnim() != 2 && getAnim() != 0x1E) {
                v = 1;
                return v;
            }
        }
    }
    v = 0;
    return v;
}

// 0 with more than 95 percent of the life, then 1, 2 from 85, 3 from 75 and 4 from 32 percent.
s32 EnemyHagureBoss::getPhaseForLife()
{
    s32 v;
    s32 startLife = mStartLife;
    s16 life = mLife;
    if ((f32)startLife * 0.32f > (f32)life) {
        v = 4;
    } else {
        v = (f32)startLife * 0.75f > (f32)life ? 3 : ((f32)startLife * 0.84999996f > (f32)life ? 2 : ((f32)startLife * 0.95f > (f32)life ? 1 : 0));
    }
    return v;
}

void EnemyHagureBoss::executeDosunWait()
{
    sead::Vector3f toPlayer2;
    sead::Vector3f toPlayer;
    f32 p2;
    f32 risingAlpha;
    f32 p3;
    f32 turningAlpha;
    f32 animFrameMax3;
    s32 playerAngle;
    u32 time;
    f32 weaponAlpha = mAlpha * 2.0f;
    if (weaponAlpha > 1.0f) weaponAlpha = 1.0f;
    mWeaponAlpha = weaponAlpha;
    mSwordModel->mAlpha = weaponAlpha;
    mShieldModel->mAlpha = weaponAlpha;
    u8 step = mStep;
    if (step != 0 && step < 4) mEvent.update();
    f32* p = &mAlpha;
    switch (mStep) {
    case 0:
        p = (f32*)isFlagOn(0);
        if (p) {
            s32 enemyFlags = mEnemyFlags;
            mAngle = 0;
            mEnemyFlags = enemyFlags | 3;
            mParts.showShadows(true);
            mShieldBody->mIsEnabled = true;
            mCameraTarget.setAdd(mPosition, sEnemyHagureBossEntryCameraOffset);
            mEvent.mCameraMode = cBossCameraMode_Target;
            mEvent.mCameraTarget = &mCameraTarget;
            mEvent.startEntry(-1, -1);
            mEvent.setActorsActive(cActorId_EnemyHagureShield);
            p = (f32*)(mStep + 1);
            mStep = (s32)p;
        }
        break;
    case 1:
        mCameraTarget.setAdd(mPosition, sEnemyHagureBossEntryCameraOffset);
        time = mStateTimer.mTime;
        if (time >= mStateTimer.mDuration) {
            mEntryCameraTarget.setAdd(mPosition, sEnemyHagureBossEntryEndCameraOffset);
            changeAnim(0x1F, 0, 0);
            mStep++;
            return;
        }
        p = (f32*)((s32)time + 1);
        mStateTimer.mTime = (s32)p;
        break;
    case 2:
        p2 = *p;
        risingAlpha = p2 + (1.0f - p2) * 0.04f;
        *p = risingAlpha;
        if (risingAlpha > 0.96f) mAlpha = 1.0f;
        p = (f32*)isAnimEnd();
        if (p) {
            mTurnSpeed = sEnemyHagureBossEntryTurnSpeed;
            changeAnim(32, -1, 0);
            mStep++;
            return;
        }
        break;
    case 3:
        p3 = *p;
        turningAlpha = p3 + (1.0f - p3) * 0.04f;
        *p = turningAlpha;
        if (turningAlpha > 0.96f) mAlpha = 1.0f;
        chaseRate(&mCameraTarget, mEntryCameraTarget, 0.025f, 0.0f, 0.1f);
        toPlayer = *&sead::Vector3f::zero;
        toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
        animFrameMax3 = getAnimFrameMax();
        approachIn(&mTurnSpeed, sEnemyHagureBossEntryTurnEndSpeed, toInt(animFrameMax3 - 1.0f));
        playerAngle = angleOf(toPlayer2);
        chaseRate(&mAngle, playerAngle, sEnemyHagureBossEntryTurnMinStep, mTurnSpeed, 1.0f);
        p = (f32*)isAnimEnd();
        if (p) {
            mEvent.endEntry();
            mStep++;
            return;
        }
        break;
    case 4:
        p = (f32*)mEvent.updateEntry();
        if (p) {
            mEvent.clearActorsActive(cActorId_EnemyHagureShield);
            mSwordModel->mAlpha = 1.0f;
            mShieldModel->mAlpha = 1.0f;
            mStateMachine.change(cState_Move);
            return;
        }
        break;
    default:
        break;
    }
}

void EnemyHagureBoss::enterBlaze()
{
    startState(false);
    mStateTimer.mDuration = 0x64;
    mStateTimer.mRate = 0.01f;
    mStateTimer.mTime = 0;
    mFireTimer.mDuration = 2;
    mFireTimer.mRate = 0.5f;
    mFireTimer.mTime = 0;
    enableContacts();
    mStep = 0;
    playAnim(0xA, -1, 0);
}

void EnemyHagureBoss::enterWarpS()
{
    startState(false);
    u8 phase = mPhase;
    mStep = 0;
    if (phase < 3) disableContacts();
    endAttack();
    updateAlpha(false);
    changeAnim(0x13, 0xC, 0);
}

void EnemyHagureBoss::startState(bool keepsHitCount)
{
    f32 x;
    mTurnSpeed = 0;
    mSpinAngle = 0;
    mMoveAngle = 0;
    mStateFlag = false;
    mSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    endAttack();
    if (!keepsHitCount && mPhase < 3) {
        mHitCounter.mDuration = 0xA;
        mHitCounter.mRate = 0.1f;
        mHitCounter.mTime = 0;
    }
}

f32 EnemyHagureBoss::getDamageRate(HitInfo* hit)
{
    sead::Vector3f fromHit2;
    sead::Vector3f fromHit;
    s32 difference;
    mHitSide = cHagureBossHitSide_None;
    if (mLife > 0 && ((u8)mStateMachine.mState == cState_Blaze || mPhase >= 3 || mHitCounter.mTime < mHitCounter.mDuration)) {
        if (bits(mAlpha) == 0x3F800000) {
            if (canBlock()) {
                if (hit->mKind == cHitKind_Net) sPlayerMgr->startNetRecoil(&mPosition, 0.5f);
                if (hit->mKind == cHitKind_Hammer) sPlayerMgr->startHammerRecoil(&mPosition, 0.5f);
                if (hit->mKind == cHitKind_Sword) sPlayerMgr->startSwordRecoil(&mPosition, false, 0.5f);
                setInvincible(hit->mKind, (s8)hit->mElement);
                mHasBlocked = true;
                mStep = 0;
                mStateMachine.change(cState_BackStep);
                return 0.0f;
            }
            fromHit = *&sead::Vector3f::zero;
            fromHit2.setSub(mPosition, hit->mPosition);
            s32 hitAngle = angleOf(fromHit2);
            difference = mAngle - hitAngle;
            s32 absDifference = absAngle(&difference);
            if ((u32)absDifference >= (u32)sEnemyHagureBossBackHitAngle) {
                mHitSide = cHagureBossHitSide_Front;
            } else {
                mHitSide = cHagureBossHitSide_Back;
            }
            if ((u8)mStateMachine.mState == cState_Blaze || mPhase >= 3) {
                u32 time = mHitCounter.mTime;
                if (time < mHitCounter.mDuration) mHitCounter.mTime = (s32)time + 1;
                s32 phaseForLife = getPhaseForLife();
                u8 phase = mPhase;
                if ((u32)phaseForLife <= phase) {
                    if (mHitCounter.mDuration <= mHitCounter.mTime && (u8)mStateMachine.mState == cState_Blaze) {
                        mStateMachine.change(cState_Move);
                        return 0.0f;
                    }
                } else {
                    if ((u8)mStateMachine.mState == cState_Blaze) {
                        s32 startLife = mStartLife;
                        if (phase == 1) {
                            setLife(toInt(1.0f + (f32)startLife * 0.84999996f));
                        } else {
                            setLife(toInt(1.0f + (f32)startLife * 0.75f));
                        }
                        mPhase = getPhaseForLife();
                        mStateMachine.change(cState_Move);
                        return 0.0f;
                    }
                    mPhase = getPhaseForLife();
                    mStateMachine.change(cState_Warp);
                }
            }
            if (hit->mKind == cHitKind_Sword) {
                mSwordBeamInvincible.mDuration = 0x32;
                mSwordBeamInvincible.mRate = 0.02f;
                mSwordBeamInvincible.mTime = 0;
            }
            return 1.0f;
        }
        HitKind kind = hit->mKind;
        if (kind == cHitKind_Hammer || kind == cHitKind_Sword) sPlayerMgr->startSwordRecoil(&mPosition, false, 0.5f);
        setInvincible(hit->mKind, (s8)hit->mElement);
    }
    return 0.0f;
}

void EnemyHagureBoss::enterAttack()
{
    startState(false);
    mStateTimer.mTime = 0;
    updateAlpha(false);
    playAnim(3, -1, 0);
}

bool EnemyHagureBoss::isFacingPlayer(s32 margin, bool ignoresDistance)
{
    sead::Vector3f toPlayer;
    s32 difference;
    s32 absDifference;
    s32 angle;
    s32 v3;
    if (!ignoresDistance) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 toPlayerX = playerPosition->x - mPosition.x;
        f32 toPlayerZ = playerPosition->z - mPosition.z;
        if (toPlayerX * toPlayerX + toPlayerZ * toPlayerZ > 25.0f) goto L28;
    }
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    angle = mAngle;
    difference = angle - angleOf(toPlayer);
    absDifference = absAngle(&difference);
    if ((u32)absDifference <= (u32)(sEnemyHagureBossFacingAngle + margin)) {
        v3 = 1;
        return v3;
    }
L28:;
    v3 = 0;
    return v3;
}

void EnemyHagureBoss::updateShield()
{
    sead::Vector3f shadowVector5;
    sead::Vector3f shadowVector4;
    sead::Vector3f shadowVector3;
    sead::Vector3f shadowVector2;
    sead::Vector3f shadowVector;
    sead::Matrix33f rotation;
    sead::Matrix33f shadowRotation;
    sead::Vector3f shieldBack;
    sead::Vector3f shieldFront;
    s32 isSameRotation;
    f32 x;
    s32 v6;
    Shadow* shieldShadow;
    if (mHasLostShield || (u8)mStateMachine.mState == 0x12) {
        mShieldShadow->setVisible(false);
        return;
    }
    shadowVector = *&sead::Vector3f::zero;
    transformPoint(&mShieldPosition, &mShieldModel->mViewMatrix, &sEnemyHagureBossShieldOffset);
    copyRotation(&rotation, &mShieldModel->mViewMatrix);
    CollisionModel* model = mShieldBody->mModel;
    f32 x9 = rotation.m[0][0] - model->mRotation.m[0][0];
    if (-1.1920929e-7f <= x9 && x9 <= 1.1920929e-7f) {
        f32 x10 = rotation.m[0][1] - model->mRotation.m[0][1];
        if (-1.1920929e-7f <= x10 && x10 <= 1.1920929e-7f) {
            f32 x11 = rotation.m[0][2] - model->mRotation.m[0][2];
            if (-1.1920929e-7f <= x11 && x11 <= 1.1920929e-7f) {
                f32 x12 = rotation.m[1][0] - model->mRotation.m[1][0];
                if (-1.1920929e-7f <= x12 && x12 <= 1.1920929e-7f) {
                    f32 x13 = rotation.m[1][1] - model->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x13 && x13 <= 1.1920929e-7f) {
                        f32 x14 = rotation.m[1][2] - model->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x14 && x14 <= 1.1920929e-7f) {
                            f32 x15 = rotation.m[2][0] - model->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x15 && x15 <= 1.1920929e-7f) {
                                f32 x16 = rotation.m[2][1] - model->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x16 && x16 <= 1.1920929e-7f) {
                                    f32 x17 = rotation.m[2][2] - model->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x17 && x17 <= 1.1920929e-7f) {
                                        isSameRotation = 1;
                                        goto L74;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    isSameRotation = 0;
L74:;
    if ((isSameRotation ^ 1) != 0) {
        s32 v5 = model->mFlags | 8;
        model->mFlags = v5;
        if (bits(rotation.m[0][0]) == 0x3F800000 && rotation.m[0][1] == 0.0f && rotation.m[0][2] == 0.0f && rotation.m[1][0] == 0.0f && bits(rotation.m[1][1]) == 0x3F800000 && rotation.m[1][2] == 0.0f && rotation.m[2][0] == 0.0f && rotation.m[2][1] == 0.0f && bits(rotation.m[2][2]) == 0x3F800000) {
            model->mRotation.m[0][0] = 1.0f;
            model->mRotation.m[0][1] = 0.0f;
            model->mRotation.m[0][2] = 0.0f;
            v6 = v5 & ~4;
            model->mRotation.m[1][0] = 0.0f;
            model->mRotation.m[1][1] = 1.0f;
            model->mRotation.m[1][2] = 0.0f;
            model->mRotation.m[2][0] = 0.0f;
            model->mRotation.m[2][1] = 0.0f;
            model->mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&model->mRotation, &rotation);
            v6 = model->mFlags | 4;
        }
        model->mFlags = v6;
    }
    mShieldBody->mModel->setPosition(&mShieldPosition);
    mShieldBody->update();
    TransformTracker* shieldTracker = mShieldTracker;
    shieldTracker->savePrevious();
    copyMatrix(&mShieldTracker->mRotation, &rotation);
    TransformTracker* shieldTracker2 = mShieldTracker;
    shieldTracker2->mPosition = mShieldPosition;
    if (isShadowVisible()) {
        s8 state = mStateMachine.mState;
        if (state == 0 || state == 0xE) {
            f32 x34 = sEnemyHagureBossShieldShadowScale.x;
            f32 y = sEnemyHagureBossShieldShadowScale.y;
            shadowVector2.z = sEnemyHagureBossShieldShadowScale.z;
            shadowVector2.x = x34;
            shadowVector2.y = y;
            shadowVector2.setMul(shadowVector2, mWeaponAlpha);
            Shadow* shieldShadow2 = mShieldShadow;
            shieldShadow = shieldShadow2;
            shieldShadow2->mScale = shadowVector2;
        } else {
            shieldShadow = mShieldShadow;
            shieldShadow->mScale = sEnemyHagureBossShieldShadowScale;
        }
        shieldShadow->updateScale2();
        transformPoint(&shieldFront, &mShieldModel->mViewMatrix, &sEnemyHagureBossShieldFront);
        transformPoint(&shieldBack, &mShieldModel->mViewMatrix, &sEnemyHagureBossShieldBack);
        shadowVector3.setSub(shieldFront, shieldBack);
        s32 shadowAngle = angleOf(shadowVector3);
        makeRotationXYZ(&shadowRotation, 0, shadowAngle + sEnemyHagureBossShieldShadowAngle, 0);
        shadowVector3.setMul(shadowVector3, 0.5f);
        shadowVector3.setAdd(shadowVector3, shieldBack);
        mShieldShadow->setRotation(&shadowRotation);
        mShieldShadow->setPosition(&shadowVector3);
    }
    CollisionShapeOrientedBox* shieldShape = mShieldShape;
    shadowVector4 = mShieldPosition;
    transformPoint(&shadowVector5, &mShieldModel->mViewMatrix, &sEnemyHagureBossShieldShapeOffset);
    copyMatrix(&shieldShape->mRotation, &rotation);
    shieldShape->mSize = *&sEnemyHagureBossShieldShapeSize;
    shieldShape->mPosition = shadowVector5;
    shieldShape->update();
}

void EnemyHagureBoss::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) {
        EnemyHagureBossHitSide hitSide = mHitSide;
        if (hitSide != cHagureBossHitSide_None && mPhase < 3) {
            if (hitSide == cHagureBossHitSide_Back) {
                changeAnim(0x1A, -1, 0);
            } else {
                changeAnim(0x19, -1, 0);
            }
            u32 time = mHitCounter.mTime;
            if (time < mHitCounter.mDuration) mHitCounter.mTime = (s32)time + 1;
        }
    }
}

EnemyReactionKind EnemyHagureBoss::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyHagureBoss* self = this;
    EnemyHagureBoss* enemyHagureBoss = (EnemyHagureBoss*)reaction;
    s32 v = 0x1D;
    EnemyHagureBoss* enemyHagureBoss2 = self;
    BossCameraDelegate** p = &self->mEvent.mCameraDelegate;
    void** p2 = &self->mOwnUpdateCollision;
    if ((u32)(s32)enemyHagureBoss != (u32)v) self = (EnemyHagureBoss*)(u8)reaction;
    if ((u32)(s32)enemyHagureBoss != (u32)v) {
        enemyHagureBoss = self;
        v = 0x1E;
    }
    if ((u32)(s32)enemyHagureBoss != (u32)v) {
        enemyHagureBoss = (EnemyHagureBoss*)((u8*)self + -0xE);
        v = 3;
    }
    if ((u32)(s32)enemyHagureBoss <= (u32)v) {
        if (enemyHagureBoss2->mPhase < 3 && field<u8>(p, 0xE4) != 0xD && enemyHagureBoss2->mHitCounter.mDuration > enemyHagureBoss2->mHitCounter.mTime && enemyHagureBoss2->mHitSide != cHagureBossHitSide_None) return cRT_ZeroKnockBack;
        s8 kind = damage->mKind;
        if (kind != 0xA && kind != 9 && (enemyHagureBoss2->isPlayingSE("SE_EN_DAMAGE") ^ 1) != 0) {
            enemyHagureBoss2->showHit(enemyHagureBoss2->mHit, 8, 1, 1);
            (f32&)p2[206] = 0.5f;
        }
    } else if ((u32)((u8)reaction - 5) > 4 && reaction != cRT_AttackBack && reaction != cRT_DalianFaint) {
        if (reaction != cRT_IceKnockBack) {
            enemyHagureBoss2->mStatus |= 128;
            return reaction;
        }
        if (enemyHagureBoss2->mPhase < 3 && field<u8>(p, 0xE4) != 0xD && enemyHagureBoss2->mHitCounter.mDuration > enemyHagureBoss2->mHitCounter.mTime && enemyHagureBoss2->mHitSide != cHagureBossHitSide_None) return cRT_ZeroKnockBack;
        (f32&)p2[206] = 0.5f;
        enemyHagureBoss2->showHit(enemyHagureBoss2->mHit, 8, 1, 1);
        return cRT_None;
    }
    return cRT_None;
}

void EnemyHagureBoss::approachPlayer(bool onlyTurns)
{
    sead::Vector3f toPlayer3;
    sead::Vector3f toPlayer2;
    sead::Vector3f toPlayer;
    s32 isTurning;
    s32 angle;
    f32 targetSpeed = 0.0f;
    toPlayer = *&sead::Vector3f::zero;
    if (!onlyTurns) {
        s32 anim = getAnim();
        if (anim != 2 && getAnim() != 0x1E) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 toPlayerX = playerPosition->x - mPosition.x;
            f32 toPlayerZ = playerPosition->z - mPosition.z;
            if (toPlayerX * toPlayerX + toPlayerZ * toPlayerZ <= 25.0f) {
                angle = mAngle;
                if (mPhase < 3) goto L34;
                targetSpeed = -0.01f;
                goto L34;
            }
        }
        toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
        angle = angleOf(toPlayer2);
        targetSpeed = mPhase >= 3 ? 0.03f : 0.01f;
    L34:;
        f32 speed = mSpeed;
        mSpeed = speed + (targetSpeed - speed) * 0.25f;
        moveForward(angle);
    }
    if (!mIsTurning) {
        bool v4 = isFacingPlayer(sEnemyHagureBossTurnStartMargin, false);
        if (v4) {
            s32 anim3 = getAnim();
            if (anim3 == 2 || getAnim() == 0x1E) goto L7E;
            chaseRate(&mTurnSpeed, sEnemyHagureBossSlowTurnSpeed, 0, sEnemyHagureBossTurnAcceleration, 0.1f);
            goto L4B;
        }
        isTurning = 1;
    } else {
        bool v9 = isFacingPlayer(0, false);
        if (!v9) goto L7E;
        isTurning = 0;
    }
    mIsTurning = isTurning;
    goto L4B;
L7E:;
    chaseRate(&mTurnSpeed, sEnemyHagureBossTurnSpeed, 0, sEnemyHagureBossTurnAcceleration, 0.1f);
L4B:;
    if (mTurnSpeed <= 0) mTurnSpeed = 0xB60B60;
    toPlayer3.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 playerAngle = angleOf(toPlayer3);
    chaseRate(&mAngle, playerAngle, 0, mTurnSpeed, 0.1f);
}

void EnemyHagureBoss::startDie()
{
    mStateMachine.change(18);
}

void EnemyHagureBoss::enableContacts()
{
    mEnemyFlags |= 4;
    mParts.enableAttacks(1);
    mEnemyFlags |= 0xA0;
}

void EnemyHagureBoss::disableContacts()
{
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
    mEnemyFlags &= ~0xA0;
}

void EnemyHagureBoss::calc()
{
    s32 bc0[35];
    s32 v;
    s32 pulseKind;
    Shadow* swordShadow2;
    f32 x;
    setEffectHeight(2.5f);
    s32 startLife = mStartLife;
    s16 life = mLife;
    if (!((f32)startLife * 0.19999999f >= (f32)life)) {
        if (!((f32)startLife * 0.39999998f >= (f32)life)) goto L24;
        pulseKind = 1;
        if (life > 0) goto L23;
    } else {
        pulseKind = 2;
        if (life > 0) goto L23;
    }
    pulseKind = 0;
L23:;
    mPulseKind = pulseKind;
L24:;
    mShieldCollider->mIsEnabled = false;
    u16 guardFrames = mGuardFrames;
    if (guardFrames != 0) mGuardFrames = guardFrames - 1;
    u16 v3 = field<u16>(this, 0xB52);
    if (v3 != 0) field<u16>(this, 0xB52) = v3 - 1;
    bool isActive = updateDamage();
    if (!isActive) return;
    s8 state = mStateMachine.mState;
    if (state != 16 && state != 0x12 && state != 4 && state != 0xE && state != 0xF && state != 5 && (mPhase >= 3 || (state != 6 && mHitCounter.mDuration > mHitCounter.mTime)) && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    mShakeOffset = *&sead::Vector3f::zero;
    f32 shakeAmplitude = mShakeAmplitude;
    if (shakeAmplitude != 0.0f) {
        mShakeAmplitude = shakeAmplitude + -shakeAmplitude * 0.2f;
        s32 newShakePhase = sEnemyHagureBossShakeStep + mShakePhase;
        mShakePhase = newShakePhase;
        s32 shakeAngle = newShakePhase * sEnemyHagureBossShakeRate;
        f32* sinCos = &sSinCosTable[((u32)shakeAngle >> 0x18) * 4];
        mShakeOffset.x = (*sinCos + sinCos[1] * ((f32)(u32)(shakeAngle & 0xFFFFFF) * 5.9604645e-8f)) * mShakeAmplitude;
        rotateY(&mShakeOffset, mAngle);
    }
    if (!mHasLostShield) {
        f32 armShakeAmplitude = mArmShakeAmplitude;
        mJointCallback.mOffset = 0.0f;
        if (armShakeAmplitude != 0.0f) {
            mArmShakeAmplitude = armShakeAmplitude + -armShakeAmplitude * 0.2f;
            s32 newArmShakePhase = sEnemyHagureBossArmShakeStep + mArmShakePhase;
            mArmShakePhase = newArmShakePhase;
            s32 armShakeAngle = newArmShakePhase * sEnemyHagureBossArmShakeRate;
            f32* armSinCos = &sSinCosTable[((u32)armShakeAngle >> 0x18) * 4];
            mJointCallback.mOffset = (*armSinCos + armSinCos[1] * ((f32)(u32)(armShakeAngle & 0xFFFFFF) * 5.9604645e-8f)) * mArmShakeAmplitude;
        }
    }
    if ((u8)mStateMachine.mState != cState_DosunWait) {
        applyGravity(&mVelocity.y, true, getGravity());
        stopFall(&mVelocity.y);
    }
    mModel->mAlpha = mAlpha;
    f32 x20 = mAlpha;
    f32 bodyShadowScale = mBodyShadowScale;
    mBodyShadowScale = bodyShadowScale + (x20 < 0.45f ? -bodyShadowScale : 1.0f - bodyShadowScale) * 0.3f;
    mShadowScale = mBodyShadowScale;
    mHitSide = cHagureBossHitSide_None;
    move();
    updateCollision();
    s8 state2 = mStateMachine.mState;
    if (state2 != 0 && state2 != 16 && state2 != 0x12) {
        field<s32>(bc0, 0x0) = 0;
        field<s32>(bc0, 0x4) = 0;
        checkHitInRoom(mSwordHitShape, (ContactDelegate*)mSwordHitDelegate, mBodyMask, (ContactDelegate*)field<s32>(bc0, 0x0), (HitAttr*)field<s32>(bc0, 0x4));
    }
    if (!mHasLostShield) {
        s8 state3 = mStateMachine.mState;
        if (state3 != 16 && state3 != 0) {
            field<s32>(bc0, 0x0) = 0;
            field<s32>(bc0, 0x4) = 0;
            checkHitInRoom(mShieldHitShape, (ContactDelegate*)mShieldHitDelegate, mBodyMask, (ContactDelegate*)field<s32>(bc0, 0x0), (HitAttr*)field<s32>(bc0, 0x4));
        }
    }
    updateModel(NULL, 0);
    bool isShadowShown = isShadowVisible();
    if (isShadowShown) {
        ((sead::Vector3f*)bc0)->setSub(mSwordTip, mSwordBase);
        field<s32>(bc0, 0x48) = (s32)bc0 + 0x24;
        s32 swordAngle = angleOf(*(sead::Vector3f*)bc0);
        makeRotationXYZ((sead::Matrix33f*)field<s32>(bc0, 0x48), 0, swordAngle, 0);
        ((sead::Vector3f*)bc0)->setMul(*(sead::Vector3f*)bc0, 0.5f);
        ((sead::Vector3f*)bc0)->setAdd(*(sead::Vector3f*)bc0, mSwordBase);
        copy<3>(&mSwordShadowPosition, bc0);
        mSwordShadow->setPosition(&mSwordShadowPosition);
        if ((u8)mStateMachine.mState == cState_DosunWait) {
            s32 x63 = bits(sEnemyHagureBossSwordShadowScale.x);
            HitAttr* hitAttr = data_0073CFE8;
            field<s32>(bc0, 0x8) = data_0073CFEC;
            field<s32>(bc0, 0x0) = x63;
            field<s32>(bc0, 0x4) = (s32)hitAttr;
            ((sead::Vector3f*)bc0)->setMul(*(sead::Vector3f*)bc0, mAlpha);
            Shadow* swordShadow = mSwordShadow;
            swordShadow2 = swordShadow;
            swordShadow->mScale.x = field<f32>(bc0, 0x0);
            swordShadow->mScale.y = field<f32>(bc0, 0x4);
            swordShadow->mScale.z = field<f32>(bc0, 0x8);
        } else {
            swordShadow2 = mSwordShadow;
            swordShadow2->mScale.x = sEnemyHagureBossSwordShadowScale.x;
            swordShadow2->mScale.y = flt((s32)data_0073CFE8);
            swordShadow2->mScale.z = flt(data_0073CFEC);
        }
        swordShadow2->updateScale2();
        mSwordShadow->setRotation((sead::Matrix33f*)((s32)bc0 + 0x24));
    }
    s32 spinAngle = mSpinAngle;
    field<s32>(bc0, 0x8) = 0;
    field<s32>(bc0, 0xC) = spinAngle;
    field<s32>(bc0, 0x10) = 0;
    makeMatrixZXY((sead::Matrix34f*)((s32)bc0 + 0x28), (s32*)((s32)bc0 + 8), &mShakeOffset);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    multiplyMatrix(&model->mMatrix, &mModel->mMatrix, (sead::Matrix34f*)((s32)bc0 + 0x28));
    mModel->updateMatrix();
    ActorModel* model2 = mModel;
    new ((void*)((s32)bc0 + 32)) sead::SafeString("head");
    s32 headJoint = mModel->findJoint("head");
    nn::math::MTX34Copy((sead::Matrix34f*)((s32)bc0 + 0x58), &model2->mSkeletonState->mMatrices[headJoint]);
    mHeadPosition.x = field<f32>(bc0, 0x64);
    mHeadPosition.y = field<f32>(bc0, 0x74);
    mHeadPosition.z = field<f32>(bc0, 0x84);
    updateWeapons();
    updateShield();
    if (mBreathesFire) {
        ActorModel* model3 = mModel;
        s32 mouthJoint = mModel->findJoint("mouth");
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)bc0 + 32), &model3->mSkeletonState->mMatrices[mouthJoint]);
        field<s32>(bc0, 0x10) = field<s32>(bc0, 0x2C);
        field<s32>(bc0, 0x14) = field<s32>(bc0, 0x3C);
        field<s32>(bc0, 0x18) = field<s32>(bc0, 0x4C);
        s32 id = mId;
        field<s32>(bc0, 0x4) = 1;
        field<s32>(bc0, 0x54) = id;
        field<s32>(bc0, 0x0) = 2;
        ObjLynelFire::create((sead::Vector3f*)((s32)bc0 + 16), mAngle, (s32*)((s32)bc0 + 0x54), sEnemyHagureBossFirePitch, field<s32>(bc0, 0x0), field<s32>(bc0, 0x4));
        mBreathesFire = false;
    }
    GuardContact* swordContact = mSwordContact;
    swordContact->mActorId = 0;
    swordContact->mDepth = -3.40282347e38f;
    updateFires();
}

void EnemyHagureBoss::executeDie()
{
    updateMaterialAnim(0);
    mCameraTarget.setAdd(mPosition, sEnemyHagureBossDieCameraOffset);
    s32 anim = getAnim();
    if (anim == 0x1C && isAnimEnd()) playAnim(0x1D, -1, 0);
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer < 0x5A) approachIn(&mAngle, 0, toInt((f32)(s32)(0x5A - timer)));
    s32 isOver = mEvent.updateDie();
    u32 explosionTime = mEvent.mExplosionTimer.mTime;
    u32 explosionDuration = mEvent.mExplosionTimer.mDuration;
    s32 enemyFlags = mEnemyFlags;
    s32 newFlags = explosionTime < explosionDuration ? enemyFlags | 1 : enemyFlags & ~1;
    mEnemyFlags = newFlags;
    mEnemyFlags = explosionTime < explosionDuration ? newFlags | 2 : newFlags & ~2;
    if (explosionTime >= explosionDuration) {
        mParts.showShadows(false);
        mHasExploded = true;
    } else {
        mParts.showShadows(true);
    }
    if (isOver == 0) return;
    mEnemyFlags |= 0x2000;
    mEvent.clearActorsActive(cActorId_EnemyHagureHead);
}

void EnemyHagureBoss::updateFires()
{
    s32 newFire[3];
    s32 isSoftFireOn;
    s32 oldFire;
    s32 v12;
    s32 isHardFireOn;
    if ((u8)mStateMachine.mState != cState_DosunWait || isFlagOn(0)) {
        s32 i = 0;
        s32 v2 = i;
        do {
            s32 fireOwner = (s32)((u8*)this + i * 8);
            if (bits(mAlpha) == 0x3F800000) {
                s32 v4 = field<s32>(fireOwner, 0xBA4);
                if (v4 != 0 && field<s32>(v4, 0x1C) == field<s32>(fireOwner, 0xBA8)) {
                    s32 v5 = field<s32>(v4, 0x3C);
                    if ((v5 & 4) != 0 || (v5 & 64) != 0) {
                        isHardFireOn = 1;
                        goto L3B;
                    }
                    s32 v6 = field<s32>(v4, 0x20);
                    if (v6 != 0 && field<s32>(v4, 0x24) == field<s32>(v6, 0xC)) {
                        if (field<s32>(v6, 0x4) > 0) goto LAA;
                        goto L3D;
                    }
                }
                isHardFireOn = 0;
            L3B:;
                if (isHardFireOn != 0) goto LAA;
            L3D:;
                const char* hardFireName = sEnemyHagureBossHardFireNames[i].cstr();
                if (!mEventPlayer.mEffects) {
                    field<s32>(fireOwner, 0xBA4) = v2;
                    field<s32>(fireOwner, 0xBA8) = v2;
                } else {
                    xlink::EventELink* eventELink = (xlink::EventELink*)field<s32>(fireOwner, 0xBA4);
                    if (eventELink && eventELink->mId == field<s32>(fireOwner, 0xBA8)) eventELink->fade();
                    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newFire), mEventPlayer.mEffects, hardFireName);
                    copy<2>((void*)(fireOwner + 0xBA4), ((xlink::HandleELink*)newFire));
                }
                oldFire = field<s32>(fireOwner, 0xBCC);
                if (oldFire == 0 || field<s32>(oldFire, 0x1C) != field<s32>(fireOwner, 0xBD0)) goto LAA;
                v12 = field<s32>(oldFire, 0x20);
                s32 v13 = oldFire + 32;
                if (v12 == 0 || field<s32>(v13, 0x4) != field<s32>(v12, 0xC) || field<s32>(v12, 0x4) <= 0) goto LA6;
            } else {
                s32 v14 = field<s32>(fireOwner, 0xBCC);
                if (v14 != 0 && field<s32>(v14, 0x1C) == field<s32>(fireOwner, 0xBD0)) {
                    s32 v15 = field<s32>(v14, 0x3C);
                    if ((v15 & 4) != 0 || (v15 & 64) != 0) {
                        isSoftFireOn = 1;
                        goto L78;
                    }
                    s32 v16 = field<s32>(v14, 0x20);
                    if (v16 != 0 && field<s32>(v14, 0x24) == field<s32>(v16, 0xC)) {
                        if (field<s32>(v16, 0x4) > 0) goto LAA;
                        goto L7A;
                    }
                }
                isSoftFireOn = 0;
            L78:;
                if (isSoftFireOn != 0) goto LAA;
            L7A:;
                const char* softFireName = sEnemyHagureBossSoftFireNames[i].cstr();
                if (!mEventPlayer.mEffects) {
                    field<s32>(fireOwner, 0xBCC) = v2;
                    field<s32>(fireOwner, 0xBD0) = v2;
                } else {
                    xlink::EventELink* eventELink2 = (xlink::EventELink*)field<s32>(fireOwner, 0xBCC);
                    if (eventELink2 && eventELink2->mId == field<s32>(fireOwner, 0xBD0)) eventELink2->fade();
                    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newFire), mEventPlayer.mEffects, softFireName);
                    copy<2>((void*)(fireOwner + 0xBCC), ((xlink::HandleELink*)newFire));
                }
                oldFire = field<s32>(fireOwner, 0xBA4);
                if (oldFire == 0 || field<s32>(oldFire, 0x1C) != field<s32>(fireOwner, 0xBA8)) goto LAA;
                v12 = field<s32>(oldFire, 0x20);
                s32 v21 = oldFire + 32;
                if (v12 == 0 || field<s32>(v21, 0x4) != field<s32>(v12, 0xC) || field<s32>(v12, 0x4) <= 0) goto LA6;
            }
            field<u8>(v12, 0x280) = 1;
        LA6:;
            field<s32>(oldFire, 0x3C) = field<s32>(oldFire, 0x3C) & ~4 | 8;
        LAA:;
            i++;
        } while ((u32)i < 5);
    }
}

// Until it can be seen again, its body can't be hit.
void EnemyHagureBoss::endAttack()
{
    disableAttack();
    mEnemyFlags &= ~8;
    if (mAlpha < 1.0f) mBodyShape->mAttribute = 0x247;
}

EnemyHagureBoss::~EnemyHagureBoss()
{

}

bool EnemyBase::isShadowVisible()
{
    Shadow* shadow = mShadow;
    if (!shadow) return (s32)shadow;
    return shadow->isVisible();
}
