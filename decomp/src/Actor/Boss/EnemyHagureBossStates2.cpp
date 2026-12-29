#include "Actor/Boss/EnemyHagureBossStates2.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Actor/Boss/EnemyHagureBossMove.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Object/ObjLynelFire.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

void EnemyHagureBoss::executeAttack2()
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
    if (getAnimFrame() <= 136.0f) {
        updateAlpha(false);
    } else {
        updateAlpha(true);
    }
    if ((getAnimFrame() < 50.0f || getAnimFrame() > 80.0f) && (getAnimFrame() < 120.0f || getAnimFrame() > 150.0f)) {
        newFlags = mEnemyFlags & ~8;
    } else {
        newFlags = mEnemyFlags | 8;
    }
    mEnemyFlags = newFlags;
}

void EnemyHagureBoss::executeAttack3()
{
    f32 x;
    updateAlpha(true);
    if (getAnimFrame() >= 60.0f && getAnimFrame() <= 75.0f) {
        enableAttack();
        mEnemyFlags |= 8;
    } else {
        disableAttack();
        endAttack();
    }
    if (isAnimFrame(62.0f)) mEvent.shakeCamera(2);
    if (isAnimFrame(53.0f)) mSpeed = 0.7f;
    f32 speed = mSpeed;
    mSpeed = speed + -speed * 0.2f;
    moveForward(mAngle);
    if (isAnimEnd()) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 toPlayerX = playerPosition->x - mPosition.x;
        f32 toPlayerZ = playerPosition->z - mPosition.z;
        if (toPlayerX * toPlayerX + toPlayerZ * toPlayerZ < 25.0f) {
            if (mAttack3Count > 1) {
                mSpinsNext = true;
                mStateMachine.change(cState_Attack4);
                return;
            }
            if (isFacingPlayer(sEnemyHagureBossAttack3Margin, false)) {
                mStateMachine.change(cState_Attack3);
                return;
            }
        }
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        f32 endToPlayerX = playerPosition2->x - mPosition.x;
        f32 endToPlayerZ = playerPosition2->z - mPosition.z;
        if (endToPlayerX * endToPlayerX + endToPlayerZ * endToPlayerZ <= 64.0f) {
            mStateMachine.change(cState_Move);
            return;
        }
        mStateMachine.change(cState_WarpS);
    }
}

void EnemyHagureBoss::executeAttack4()
{
    s32 b1048;
    sead::Vector3f toPlayer2;
    s32 b48[1];
    sead::Vector3f toPlayer;
    f32 x;
    u32 time;
    f32 speed2;
    s32 absSpin;
    s32 sEnemyHagureBossSpinSpeed2;
    s32 v9;
    f32 speed;
    GuardContact* swordContact;
    updateAlpha(true);
    u8 step = mStep;
    if (step == 0) {
        if (!isAnimEnd()) return;
        mStep++;
        mEnemyFlags |= 8;
        if (mAlpha < 1.0f) {
            CollisionShape* bodyShape = mBodyShape;
            field<u16>(b48, 0x0) = 0x247;
            bodyShape->mAttribute = 0x247;
        }
        mSwordCollider->mAttr.mDamageKind = 2;
        enableAttack();
        playAnim(8, 0, 0);
    } else if (step != 1) {
        if (step == 2) goto L7F;
        if (step != 3) return;
        goto L9F;
    }
    toPlayer = *&sead::Vector3f::zero;
    toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
    v9 = angleOf(toPlayer2);
    mSpinAngle -= sEnemyHagureBossSpinSpeed;
    chaseRate(&mAngle, mMoveAngle, sEnemyHagureBossSpinTurnMinStep, sEnemyHagureBossSpinTurnMaxStep, 0.1f);
    chaseRate(&mMoveAngle, v9, sEnemyHagureBossSpinTurnMinStep, sEnemyHagureBossSpinTurnMaxStep, 0.1f);
    moveForward(mAngle);
    speed = mSpeed;
    mSpeed = speed + (0.07f - speed) * 0.2f;
    swordContact = mSwordContact;
    if (swordContact && swordContact->mActorId != 0 && sPlayerMgr->isBlinking()) mStateFlag = true;
    time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
        if (!mStateFlag) return;
    }
    mStep++;
    disableAttack();
    endAttack();
L7F:;
    speed2 = mSpeed;
    mSpeed = speed2 + (0.0f - speed2) * 0.033333335f;
    moveForward(mAngle);
    b1048 = mSpinAngle;
    absSpin = absAngle(&b1048);
    sEnemyHagureBossSpinSpeed2 = sEnemyHagureBossSpinSpeed;
    if ((u32)absSpin > (u32)sEnemyHagureBossSpinSpeed2) {
        mSpinAngle -= sEnemyHagureBossSpinSpeed2;
        return;
    }
    playAnim(9, 0, 0);
    mSpinAngle = 0;
    mStep++;
L9F:;
    f32 speed3 = mSpeed;
    mSpeed = speed3 + (0.0f - speed3) * 0.033333335f;
    moveForward(mAngle);
    if (isAnimEnd()) {
        mSpeed = 0.0f;
        mVelocity.x = 0.0f;
        mVelocity.z = 0.0f;
        if (isFacingPlayer(0, false)) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 toPlayerX = playerPosition->x - mPosition.x;
            f32 toPlayerZ = playerPosition->z - mPosition.z;
            if (toPlayerX * toPlayerX + toPlayerZ * toPlayerZ < 25.0f) {
                mStateMachine.change(cState_Attack3);
                return;
            }
        }
        mStep = 0;
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        f32 endToPlayerX = playerPosition2->x - mPosition.x;
        f32 endToPlayerZ = playerPosition2->z - mPosition.z;
        if (endToPlayerX * endToPlayerX + endToPlayerZ * endToPlayerZ <= 64.0f) {
            mStateMachine.change(cState_Move);
            return;
        }
        mStateMachine.change(cState_WarpS);
    }
}

void EnemyHagureBoss::executeAttack5()
{
    sead::Vector3f offset4;
    sead::Vector3f offset3;
    sead::Vector3f offset2;
    sead::Vector3f offset;
    f32 x;
    f32 y;
    offset = *&sead::Vector3f::zero;
    offset2.x = 0.0f;
    offset2.y = 0.0f;
    offset2.z = 4.0f;
    rotateY(&offset2, mAngle);
    updateAlpha(true);
    mFrontPosition.setAdd(offset2, mPosition);
    chaseRate(&mAngle, mMoveAngle, 0x16C16C1 >> 1, 0x16C16C1, 0.3f);
    f32 speed = mSpeed;
    f32 newSpeed = speed + (0.05f - speed) * 0.5f;
    mSpeed = newSpeed;
    y = mVelocity.y;
    setVelocity(mAngle, newSpeed);
    mVelocity.y = y;
    bool swaysBack = checkChance(0x32);
    s32 turnSpeed = mTurnSpeed;
    s32 sEnemyHagureBossSwayStep2 = sEnemyHagureBossSwayStep;
    mTurnSpeed = !swaysBack ? sEnemyHagureBossSwayStep2 + turnSpeed : turnSpeed - sEnemyHagureBossSwayStep2;
    s32 swayAngle = mTurnSpeed * sEnemyHagureBossSwayRate;
    f32* sinCos = &sSinCosTable[((u32)swayAngle >> 0x18) * 4];
    offset3.x = (*sinCos + sinCos[1] * ((f32)(u32)(swayAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.05f;
    offset3.y = 0.0f;
    offset3.z = 0.0f;
    rotateY(&offset3, mAngle);
    mPosition.setAdd(mPosition, offset3);
    bool isNearEdge = keepInArea();
    if (isNearEdge) {
        offset4.setSub(mStartPosition, mPosition);
        mMoveAngle = angleOf(offset4);
    }
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Attack6);
    }
}

void EnemyHagureBoss::executeAttack6()
{
    sead::Vector3f toPlayer2;
    sead::Vector3f toPlayer;
    s32 newFlags;
    updateAlpha(true);
    if (getAnim() == 0x16) {
        toPlayer = *&sead::Vector3f::zero;
        toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
        s32 playerAngle = angleOf(toPlayer2);
        chaseRate(&mAngle, playerAngle, 0, sEnemyHagureBossAttack6TurnMaxStep, 0.1f);
        if (!isAnimEnd()) return;
        changeAnim(0x17, -1, 0);
        newFlags = mEnemyFlags | 8;
    } else {
        if (getAnim() != 0x17) {
            if (!isAnimEnd()) return;
            mStateMachine.change(cState_Attack5);
            return;
        }
        s32 isSwingOver = isAnimFrame(getAnimFrameMax() - 1.0f);
        if (isSwingOver == 0) return;
        s32 swingsLeft = (u8)(mStep - 1);
        mStep = swingsLeft;
        if (swingsLeft != 0) return;
        changeAnim(0x18, -1, 0);
        newFlags = mEnemyFlags & ~8;
    }
    mEnemyFlags = newFlags;
    return;
}

void EnemyHagureBoss::enterDie()
{
    f32 x;
    mCameraTarget.setAdd(mPosition, sEnemyHagureBossDieCameraOffset);
    mEvent.mCameraMode = cBossCameraMode_Target;
    mEvent.mCameraTarget = &mCameraTarget;
    playAnim(0x1C, 0, 0);
    mAlpha = 1.0f;
    mSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mIsDefeated = true;
    mEvent.startDie();
    mEvent.setActorsActive(cActorId_EnemyHagureHead);
    mEvent.setActorsActive(cActorId_ObjLynelFire);
    setMaterialAnimSpeed(1.0f);
    updateMaterialAnim(0);
    ActorModel* actorModel = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    actorModel->mFlags |= 0x90000;
}

void EnemyHagureBoss::moveForward(s32 angle)
{
    sead::Vector3f front;
    f32 x;
    f32 y = mVelocity.y;
    setVelocity(angle, mSpeed);
    mVelocity.y = y;
    front = *&sead::Vector3f::zero;
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = 4.0f;
    rotateY(&front, angle);
    mFrontPosition.setAdd(front, mPosition);
    keepInArea();
}

void EnemyHagureBoss::executeBackStep()
{
    sead::Vector3f toPlayer2;
    sead::Vector3f toPlayer;
    f32 x;
    if (getAnim() == 0x1E && isAnimEnd()) changeAnim(2, -1, 0);
    f32 y = mVelocity.y;
    setVelocity(mMoveAngle, mSpeed);
    mVelocity.y = y;
    f32 speed = mSpeed;
    mSpeed = speed + -speed * 0.25f;
    mAlpha = 1.0f;
    toPlayer = *&sead::Vector3f::zero;
    toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
    chaseRate(&mAngle, angleOf(toPlayer2), 0xB60B60, 0x71C71C7, 1.0f);
    if (mSpeed <= 0.01f && isOnGround() && !(mVelocity.y > 0.0f)) {
        if (!mHasLostShield) mShieldBody->mIsEnabled = true;
        if (getAnim() != 0x1E) {
            mSpeed = 0.0f;
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
            enableContacts();
            endAttack();
            if (mHasBlocked) mGuardFrames = 0x3C;
            mStateMachine.change(cState_Move);
        }
    }
}

void EnemyHagureBoss::enterFind()
{
    startState(false);
    mTurnSpeed = sEnemyHagureBossFindTurnSpeed;
    changeAnim(0xD, 0xA, 0);
    updateAlpha(false);
    mShieldBody->mIsEnabled = true;
}

void EnemyHagureBoss::enterMove()
{
    s32 blendFrames;
    s32 anim_;
    startState(true);
    enableContacts();
    endAttack();
    if (getAnim() != 2 && getAnim() != 0x1E) {
        mGuardFrames = 0;
        if (mPhase == 3) {
            blendFrames = 0xC;
            anim_ = 1;
        } else {
            blendFrames = -1;
            anim_ = 0;
        }
        changeAnim(anim_, blendFrames, 0);
        updateAlpha(false);
    }
    if (mPhase == 0) {
        mShieldBody->mIsEnabled = true;
        changeAnim(2, -1, 0);
        mGuardFrames = 0x3C;
    }
    mStateTimer.mTime = 0;
    mHasBlocked = false;
}

void EnemyHagureBoss::enterSeek()
{
    startState(false);
    setAnimSpeed(0.0f);
    mStateTimer.mDuration = 1;
    mStateTimer.mRate = 1.0f;
    mStateTimer.mTime = 0;
    mSeekStep = 0;
}

void EnemyHagureBoss::enterWarp()
{
    sead::Vector3f candidate;
    sead::Vector3f toTarget;
    sead::Vector3f offset;
    f32 x;
    f32 z;
    f32 z2;
    startState(false);
    mStep = 0;
    f32 x2 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mWarpTarget.z = sead::Vector3f::zero.z;
    mWarpTarget.x = x2;
    mWarpTarget.y = y;
    disableContacts();
    endAttack();
    f32 alpha = mAlpha;
    f32 newAlpha = alpha + (mTargetAlpha - alpha) * 0.1f;
    mAlpha = newAlpha;
    f32 targetAlpha = mTargetAlpha;
    if (!(newAlpha > targetAlpha + 0.1f)) mAlpha = targetAlpha;
    mWarpTarget = mStartPosition;
    if (mWarpRail >= 0) {
        sead::Vector3f* vector3f = Actor::getPlayerPosition();
        f32 firstX = vector3f->x - mWarpPoints[0].x;
        f32 firstZ = vector3f->z - mWarpPoints[0].z;
        mWarpTarget = mWarpPoints[0];
        f32 farthest = firstX * firstX + firstZ * firstZ;
        for (s32 i = 1; i < 5; i++) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            sead::Vector3f* vector3f2 = &mWarpPoints[i];
            f32 pointX = playerPosition->x - vector3f2->x;
            f32 pointZ = playerPosition->z - vector3f2->z;
            if (farthest < pointX * pointX + pointZ * pointZ) {
                sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                f32 x10 = vector3f2->x;
                z = vector3f2->z;
                f32 newX = playerPosition2->x - x10;
                f32 y2 = vector3f2->y;
                f32 newZ = playerPosition2->z - z;
                mWarpTarget.x = x10;
                mWarpTarget.y = y2;
                mWarpTarget.z = z;
                farthest = newX * newX + newZ * newZ;
            }
        }
    } else {
        sead::Vector3f* playerPosition3 = Actor::getPlayerPosition();
        f32 fromStartX = playerPosition3->x - mStartPosition.x;
        f32 fromStartZ = playerPosition3->z - mStartPosition.z;
        if (fromStartX * fromStartX + fromStartZ * fromStartZ < 9.0f) {
            u32 quarter = getRandom()->getU32(4);
            offset.x = 0.0f;
            offset.y = 0.0f;
            s32 j = 0;
            offset.z = 4.0f;
            s32 offsetAngle = (s32)(quarter << 0x1E) + 0x20000000 >> 0x1E << 0x1E;
            for (;;) {
                rotateY(&offset, offsetAngle);
                candidate.setAdd(offset, mWarpTarget);
                sead::Vector3f* playerPosition4 = Actor::getPlayerPosition();
                z2 = candidate.z;
                f32 candidateX = playerPosition4->x - candidate.x;
                f32 candidateZ = playerPosition4->z - z2;
                if (candidateX * candidateX + candidateZ * candidateZ > 9.0f) break;
                j++;
                offsetAngle += 0x40000000;
                if (j >= 4) goto L99;
            }
            copy<2>(&mWarpTarget, &candidate);
            mWarpTarget.z = z2;
        }
    }
L99:;
    changeAnim(0x13, -1, 0);
    u8 phase = mPhase;
    if (phase == 4) {
        if (mHasLostHead) goto LAE;
    } else if (phase != 3 || mHasLostShield) {
        goto LAE;
    }
    mTargetAlpha = 0.45f;
LAE:;
    toTarget.setSub(mWarpTarget, mPosition);
    mMoveAngle = angleOf(toTarget);
    mStateTimer.mDuration = 0x32;
    mStateTimer.mRate = 0.02f;
    mStateTimer.mTime = 0;
}

void EnemyHagureBoss::executeReaction()
{
    updateAlpha(true);
    endAttack();
    if ((u8)mReaction->mStateMachine.mState == cState_DosunWait) {
        if (!mHasLostShield) mShieldHitShape->mAttribute = 0xA7;
        s32 phaseForLife = getPhaseForLife();
        if ((u32)phaseForLife <= mPhase) {
            if (mHitCounter.mTime < mHitCounter.mDuration) {
                mStateMachine.change(17);
                return;
            }
            mHasBlocked = false;
            mStep = 0;
            mStateMachine.change(cState_BackStep);
            return;
        }
        mPhase = getPhaseForLife();
        mStateMachine.change(cState_Warp);
        mStateFlag = true;
    }
}
