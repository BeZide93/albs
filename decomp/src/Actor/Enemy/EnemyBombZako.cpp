#include "Actor/Enemy/EnemyBombZakoParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBombZako.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays19.hpp"
#include "Types.hpp"

extern s32 data_006957F8;
extern s32 data_006957FC;

void EnemyBombZako::postCalc(s32 result)
{
    sead::Matrix34f matrix;
    f32 y = mStartPosition.y;
    if (mPosition.y < y - 0.1f) {
        mPosition.y = y;
        mVelocity.y = 0.0f;
    }
    EnemyBase::postCalc(result);
    s8 state = mStateMachine.mState;
    if (state != 3 && state != 4) {
        s32 v3 = sEnemyBombZakoFloatStep + mFloatPhase;
        mFloatPhase = v3;
        f32* p = &sSinCosTable[((u32)v3 >> 0x18) * 4];
        f32 floatHeight = mFloatHeight;
        mFloatHeight = floatHeight + (1.0f + (*p + p[1] * ((f32)(u32)(v3 & 0xFFFFFF) * 5.9604645e-8f)) * 0.4f - floatHeight) * 0.3f;
    }
    f32 floatHeight2 = mFloatHeight;
    matrix.m[0][0] = 1.0f;
    matrix.m[0][1] = 0.0f;
    matrix.m[0][2] = 0.0f;
    matrix.m[1][0] = 0.0f;
    matrix.m[1][1] = 1.0f;
    matrix.m[1][2] = 0.0f;
    matrix.m[2][0] = 0.0f;
    matrix.m[2][1] = 0.0f;
    matrix.m[2][2] = 1.0f;
    matrix.m[0][3] = 0.0f;
    matrix.m[1][3] = floatHeight2;
    matrix.m[2][3] = 0.0f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    multiplyMatrix(&model->mMatrix, &mModel->mMatrix, &matrix);
    mModel->updateMatrix();
}

void EnemyBombZako::enterDie()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mIsRespawning = false;
    mTimer.mDuration = 5;
    mTimer.mRate = 0.2f;
    mTimer.mTime = 0;
    mRespawnTimer.mDuration = 0x14A;
    mRespawnTimer.mRate = 0.003030303f;
    mRespawnTimer.mTime = 0;
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
}

void EnemyBombZako::enterMove()
{
    mTargetAngle = getRandom()->getU32(4) << 0x1E;
    mIsTurning = false;
    s32 v = (s32)getRandom()->getU32(0x3C) + 0x3C;
    mTimer.mDuration = v;
    if (v == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)v;
    }
    mTimer.mTime = 0;
}

void EnemyBombZako::enterWait()
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    s32 v = (s32)getRandom()->getU32(0x3C) + 0x3C;
    mTimer.mDuration = v;
    if (v == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)v;
    }
    mTimer.mTime = 0;
}

void EnemyBombZako::executeReaction()
{
    disableAttack();
    mEnemyFlags &= ~128;
    if ((u8)mReaction->mStateMachine.mState == cState_Wait) mStateMachine.change(cState_Die);
}

void EnemyBombZako::executeSearchMove()
{
    sead::Vector3f vector;
    f32 y;
    if (mPosition.y > mStartPosition.y + 2.3f) {
        mStateMachine.change(cState_Die);
        return;
    }
    if (!mIsTurning) {
        f32 x = sead::Vector3f::zero.x;
        y = sead::Vector3f::zero.y;
        vector.z = sead::Vector3f::zero.z;
        vector.x = x;
        vector.y = y;
        vector.setSub(*Actor::getPlayerPosition(), mPosition);
        mTargetAngle = angleOf(vector);
    }
    chaseRate(&mMoveAngle, mTargetAngle, 0xB60B60, 0x2222222, 1.0f);
    mAngle = 0;
    f32 speed = mSpeed;
    f32 y2 = mVelocity.y;
    f32 x11 = speed + (0.04f - speed) * 0.04f;
    mSpeed = x11;
    setVelocity(mMoveAngle, x11);
    mVelocity.y = y2;
    mIsTurning = false;
}

void EnemyBombZako::enterReaction()
{
    disableAttack();
    mEnemyFlags &= ~128;
    playSE(sead::SafeString("SE_BombZako_APPEAR"), NULL);
}

void EnemyBombZako::enterSearchMove()
{
    mIsTurning = false;
    s32 v = (s32)getRandom()->getU32(0x3C) + 0x3C;
    mTimer.mDuration = v;
    if (v == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)v;
    }
    mTimer.mTime = 0;
}

EnemyReactionKind EnemyBombZako::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind v;
    s8 state = mStateMachine.mState;
    if (state == 3 || state == 4) {
        v = cRT_None;
    } else if (reaction == cRT_TornadoFreeze) {
        v = cRT_ZeroKnockBack;
    } else {
        v = shiftKnockBack(cRT_ZeroKnockBack, -1, 1);
        mStatus |= 128;
    }
    return v;
}

void EnemyBombZako::calc()
{
    setKnockBackAnim(1, 0, 0x7FFF);
    if (!updateDamage()) return;
    setLife(getLifeMax());
    s8 state = mStateMachine.mState;
    if (state != 3 && state != 4 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyBombZako::executeDie()
{
    sead::Vector3f toPlayer;
    s32 handle[2];
    if (!mIsRespawning) {
        f32 floatHeight = mFloatHeight;
        if (floatHeight > 0.0f) {
            f32 newFloatSpeed = mFloatSpeed - 0.0125f;
            if (newFloatSpeed < -0.8f) newFloatSpeed = -0.8f;
            mFloatSpeed = newFloatSpeed;
            mFloatHeight = floatHeight + newFloatSpeed;
        }
        if (mFloatHeight > 0.1f) return;
        mFloatHeight = 0.0f;
    } else {
        s32 phase = sEnemyBombZakoFloatStep + mFloatPhase;
        mFloatPhase = phase;
        f32* entry = &sSinCosTable[((u32)phase >> 0x18) * 4];
        mFloatHeight = 1.0f + (*entry + entry[1] * ((f32)(u32)(phase & 0xFFFFFF) * 5.9604645e-8f)) * 0.4f;
    }
    if ((s32)mTimer.mTime == 1) {
        mEnemyFlags &= ~3;
        mModelScale.x = 0.1f;
        mModelScale.y = 0.1f;
        mModelScale.z = 0.1f;
        mEnemyFlags &= ~0x34;
        mParts.enableAttacks(0);
        mPrevPosition = mStartPosition;
        mPosition = mStartPosition;
    }
    if ((s32)mTimer.mTime == 0) {
        toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
        s32 playerAngle = angleOf(toPlayer);
        spawnEnemyBomb(&mPosition, playerAngle, mId);
        mVelocity.y = 0.0f;
    }
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
    } else {
        if (mRespawns == 0) {
            mEnemyFlags |= 0x1000;
            return;
        }
        u32 time2 = mRespawnTimer.mTime;
        if (mRespawnTimer.mDuration <= time2) {
            mEnemyFlags |= 3;
            f32 x13 = mModelScale.x;
            f32 scale = x13 + (1.0f - x13) * 0.1f;
            mModelScale.x = scale;
            mModelScale.y = scale;
            mModelScale.z = scale;
            if (mModelScale.x > 0.9f) {
                if (!mIsRespawning) {
                    mModelScale.x = 1.0f;
                    mModelScale.y = 1.0f;
                    mModelScale.z = 1.0f;
                    playAnim(0, -1, 0);
                    mIsRespawning = true;
                }
                mEnemyFlags |= 0x34;
                mParts.enableAttacks(1);
                enableAttack();
                mEnemyFlags |= 128;
                playAnim(0, -1, 0);
                mStateMachine.change(cState_Wait);
            }
        } else {
            mRespawnTimer.mTime = (s32)time2 + 1;
            if ((s32)((s32)time2 + 1) == 0xD2) {
                xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                if (effects) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)handle, effects, "Appear");
                playSE(sead::SafeString("SE_BombZako_SMOKE"), NULL);
            }
        }
    }
}

bool EnemyBombZako::onCollide(ContactInfo* contact)
{
    sead::Vector3f toTarget2;
    sead::Vector3f toTarget;
    s32 b34;
    s32 b30;
    s32 b2c;
    f32 x;
    f32 y = contact->mNormal.y;
    s8 state = mStateMachine.mState;
    if (!(y > 0.0f)) y = -y;
    s32 v = state;
    s32 v2 = 3;
    if (v != v2) {
        v = state;
        v2 = 4;
    }
    s32 v3 = bits(y);
    if (v != v2 && 0x3ECCCCCD > v3) {
        s32 wallAngle = angleOf(contact->mNormal);
        b34 = mMoveAngle - wallAngle + (s32)(s32)0x80000000;
        s32 wallTurn = absAngle(&b34);
        if (wallTurn < 0x60000000) {
            if (mChasesPlayer == 0) {
                toTarget.setSub(mStartPosition, mPosition);
                mTargetAngle = angleOf(toTarget);
                mVelocity.x = 0.0f;
                mVelocity.z = 0.0f;
            } else {
                toTarget2.setSub(*Actor::getPlayerPosition(), mPosition);
                s32 playerAngle = angleOf(toTarget2);
                s32 quarter = (u32)(wallTurn + 0x20000000) >> 0x1E;
                s32 v11 = playerAngle;
                if (quarter == (s32)((u32)(playerAngle + 0x20000000) >> 0x1E)) {
                    b30 = v11 - ((quarter << 0x1E) + 0x55555555);
                    s32 firstTurn = absAngle(&b30);
                    b2c = v11 - ((quarter << 0x1E) + (s32)(s32)0xAAAAAAAB);
                    if ((u32)firstTurn < (u32)absAngle(&b2c)) {
                        playerAngle = (quarter << 0x1E) + 0x55555555;
                    } else {
                        playerAngle = (quarter << 0x1E) + (s32)(s32)0xAAAAAAAB;
                    }
                }
                mTargetAngle = playerAngle;
            }
            mIsTurning = true;
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyBombZako::executeMove()
{
    sead::Vector3f toStart;
    s32 nextState;
    f32 x;
    if (!(mPosition.y > mStartPosition.y + 2.3f)) {
        if (!mIsTurning) {
            u32 time = mTimer.mTime;
            if (time >= mTimer.mDuration) {
                nextState = 0;
                goto L3E;
            }
            mTimer.mTime = (s32)time + 1;
        }
        if (chaseRate(&mMoveAngle, mTargetAngle, 0xB60B60, 0x2222222, 1.0f)) {
            if (getStartDistanceSqXZ() <= 16.0f) {
                mIsTurning = false;
            } else if (!mIsTurning) {
                toStart.setSub(mStartPosition, mPosition);
                mTargetAngle = angleOf(toStart);
                mVelocity.x = 0.0f;
                mVelocity.z = 0.0f;
                mIsTurning = true;
                return;
            }
            mAngle = 0;
            f32 velocityY = mVelocity.y;
            f32 speed = mSpeed;
            f32 newSpeed = speed + (0.04f - speed) * 0.04f;
            mSpeed = newSpeed;
            setVelocity(mMoveAngle, newSpeed);
            mVelocity.y = velocityY;
        }
        return;
    }
    nextState = 4;
L3E:;
    mStateMachine.change(nextState);
}

void EnemyBombZako::executeWait()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(mChasesPlayer == 0 ? 1 : 2);
    }
    mAngle = 0;
    f32 speed = mSpeed;
    f32 y = mVelocity.y;
    f32 x5 = speed + (0.0f - speed) * 0.04f;
    mSpeed = x5;
    setVelocity(mMoveAngle, x5);
    mVelocity.y = y;
}

EnemyBombZako::EnemyBombZako(ActorParam* param)
    : EnemyBase(param, &sEnemyBombZakoParam)
{
    mStateMachine.mOwner = NULL;
    s32 v = data_006957F8;
    mOwnCollisionDelegate.mFunction[1] = data_006957FC;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v;
    mSpeed = 0.0f;
    mFloatHeight = 0.0f;
    mFloatSpeed = 0.0f;
    mTargetAngle = 0;
    mFloatPhase = 0;
    mMoveAngle = 0;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mRespawnTimer.mTime = 0;
    mRespawnTimer.mDuration = 0;
    mRespawnTimer.mRate = 1.0f;
    mIsTurning = false;
    mIsRespawning = false;
    createAnim(4);
    for (s32 i = 0; i < 4; i++) {
        addAnim(i, sEnemyBombZakoAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyBombZako::enterWait, &EnemyBombZako::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyBombZako::enterMove, &EnemyBombZako::executeMove, NULL);
    mStateMachine.registerState(cState_SearchMove, "cState_SearchMove", &EnemyBombZako::enterSearchMove, &EnemyBombZako::executeSearchMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyBombZako::enterReaction, &EnemyBombZako::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyBombZako::enterDie, &EnemyBombZako::executeDie, NULL);
    playAnim(0, -1, 0);
    s32 v12 = (s32)(getRandom()->getU32(4) << 0x1E) + 0x20000000 >> 0x1E << 0x1E;
    mTargetAngle = v12;
    mMoveAngle = v12;
    f32 x21 = (f32)param->mArgs[1];
    if (x21 < 0.0f) {
        x21 = 0.0f;
    } else if (x21 > 1.0f) {
        x21 = 1.0f;
    }
    mRespawns = toInt(x21);
    f32 x22 = (f32)param->mArgs[2];
    if (x22 < 0.0f) {
        x22 = 0.0f;
    } else if (x22 > 1.0f) {
        x22 = 1.0f;
    }
    mChasesPlayer = toInt(x22);
    setMoveKind(1);
    if (!checkChance(0x32)) {
        if (mChasesPlayer == 0) {
            mStateMachine.change(cState_Move);
        } else {
            mStateMachine.change(cState_SearchMove);
        }
    } else {
        mStateMachine.change(cState_Wait);
    }
    mFloatPhase = toInt((sGlobalRandom->getF32() * 360.0f + -180.0f) * 11930464.0f);
    setKnockBackAnim(1, 0, 0x7FFF);
    mStunAnim = 1;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    mEnemyFlags &= ~0x8000;
    setLaunchAnim(2, -1);
    mAngle = 0;
}

EnemyBombZako::~EnemyBombZako()
{

}
