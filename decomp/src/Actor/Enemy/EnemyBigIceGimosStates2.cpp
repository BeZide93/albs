#include "Actor/Enemy/EnemyBigIceGimosStates2.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBigIceGimos.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitKind.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyBigIceGimos::enterDie()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    die(-1);
}

void EnemyBigIceGimos::executeStartUp()
{
    if (isAnimEnd()) mStateMachine.change(2);
}

void EnemyBigIceGimos::exitFall()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x8000;
    mFallCollider->mIsEnabled = false;
    changeHitAttr(mDefaultHitAttr);
}

void EnemyBigIceGimos::exitJump()
{
    mIsHovering = false;
}

void EnemyBigIceGimos::exitMelt()
{
    mEnemyFlags &= ~0x4000;
}

void EnemyBigIceGimos::exitWait()
{
    mEnemyFlags |= 4;
}

void EnemyBigIceGimos::enterFall()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    mGravity = 0.1f;
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x8000;
    mFallCollider->mIsEnabled = true;
    changeHitAttr(mFallHitAttr);
}

void EnemyBigIceGimos::enterJump()
{
    sead::Vector3f target;
    sead::Vector3f toTarget;
    f32 x;
    s32 angle;
    f32 y;
    if (!isPlayerOutOfRange(0.0f)) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 x5 = playerPosition->x;
        y = playerPosition->y;
        target.z = playerPosition->z;
        target.x = x5;
        target.y = y;
    } else {
        target = mStartPosition;
    }
    mVelocity.y = 0.42426407f;
    f32 distanceX = mPosition.x - target.x;
    f32 distanceZ = mPosition.z - target.z;
    toTarget.setSub(target, mPosition);
    f32 toTargetZ = toTarget.z;
    f32 toTargetX = toTarget.x;
    if (toTargetZ == 0.0f && toTargetX == 0.0f) {
        angle = 0;
    } else if (!(toTargetZ >= 0.0f)) {
        if (!(toTargetX >= 0.0f)) {
            if (!(toTargetZ <= toTargetX)) {
                angle = (s32)(s32)0xC0000000 - atanTable(toTargetZ / toTargetX);
            } else {
                angle = atanTable(toTargetX / toTargetZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-toTargetZ >= toTargetX)) {
            angle = atanTable(-toTargetZ / toTargetX) + 0x40000000;
        } else {
            angle = (s32)(s32)0x80000000 - atanTable(toTargetX / -toTargetZ);
        }
    } else if (!(toTargetX >= 0.0f)) {
        if (!(toTargetZ >= -toTargetX)) {
            angle = atanTable(toTargetZ / -toTargetX) + (s32)(s32)0xC0000000;
        } else {
            angle = -atanTable(-toTargetX / toTargetZ);
        }
    } else if (!(toTargetZ >= toTargetX)) {
        angle = 0x40000000 - atanTable(toTargetZ / toTargetX);
    } else {
        angle = atanTable(toTargetX / toTargetZ);
    }
    makeVector(&mVelocity, angle, __builtin_sqrtf(distanceX * distanceX + distanceZ * distanceZ) / 28.284273f);
    mGravity = 0.015f;
    mStartHeight = mPosition.y;
    mHoverTimer.mDuration = 0xF;
    mHoverTimer.mRate = 0.06666667f;
    mHoverTimer.mTime = 0;
    mIsHovering = false;
    changeHitAttr(mDefaultHitAttr);
    setExtraSphere(&sEnemyBigIceGimosSphereOffset, 0, 1.0f);
}

void EnemyBigIceGimos::enterMelt()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    mCollisionBody->mIsEnabled = false;
    disableAttack();
    mEnemyFlags = mEnemyFlags & ~0xA0 | 0x4000;
    mHasDeathEffect = false;
    playSE(sead::SafeString("SE_BigIceGimos_MELT"), NULL);
}

void EnemyBigIceGimos::enterWait()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    setMaterialAnimFrame(1.0f);
    updateMaterialAnim(0);
    mEnemyFlags &= ~0x304;
    mCollisionBody->mIsEnabled = true;
    changeHitAttr(mWaitHitAttr);
    mExtraSphereMask &= ~1;
    setShapeAttribute(mBodyShape, 9, 0, 1);
    setShapeAttribute(mBody2Shape, 9, 0, 1);
    CollisionShape* bodyShape = mBodyShape;
    bodyShape->mFlags = bodyShape->mFlags & ~0x700 | 0x500;
    disablePush();
}

void EnemyBigIceGimos::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != 0) return;
    if (mLife <= 0) {
        mStateMachine.change(8);
        return;
    }
    if (!isOnGround()) {
        mStateMachine.change(3);
        return;
    }
    mStateMachine.change(4);
}

bool EnemyBigIceGimos::onWeaponContact(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (!otherAttr || mRecoilTimer > 0) return false;
    HitKind hitKind = otherAttr->mHitKind;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (hitKind == cHitKind_Sword) {
        sPlayerMgr2->startSwordRecoil(&mPosition, false, 0.2f);
    } else if (hitKind == cHitKind_Hammer) {
        sPlayerMgr2->startHammerRecoil(&mPosition, 0.2f);
    } else if (hitKind == cHitKind_Net) {
        sPlayerMgr2->startNetRecoil(&mPosition, 0.2f);
    }
    mRecoilTimer = 0x1E;
    return true;
}

void EnemyBigIceGimos::enterFixed()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    setMaterialAnimFrame(1.0f);
    updateMaterialAnim(0);
    mEnemyFlags &= ~0x304;
    changeHitAttr(mWaitHitAttr);
    setShapeAttribute(mBodyShape, 9, 0, 1);
    setShapeAttribute(mBody2Shape, 9, 0, 1);
    CollisionShape* bodyShape = mBodyShape;
    bodyShape->mFlags = bodyShape->mFlags & ~0x700 | 0x500;
    disablePush();
}
