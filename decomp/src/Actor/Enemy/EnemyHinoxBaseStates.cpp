#include "Actor/Enemy/EnemyHinoxBaseStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyHinoxBase.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Collision/Collider.hpp"
#include "Collision/HitAttr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/RandomSpread.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyHinoxBase::executeRunEd()
{
    s32 nextState;
    if (isAnimEnd()) {
        if (isPlayerInFront()) {
            nextState = 0xA;
        } else {
            nextState = 4;
        }
        mStateMachine.change(nextState);
    }
}

void EnemyHinoxBase::executeRunSt()
{
    if (isAnimEnd()) mStateMachine.change(cState_Walk);
}

void EnemyHinoxBase::executeThrow()
{
    sead::Matrix34f bombMatrix;
    sead::Vector3f position;
    s32 angleOffset;
    f32 x;
    if ((s32)mStateMachine.mTimer == 0x21) {
        u32 random = getRandom()->getU32();
        s32 angle = mAngle;
        if ((s32)(random & 1) == 0) {
            s32 thrownNum = mBombNum - mBombsLeft;
            s32 v4 = (thrownNum * 7 * 3 - (thrownNum << 6)) * 0x7F;
            angleOffset = v4 * 0x4001;
        } else {
            angleOffset = (mBombNum - mBombsLeft) * 0x5555555;
        }
        s32 throwAngle = angle + (angleOffset << 1);
        s32 bombJoint = mBombJoint;
        nn::math::MTX34Copy(&bombMatrix, &mModel->mSkeletonState->mMatrices[bombJoint]);
        position.x = bombMatrix.m[0][3];
        f32 height = bombMatrix.m[1][3] + 1.0f;
        position.z = bombMatrix.m[2][3];
        position.y = height;
        s32 actorId = getActorId();
        s32 id = mId;
        if (actorId != cActorId_EnemyHinox) {
            spawnBomb(&position, throwAngle, 5, id, -1.0f);
        } else {
            spawnBomb(&position, throwAngle, 2, id, -1.0f);
        }
        mBombsLeft--;
    }
    if (isAnimEnd()) {
        if (mBombsLeft > 0) {
            mStateMachine.change(cState_Throw);
            return;
        }
        mStateMachine.change(cState_Wait);
    }
}

void EnemyHinoxBase::enterDie()
{
    f32 x;
    die(-1);
    mEnemyFlags &= ~128;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyHinoxBase::enterFall()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(7, -1, 0);
    setAnimSpeed(0.0f);
    playSE(sead::SafeString("SE_EN_FALL"), NULL);
}

void EnemyHinoxBase::enterWait()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    HitAttr* hitAttr = getHitAttr(0);
    mAttack->mAttr.mDamage = hitAttr->mAttack;
    mEnemyFlags |= 128;
    s32 frames = toInt(getRandomSpread(getRandom(), 30.0f)) + 0x3C;
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, -1, 0);
}

void EnemyHinoxBase::enterWalk()
{
    s32 damage;
    Collider* attackCollider;
    Collider* attack = mAttack;
    if (!mIsRunning) {
        attack->mAttr.mDamageKind = 0;
        HitAttr* hitAttr = getHitAttr(0);
        damage = hitAttr->mAttack;
        attackCollider = mAttack;
    } else {
        attack->mAttr.mDamageKind = 2;
        HitAttr* hitAttr3 = getHitAttr(0);
        attackCollider = mAttack;
        damage = (-1) & hitAttr3->mAttack << 1;
    }
    attackCollider->mAttr.mDamage = damage;
    s32 targetAngle = mTargetAngle;
    makeVector(&mRunVelocity, targetAngle, 0.14f);
    makeVector(&mVelocity, targetAngle, 0.04f);
    mEnemyFlags |= 128;
    playAnim(mWalkAnim, -1, 0);
    setAnimSpeed(1.0f);
    mWalkStartPosition = mPosition;
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    easeOutAngle->mFrom = 0.3f;
    easeOutAngle->mTo = 1.0f;
    easeOutAngle->mStep = 0.05f;
    easeOutAngle->mValue = 0.3f;
    easeOutAngle->mProgress = 0.0f;
    EaseOutAngle* easeOutAngle2 = mEaseOutAngle;
    easeOutAngle2->mValue = easeOutAngle2->mFrom;
    easeOutAngle2->mProgress = 0.0f;
}

void EnemyHinoxBase::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Fall) {
        if (mLife > 0) {
            mEnemyFlags |= 128;
            mStateMachine.change(cState_RotateForThrow);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyHinoxBase::enterRunEd()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    HitAttr* hitAttr = getHitAttr(0);
    mAttack->mAttr.mDamage = hitAttr->mAttack;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(4, -1, 0);
    setAnimSpeed(1.0f);
}

void EnemyHinoxBase::enterRunSt()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(2, -1, 0);
    setAnimSpeed(1.0f);
}

void EnemyHinoxBase::enterThrow()
{
    f32 x;
    playAnim(7, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyHinoxBase::executeAngryThrow()
{
    s32 ba0[30];
    f32 x;
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer == 0x21) {
        s32 bombJoint = mBombJoint;
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)ba0 + 0x18), &mModel->mSkeletonState->mMatrices[bombJoint]);
        field<s32>(ba0, 0x8) = field<s32>(ba0, 0x24);
        f32 height = field<f32>(ba0, 0x34) + 0.2f;
        field<s32>(ba0, 0x10) = field<s32>(ba0, 0x44);
        field<f32>(ba0, 0xC) = height;
        ((sead::Vector3f*)((s32)ba0 + 0x68))->setSub(*Actor::getPlayerPosition(), *(sead::Vector3f*)((s32)ba0 + 8));
        copy<3>((void*)((s32)ba0 + 0x50), (void*)((s32)ba0 + 0x68));
        s32 throwAngle = angleOf(*(sead::Vector3f*)((s32)ba0 + 0x50));
        s32 playerAngle = throwAngle;
        field<s32>(ba0, 0x48) = mAngle - playerAngle;
        if ((u32)absAngle((s32*)((s32)ba0 + 0x48)) > 0x20000000) {
            throwAngle = mAngle + (s32)(s32)0xE0000000;
            field<s32>(ba0, 0x68) = throwAngle - playerAngle;
            s32 leftDifference = absAngle((s32*)((s32)ba0 + 0x68));
            field<s32>(ba0, 0x6C) = mAngle - playerAngle;
            if ((u32)leftDifference > (u32)absAngle((s32*)((s32)ba0 + 0x6C))) throwAngle = mAngle + 0x20000000;
        }
        f32 toPlayerX = field<f32>(ba0, 0x50);
        f32 toPlayerZ = field<f32>(ba0, 0x58);
        f32 playerDistance = __builtin_sqrtf(toPlayerX * toPlayerX + toPlayerZ * toPlayerZ) * 0.9f;
        if (playerDistance < 4.5f) playerDistance = 4.5f;
        s32 actorId = getActorId();
        f32 throwDistance = playerDistance;
        s32 id = mId;
        if (actorId != cActorId_EnemyHinox) {
            spawnBomb((sead::Vector3f*)((s32)ba0 + 8), throwAngle, 5, id, throwDistance);
        } else {
            spawnBomb((sead::Vector3f*)((s32)ba0 + 8), throwAngle, 2, id, throwDistance);
        }
        mBombsLeft--;
    } else if ((s32)timer > 0x21) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 offsetX = mPosition.x - playerPosition->x;
        f32 offsetZ = mPosition.z - playerPosition->z;
        if (offsetX * offsetX + offsetZ * offsetZ < 16.0f) mHasPlayerComeNear = true;
    }
    ((sead::Vector3f*)ba0)->setSub(*Actor::getPlayerPosition(), mPosition);
    copy<3>((void*)((s32)ba0 + 0x5C), ba0);
    approach(&mAngle, angleOf(*(sead::Vector3f*)((s32)ba0 + 0x5C)), 0.05f);
    if (isAnimEnd()) {
        if (!mHasPlayerComeNear) {
            if (mBombsLeft > 0) {
                mStateMachine.change(cState_AngryThrow);
                return;
            }
            mStateMachine.change(cState_Wait);
            return;
        }
        mIsRunning = true;
        ((sead::Vector3f*)ba0)->setSub(*Actor::getPlayerPosition(), mPosition);
        copy<3>((void*)((s32)ba0 + 0x18), ba0);
        mTargetAngle = angleOf(*(sead::Vector3f*)((s32)ba0 + 0x18));
        mTimer.mDuration = 0x2D;
        mTimer.mRate = 0.022222223f;
        mTimer.mTime = 0;
        mWalkAnim = 3;
        mBombsLeft = 0;
        mStateMachine.change(cState_RunSt);
    }
}

void EnemyHinoxBase::executeRotateWait()
{
    s32 difference;
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    easeOutAngle->mValue = stepEaseOut(&easeOutAngle->mProgress, easeOutAngle->mFrom, easeOutAngle->mTo, easeOutAngle->mStep);
    s32 angle = mEaseOutAngle->getAngle();
    mAngle = angle;
    makeVector(&mVelocity, angle, mTurnSpeed);
    mVelocity.y = 0.0f;
    difference = mAngle - mTargetAngle;
    s32 absDifference = absAngle(&difference);
    if ((u32)absDifference < 0x2222222) {
        mVelocity = mWalkVelocity;
        mStateMachine.change(mIsRunning ? 1 : 2);
    }
}

void EnemyHinoxBase::enterReaction()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~128;
}
