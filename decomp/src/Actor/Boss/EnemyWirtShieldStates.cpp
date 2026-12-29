#include "Actor/Boss/EnemyWirtShieldStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Actor/Boss/EnemyWirtShield.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionShape.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyWirtShield::executeAppear()
{
    f32 x;
    EnemyWirtBody* enemyWirtBody = getBody();
    if (enemyWirtBody) {
        sead::Vector3f* shieldPosition = enemyWirtBody->getShieldPosition(mArgs[1]);
        mTargetPosition.x = shieldPosition->x;
        mTargetPosition.y = shieldPosition->y;
        mTargetPosition.z = shieldPosition->z;
    }
    mPosition = mTargetPosition;
    if (isAnimFrame(100.0f)) mEnemyFlags |= 2;
    if (isAnimEnd()) {
        playAnim(3, 8, 0);
        sead::Random* random = getRandom();
        f32 frameMax = getAnimFrameMax();
        setAnimFrame(random->getF32() * frameMax);
        mStateMachine.change(cState_Wait);
    }
}

// Looks straight ahead while the body doesn't look at the player.
void EnemyWirtShield::turnToPlayer()
{
    s32 b30;
    sead::Vector3f vector;
    sead::Vector3f toPlayer;
    s32 targetAngle;
    if (sPlayerMgr) {
        EnemyWirtBody* body = getBody();
        if (!body || !body->mLooksAtPlayer) {
            targetAngle = 0;
        } else {
            toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
            vector = toPlayer;
            targetAngle = angleOf(vector);
        }
        b30 = targetAngle - mAngle;
        s32 angleDistance = absAngle(&b30);
        s32 angle = mAngle;
        f32 rate = (f32)(u32)angleDistance / (f32)sWirtShieldFullTurnAngle;
        if (rate > 1.0f) rate = 1.0f;
        s32 step = toInt((f32)sWirtShieldTurnSpeed * rate);
        mAngle = targetAngle - angle >= 0 ? step + angle : angle - step;
    }
}

void EnemyWirtShield::enterDie()
{
    die(-1);
}

void EnemyWirtShield::exitHide(s32 next)
{
    EnemyWirtBody* body = getBody();
    if (body) {
        sead::Vector3f* shieldPosition = body->getShieldPosition(mArgs[1]);
        mTargetPosition.x = shieldPosition->x;
        mTargetPosition.y = shieldPosition->y;
        mTargetPosition.z = shieldPosition->z;
    }
    mPosition = mTargetPosition;
}

void EnemyWirtShield::executeHookshot()
{
    sead::Vector3f tipPosition;
    f32 x;
    Actor* actor = sActorMgr->mTable.findById(mPullingHookShotId);
    if (actor) {
        Actor* actor2 = (Actor*)actor->checkDerivedRuntimeTypeInfo(ObjHookShot::getRuntimeTypeInfoStatic());
        if (actor2) actor2 = actor;
        if (actor2 && ((ObjHookShot*)actor2)->getTipPosition(&tipPosition, 1.5f)) {
            chaseRate(&mPosition, tipPosition, 0.7f, 0.01f, 3.40282347e38f);
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (sPlayerMgr2) {
                sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
                f32 distanceX = playerPosition->x - tipPosition.x;
                f32 distanceZ = playerPosition->z - tipPosition.z;
                if (__builtin_sqrtf(distanceX * distanceX + distanceZ * distanceZ) >= 1.5f) return;
            }
        }
    }
    mStateMachine.change(cState_PullWait);
}

void EnemyWirtShield::enterHide()
{
    f32 x;
    changeHitAttr(mDefaultHitAttr);
    mIsVulnerable = false;
    mEnemyFlags &= ~0x38F;
    playAnim(0, 0, 0);
    setAnimSpeed(0.0f);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTimer.mDuration = 0x78;
    mTimer.mRate = 0.008333334f;
    mTimer.mTime = 0;
}

void EnemyWirtShield::enterWait()
{
    changeHitAttr(mDefaultHitAttr);
    mIsVulnerable = false;
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x100000;
}

void EnemyWirtShield::executePullBack()
{
    sead::Vector3f vector2;
    sead::Vector3f toTarget2;
    sead::Vector3f vector;
    sead::Vector3f toTarget;
    f32 x;
    EnemyWirtBody* body = getBody();
    if (body) {
        sead::Vector3f* shieldPosition = body->getShieldPosition(mArgs[1]);
        mTargetPosition.x = shieldPosition->x;
        mTargetPosition.y = shieldPosition->y;
        mTargetPosition.z = shieldPosition->z;
    }
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        if (getBody()) {
            toTarget.setSub(mTargetPosition, mPosition);
            vector = toTarget;
            s32 targetAngle = angleOf(vector);
            approachIn(&mAngle, targetAngle, mTimer.mDuration - mTimer.mTime);
        }
    }
    if (isAnimEnd()) {
        if (getAnim() == 5) {
            playAnim(6, 0, 0);
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.04f;
            toTarget2.setSub(mTargetPosition, mPosition);
            vector2 = toTarget2;
            rotateY(&mVelocity, angleOf(vector2));
        } else if (getAnim() == 6) {
            playAnim(7, 0, 0);
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
        } else {
            playAnim(5, 0, 0);
            s32 frameMax = toInt(getAnimFrameMax());
            mTimer.mDuration = frameMax;
            if (frameMax == 0) {
                mTimer.mRate = 0.0f;
            } else {
                mTimer.mRate = 1.0f / (f32)(u32)frameMax;
            }
            mTimer.mTime = 0;
        }
    }
    if (getBody()) {
        EnemyWirtBody* body17 = getBody();
        f32 distanceX = mPosition.x - body17->mPosition.x;
        f32 distanceZ = mPosition.z - body17->mPosition.z;
        if (__builtin_sqrtf(distanceX * distanceX + distanceZ * distanceZ) < 1.7f) mStateMachine.change(cState_ReturnTarget);
    }
}

void EnemyWirtShield::executePullWait()
{
    if (isAnimEnd()) changeAnim(4, -1, 0);
    u32 duration = mTimer.mDuration;
    u32 time = mTimer.mTime;
    if (time < duration) {
        time = (s32)time + 1;
        mTimer.mTime = time;
    }
    if (time >= duration) mStateMachine.change(cState_PullBack);
}

void EnemyWirtShield::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Hide) return;
    mStateMachine.change(mLife <= 0 ? 0xB : 8);
}

void EnemyWirtShield::executeShooting()
{
    sead::Vector3f toTarget;
    f32 x;
    turnToPlayer();
    toTarget.setSub(mTargetPosition, mPosition);
    f32 z = toTarget.z;
    mVelocity.x = toTarget.x;
    mVelocity.z = z;
    mVelocity.y = 0.0f;
    f32 x9 = mVelocity.x;
    f32 distance = __builtin_sqrtf(x9 * x9 + z * z);
    if (mVelocity.normalize() < 0.001f) {
        mStateMachine.change(cState_ShotBack);
        return;
    }
    if (distance >= 0.1f) {
        mVelocity.setMul(mVelocity, 0.1f);
        return;
    }
    mVelocity.setMul(mVelocity, distance);
}

void EnemyWirtShield::executeShotBack()
{
    sead::Vector3f toTarget2;
    sead::Vector3f vector;
    sead::Vector3f toTarget;
    s32 b10;
    f32 x;
    EnemyWirtBody* enemyWirtBody = getBody();
    if (enemyWirtBody) {
        sead::Vector3f* shieldPosition = enemyWirtBody->getShieldPosition(mArgs[1]);
        mTargetPosition.x = shieldPosition->x;
        mTargetPosition.y = shieldPosition->y;
        mTargetPosition.z = shieldPosition->z;
    }
    EnemyWirtBody* body6 = getBody();
    if (body6) {
        toTarget.setSub(mTargetPosition, mPosition);
        vector = toTarget;
        s32 targetAngle = angleOf(vector);
        b10 = targetAngle - mAngle;
        s32 angleDistance = absAngle(&b10);
        s32 angle = mAngle;
        f32 rate = (f32)(u32)angleDistance / (f32)sWirtShieldFullTurnAngle;
        if (rate > 1.0f) rate = 1.0f;
        s32 step = toInt((f32)sWirtShieldTurnSpeed * rate);
        mAngle = targetAngle - angle >= 0 ? angle + step : angle - step;
    }
    toTarget2.setSub(mTargetPosition, mPosition);
    mVelocity = toTarget2;
    mVelocity.normalize();
    mVelocity.setMul(mVelocity, 0.1f);
    f32 distanceX = mPosition.x - mTargetPosition.x;
    f32 distanceY = mPosition.y - mTargetPosition.y;
    f32 distanceZ = mPosition.z - mTargetPosition.z;
    if (__builtin_sqrtf(distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ) < 0.1f) mStateMachine.change(cState_Wait);
}

void EnemyWirtShield::executeShotReady()
{
    sead::Vector3f toTarget;
    f32 x;
    EnemyWirtBody* enemyWirtBody = getBody();
    if (enemyWirtBody) {
        sead::Vector3f* shieldPosition = enemyWirtBody->getShieldPosition(mArgs[1]);
        mTargetPosition.x = shieldPosition->x;
        mTargetPosition.y = shieldPosition->y;
        mTargetPosition.z = shieldPosition->z;
    }
    turnToPlayer();
    f32 x5 = mTargetPosition.x;
    f32 distanceX = mPosition.x - x5;
    f32 distanceY = mPosition.y - mTargetPosition.y;
    f32 distanceZ = mPosition.z - mTargetPosition.z;
    if (__builtin_sqrtf(distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ) >= 0.2f) {
        toTarget.setSub(mTargetPosition, mPosition);
        mVelocity = toTarget;
        mVelocity.normalize();
        mVelocity.setMul(mVelocity, 0.1f);
        EnemyWirtBody* body6 = getBody();
        if (body6) mVelocity.setAdd(mVelocity, body6->mVelocity);
    } else {
        mPosition.x = x5;
        mPosition.y = mTargetPosition.y;
        mPosition.z = mTargetPosition.z;
    }
    if (isAnimEnd()) mStateMachine.change(cState_Shooting);
}

void EnemyWirtShield::exitAppear(s32 next)
{
    mEnemyFlags |= 0x8C;
}

void EnemyWirtShield::enterAppear()
{
    f32 x;
    mEnemyFlags |= 0x301;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    switch (mArgs[1]) {
    case 0: case 1: case 8:
        playAnim(1, 0, 0);
        break;
    case 4: case 5: case 6:
        playAnim(2, 0, 0);
        break;
    case 2: case 3: case 7: default:
        playAnim(0, 0, 0);
        break;
    }
    setAnimFrame((f32)(mArgs[1] << 1));
    setAnimSpeed(1.0f);
}

void EnemyWirtShield::enterHookshot()
{
    changeHitAttr(mPulledHitAttr);
    mIsVulnerable = true;
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x100000;
}

void EnemyWirtShield::enterPullBack()
{
    f32 x;
    changeHitAttr(mPulledHitAttr);
    mIsVulnerable = true;
    playAnim(5, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 frameMax = toInt(getAnimFrameMax());
    mTimer.mDuration = frameMax;
    if (frameMax == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frameMax;
    }
    mTimer.mTime = 0;
}

void EnemyWirtShield::enterPullWait()
{
    f32 x;
    changeHitAttr(mPulledHitAttr);
    mIsVulnerable = true;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(4, -1, 0);
    mTimer.mDuration = 0x1E;
    mTimer.mRate = 0.033333335f;
    mTimer.mTime = 0;
}

void EnemyWirtShield::enterReaction()
{

}

void EnemyWirtShield::enterShooting()
{
    f32 x;
    changeHitAttr(mDefaultHitAttr);
    mIsVulnerable = false;
    playAnim(9, -1, 0);
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    mTargetPosition.x = playerPosition->x;
    mTargetPosition.y = playerPosition->y;
    mTargetPosition.z = playerPosition->z;
}

void EnemyWirtShield::enterShotBack()
{
    changeHitAttr(mDefaultHitAttr);
    mIsVulnerable = false;
    playAnim(0xA, 2, 0);
}

void EnemyWirtShield::executeReturnTarget()
{
    sead::Vector3f toTarget;
    f32 x;
    EnemyWirtBody* enemyWirtBody = getBody();
    if (enemyWirtBody) {
        sead::Vector3f* shieldPosition = enemyWirtBody->getShieldPosition(mArgs[1]);
        mTargetPosition.x = shieldPosition->x;
        mTargetPosition.y = shieldPosition->y;
        mTargetPosition.z = shieldPosition->z;
    }
    turnToPlayer();
    f32 x5 = mTargetPosition.x;
    f32 distanceX = mPosition.x - x5;
    f32 distanceY = mPosition.y - mTargetPosition.y;
    f32 distanceZ = mPosition.z - mTargetPosition.z;
    if (__builtin_sqrtf(distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ) >= 0.2f) {
        toTarget.setSub(mTargetPosition, mPosition);
        mVelocity = toTarget;
        mVelocity.normalize();
        mVelocity.setMul(mVelocity, 0.1f);
        EnemyWirtBody* body6 = getBody();
        if (body6) mVelocity.setAdd(mVelocity, body6->mVelocity);
    } else {
        mPosition.x = x5;
        mPosition.y = mTargetPosition.y;
        mPosition.z = mTargetPosition.z;
        mStateMachine.change(cState_Wait);
    }
}

void EnemyWirtShield::enterShotReady()
{
    changeHitAttr(mDefaultHitAttr);
    mIsVulnerable = false;
    playAnim(8, -1, 0);
}

void EnemyWirtShield::enterReturnTarget()
{
    changeHitAttr(getHitAttr(2));
    mIsVulnerable = true;
    changeAnim(0xB, -1, 0);
}
