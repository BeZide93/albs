#include "Actor/Enemy/EnemyCoppi.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyCoppiFallState.hpp"
#include "Actor/Enemy/EnemyCoppiShootState.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShotKind.hpp"
#include "Actor/Object/ObjEnemyFireBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PerspectiveProjectionParts.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays18.hpp"
#include "Types.hpp"

void EnemyCoppi::readStick(sead::Vector2f* stick, f32* outLength, s32* outAngle, s32* outRawAngle)
{
    f32 x;
    f32 y;
    s32 stickIgnoreFrames = mStickIgnoreFrames;
    if (stickIgnoreFrames != 0) mStickIgnoreFrames = stickIgnoreFrames - 1;
    s32 stickRampFrames = mStickRampFrames;
    if (stickRampFrames != 0) mStickRampFrames = stickRampFrames - 1;
    if (mStickIgnoreFrames != 0) {
        *outLength = 0.0f;
    } else {
        x = stick->x;
        y = stick->y;
        f32 x2 = __builtin_sqrtf(x * x + y * y);
        *outLength = x2;
        if (x2 > 1.0f) x2 = 1.0f;
        *outLength = x2;
        s32 stickRampFrames2 = mStickRampFrames;
        if (stickRampFrames2 != 0) {
            s32 stickRampDuration = mStickRampDuration;
            if ((u32)stickRampFrames2 <= (u32)stickRampDuration) *outLength = (f32)(u32)(stickRampDuration - stickRampFrames2) / (f32)(u32)stickRampDuration * x2;
        }
    }
    s32 v = getAngle(stick->y, stick->x) + 0x40000000;
    *outRawAngle = v;
    *outAngle = v;
}

void EnemyCoppi::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (damage->mDamage == 0) playReflectSound(damage->mKind, 0);
    if (((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) || mLife <= 0) return;
    if (damage->mDamage == 0) {
        playAnim(2, 0, 0);
        return;
    }
    playAnim(3, -1, 0);
}

EnemyReactionKind EnemyCoppi::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    mStatus |= 128;
    return reaction;
}

void EnemyCoppi::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 2 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyCoppi::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyCoppi::executeWalk()
{
    sead::Vector3f vector2;
    s32 b88[3];
    s32 b7c;
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    s32 b3c;
    s32 b38;
    f32 x19;
    f32 x21;
    f32 z;
    f32 x;
    s32 isPlayerFacing;
    s32 wasPlayerFacing;
    f32 m;
    EnemyCoppiFallState fallState = mFallState;
    if (fallState == cEnemyCoppiFallState_Ground) {
        bool v = isOnGround();
        if (v) {
            mAirFrames = 0;
        } else {
            s32 airFrames = mAirFrames + 1;
            mAirFrames = airFrames;
            if ((u32)airFrames >= 2) {
                playSE(sead::SafeString("SE_EN_FALL"), NULL);
                mFallState = cEnemyCoppiFallState_Started;
            }
        }
    } else if (fallState == cEnemyCoppiFallState_Started) {
        mAirFrames = 0;
        mFallState = cEnemyCoppiFallState_Falling;
    } else if (fallState == cEnemyCoppiFallState_Falling) {
        mAirFrames = 0;
        bool v5 = isOnGround();
        if (v5) {
            playSE(sead::SafeString("SE_Koppi_LAND"), NULL);
            mFallState = cEnemyCoppiFallState_Ground;
        }
    }
    field<s32>(b88, 0x0) = 0;
    PadMgr* sPadMgr2 = sPadMgr;
    readStick(&sPadMgr2->mPads[2].mBase.mLeftStick, &mStickLength, &mStickAngle, (s32*)b88);
    f32 stickLength = mStickLength;
    f32 x13 = sPadMgr2->mPads[2].mBase.mLeftStick.x;
    f32 y = sPadMgr2->mPads[2].mBase.mLeftStick.y;
    bool isScaled = Actor::isPlayerScaled();
    if (!isScaled && (stickLength == 0.0f ? 1 : 0) == 0) {
        s32 angleRounding = degToAngle(22.5f);
        makeVector((sead::Vector3f*)&matrix, (u32)(angleRounding + getAngle(x13, y)) >> 0x1D << 0x1D, stickLength);
        matrix.m[0][1] = 0.0f;
        m = matrix.m[0][0];
        f32 stickX = mStickX;
        f32 m2 = matrix.m[0][2];
        f32 x18 = (m - stickX) * 0.35f;
        if (!(x18 > 0.0f)) x18 = -x18;
        if (x18 < 0.01f) {
            x18 = 0.01f;
        } else if (x18 > 3.40282347e38f) {
            x18 = 3.40282347e38f;
        }
        if (!(stickX < m)) {
            if (!(stickX > m)) goto L99;
            x19 = stickX - x18;
            if (!(x19 <= m) && !(x19 > stickX)) goto L98;
        } else {
            x19 = stickX + x18;
            if (!(m <= x19) && !(stickX > x19)) goto L98;
        }
        mStickX = m;
        goto L99;
    L98:;
        mStickX = x19;
    L99:;
        f32 stickZ = mStickZ;
        f32 x20 = (m2 - stickZ) * 0.35f;
        if (!(x20 > 0.0f)) x20 = -x20;
        if (x20 < 0.01f) {
            x20 = 0.01f;
        } else if (x20 > 3.40282347e38f) {
            x20 = 3.40282347e38f;
        }
        if (!(stickZ < m2)) {
            if (!(stickZ > m2)) goto LC0;
            x21 = stickZ - x20;
            if (!(x21 <= m2) && !(x21 > stickZ)) goto LBF;
        } else {
            x21 = stickZ + x20;
            if (!(m2 <= x21) && !(stickZ > x21)) goto LBF;
        }
        mStickZ = m2;
        goto LC0;
    LBF:;
        mStickZ = x21;
    LC0:;
        f32 x22 = -(mStickX * 0.1f);
        mVelocity.x = x22;
        f32 x23 = mStickZ * 0.1f;
        mVelocity.z = x23;
        if (mIsSlow) {
            mVelocity.x = x22 * 0.65f;
            mVelocity.z = x23 * 0.65f;
        }
        s32 angle5 = getAngle(-m, m2);
        mTargetAngle = angle5;
        chase(&mAngle, angle5, 0x10000000);
        changeAnim(1, -1, 0);
        f32 stickX2 = mStickX;
        f32 stickZ2 = mStickZ;
        if (__builtin_sqrtf(stickX2 * stickX2 + stickZ2 * stickZ2) >= 0.01f) {
            f32 x28 = mVelocity.x;
            z = mVelocity.z;
            f32 x29 = __builtin_sqrtf(x28 * x28 + z * z) * 20.0f;
            if (x29 < 0.1f) x29 = 0.1f;
            setAnimSpeed(x29);
        } else {
            setAnimSpeed(0.0f);
        }
        if (!mIsSlow) {
            s32 playerAngle = *sPlayerMgr->mPlayerAngle;
            vector2.setSub(*Actor::getPlayerPosition(), mPosition);
            s32 angleToPlayer = getAngle(vector2.x, vector2.z);
            b3c = playerAngle - mAngle;
            s32 v23 = absAngle(&b3c);
            if ((u32)v23 > 0x7C71C71C) {
                b38 = mAngle - angleToPlayer;
                s32 v24 = absAngle(&b38);
                if (0xE38E38E > (u32)v24) {
                    isPlayerFacing = 1;
                    goto L12B;
                }
            }
            isPlayerFacing = 0;
        L12B:;
            EnemyCoppiShootState shootState = mShootState;
            if (shootState == cEnemyCoppiShootState_Ready) {
                wasPlayerFacing = mWasPlayerFacing;
                if (wasPlayerFacing == 0 && isPlayerFacing != 0) {
                    mShootState = cEnemyCoppiShootState_Shot;
                    s32 joint = mModel->findJoint("head");
                    nn::math::MTX34Copy(&matrix, &mModel->mSkeletonState->mMatrices[joint]);
                    vector.x = matrix.m[0][3];
                    vector.y = matrix.m[1][3];
                    vector.z = matrix.m[2][3];
                    s32 shotAngle = (u32)(mAngle + angleRounding) >> 0x1D << 0x1D;
                    b7c = mId;
                    createEnemyShot(&vector, shotAngle, &b7c, cEnemyShotKind_FireBall, 0);
                }
            } else {
                wasPlayerFacing = (s32)&mShootTimer;
                if (shootState == cEnemyCoppiShootState_Shot) {
                    wasPlayerFacing = 0xA;
                    mShootState = cEnemyCoppiShootState_Wait;
                    mShootTimer = wasPlayerFacing;
                } else if (shootState == cEnemyCoppiShootState_Wait) {
                    u8 shootTimer = mShootTimer;
                    if (shootTimer != 0) {
                        s32 nextShootTimer = (u8)(shootTimer - 1);
                        field<u8>(wasPlayerFacing, 0x0) = nextShootTimer;
                        if (nextShootTimer != 0) goto L16C;
                    }
                    mShootState = cEnemyCoppiShootState_Ready;
                }
            }
        L16C:;
            mWasPlayerFacing = isPlayerFacing;
        }
    } else {
        mVelocity.z = 0.0f;
        mVelocity.x = 0.0f;
        changeAnim(0, -1, 0);
        chase(&mAngle, mTargetAngle, 0x10000000);
    }
}

EnemyCoppi::EnemyCoppi(const char* a1)
    : EnemyBase((ActorParam*)a1, &sEnemyCoppiParam)
{
    sead::Vector3f vector;
    f32 x;
    mStateMachine.mOwner = NULL;
    copy<2>(&mStickX, (void*)&sVector2Zero);
    mIsSlow = false;
    mWasPlayerFacing = false;
    mShootState = cEnemyCoppiShootState_Ready;
    mShootTimer = 0;
    mTargetAngle = 0;
    mStickIgnoreFrames = 0;
    mStickRampFrames = 0;
    mStickRampDuration = 0;
    mStickLength = 0.0f;
    mStickAngle = 0;
    mFallState = cEnemyCoppiFallState_Ground;
    mAirFrames = 0;
    s32 v = (u16)mArgs[1] == 0 ? 1 : 0;
    mIsSlow = v;
    if (v == 0) changeHitAttr(getHitAttr(1));
    createAnim(8);
    for (s32 i = 0; i < 8; i++) {
        addAnim(i, sEnemyCoppiAnimNames[i]);
    }
    startAnim();
    if (!mIsSlow) {
        createMaterialAnim(1);
        addMaterialAnim(0, "Coppi");
        startMaterialAnim();
        playMaterialAnim(0, 0);
        setMaterialAnimFrame(1.0f);
    }
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyCoppi::enterWalk, &EnemyCoppi::executeWalk, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyCoppi::enterReaction, &EnemyCoppi::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyCoppi::enterDie, &EnemyCoppi::executeDie, NULL);
    mStateMachine.change(cState_Walk);
    mEnemyFlags |= 0x8000;
    setKnockBackTurn(-1, 0x7FFF);
    setDieTurn(-1, 0x7FFF, false);
    setDieKnockBack(4, 5, -1, 0.23f, 0.03f, 0x16, false, 0x7FFF);
    vector.x = 0.0f;
    vector.y = 0.7f;
    vector.z = -0.5f;
    setExtraSphere(&vector, 0, 0.5f);
    mStickIgnoreFrames = 0;
    mStickRampFrames = 0;
    mStickRampDuration = 0;
    mStickLength = 0.0f;
    mStickAngle = 0;
    setLaunchAnim(7, -1);
    mStunAnim = 6;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setFallAnim(7);
}

EnemyCoppi::~EnemyCoppi()
{

}
