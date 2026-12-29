#include "Actor/Enemy/EnemyLynelParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyLynel.hpp"
#include "Actor/Enemy/EnemyLynelStates.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShotKind.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjEnemyFireBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/StateMachine.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern f32 data_00697A40;
extern f32 data_00697A44;
extern s32 data_00697A48;
extern s32 data_00697A4C;

// Turns the head to one side, waits, turns it to the other and at last to the front.
void EnemyLynel::lookAround()
{
    s32 v2;
    u32 time;
    u32 time2;
    s32 v3;
    s32 v5;
    s32 sEnemyLynelHeadAngleMax2 = sEnemyLynelHeadAngleMax;
    s32* p = &mJointCallback.mAngle;
    switch (mLookStep) {
    case 0:
        p = (s32*)chaseRate(p, -sEnemyLynelHeadAngleMax2, 0xB60B60, 0x2222222, 0.2f);
        if (!p) return;
        mLookStep = 1;
        v2 = 0;
        mLookTimer.mDuration = 0xF;
        break;
    case 1:
        time = mLookTimer.mTime;
        if (time < mLookTimer.mDuration) goto L27;
        time2 = mStateTimer.mTime;
        if (time2 >= mStateTimer.mDuration) goto L36;
        mStateTimer.mTime = (s32)time2 + 1;
        v3 = 2;
        goto L33;
    case 2:
        p = (s32*)chaseRate(p, sEnemyLynelHeadAngleMax2, 0xB60B60, 0x2222222, 0.2f);
        if (!p) return;
        mLookStep = 3;
        v2 = 0;
        mLookTimer.mDuration = 0xF;
        break;
    case 3:
        time = mLookTimer.mTime;
        if (time < mLookTimer.mDuration) goto L27;
        time2 = mStateTimer.mTime;
        if (time2 >= mStateTimer.mDuration) goto L36;
        mStateTimer.mTime = (s32)time2 + 1;
        v3 = 0;
        goto L33;
    case 4:
        v5 = chaseRate(p, 0, 0xB60B60, 0x2222222, 0.2f);
        if (v5 != 0) {
            v5 = 5;
            mLookStep = v5;
        }
        return;
    default:
        return;
    }
    mLookTimer.mRate = 0.06666667f;
    mLookTimer.mTime = v2;
    return;
L27:;
    p = (s32*)((s32)time + 1);
    mLookTimer.mTime = (s32)p;
    return;
L36:;
    mLookStep = 4;
    return;
L33:;
    mLookStep = v3;
    return;
}

// Near: a blaze. Farther away: a fire ball. Out of sight: back to waiting.
void EnemyLynel::chooseState()
{
    sead::Vector3f toMouth2;
    sead::Vector3f toMouth;
    s32 angleDiff;
    f32 x;
    s32 range = 2;
    if ((u32)(sStageMgr->mLocation.mCourse - 0x18) <= 2 || isSphereInView(sWorldRenderer, &mPosition, 1.0f)) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        x = mPosition.x - playerPosition->x;
        f32 x2 = mPosition.z - playerPosition->z;
        if (x * x + x2 * x2 < 20.25f) {
            range = 0;
        } else {
            f32 x3 = mThrowsFireBalls ? 8.0f : 6.0f;
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 x4 = mPosition.x - playerPosition2->x;
            f32 x5 = mPosition.z - playerPosition2->z;
            if (x4 * x4 + x5 * x5 < x3 * x3) range = 1;
        }
    }
    bool isBlocked = isWayBlocked(Actor::getPlayerPosition());
    if (!isBlocked) {
        if (range == 2) {
            bool isSeen = findPlayer();
            if (!isSeen) goto L68;
        } else if ((u8)mStateMachine.mState != cState_Search) {
            toMouth = *&sead::Vector3f::zero;
            toMouth2.setSub(mMouthPosition, mPosition);
            s32 angle = getAngle(toMouth2.x, toMouth2.z);
            angleDiff = mAngle - angle;
            s32 absDiff = absAngle(&angleDiff);
            if ((u32)absDiff > (u32)sEnemyLynelMouthAngleMax) {
                mStateMachine.change(cState_Search);
                return;
            }
        }
        if (!mThrowsFireBalls || range == 0) {
            mStateMachine.change(cState_Blaze);
            return;
        }
        if (range == 1) {
            mStateMachine.change(cState_Fire);
            return;
        }
    }
L68:;
    mStateMachine.change(cState_Wait);
}

void EnemyLynel::enterBlaze()
{
    mStateTimer.mDuration = 0x12C;
    mStateTimer.mRate = 0.0033333334f;
    mStateTimer.mTime = 0;
    mBlazeStep = 0;
    changeAnim(5, -1, 0);
}

void EnemyLynel::enterSearch()
{
    changeAnim(2, -1, 0);
}

bool EnemyLynel::findPlayer()
{
    sead::Vector3f toPlayer;
    s32 angleDiff[2];
    f32 x;
    s32 isSeen;
    s32 v = 0;
    if ((u32)(sStageMgr->mLocation.mCourse - 0x18) <= 2 || isSphereInView(sWorldRenderer, &mPosition, 1.0f)) {
        f32 range = 6.0f;
        bool seesPlayer = mSeesPlayer;
        if (mThrowsFireBalls) range = 8.0f;
        if (seesPlayer && (u32)(sStageMgr->mLocation.mCourse - 0x18) > 2) {
            sead::Vector3f* playerPosition4 = Actor::getPlayerPosition();
            f32 x18 = mPosition.x - playerPosition4->x;
            f32 x19 = mPosition.z - playerPosition4->z;
            if (x18 * x18 + x19 * x19 > range * range) mSeesPlayer = v;
            return mSeesPlayer;
        }
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 heightDiff = playerPosition->y - mPosition.y;
        if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
        if (heightDiff <= 1.0f) {
            s32 v3 = v;
            s32 frame = sSceneMgr->mFrame;
            s32 v4 = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)frame * (u32)0x49249249)) >> 32) >> 1;
            if (frame + (v4 - (v4 << 3)) == 0 && !isWayBlocked(Actor::getPlayerPosition())) {
                sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                f32 x10 = mPosition.x - playerPosition2->x;
                f32 x11 = mPosition.z - playerPosition2->z;
                v = 1;
                if (x10 * x10 + x11 * x11 < 9.0f) goto L5F;
                toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
                s32 v6 = mAngle + mJointCallback.mAngle;
                field<s32>(angleDiff, 0x0) = v6 - getAngle(toPlayer.x, toPlayer.z);
                s32 absDiff = absAngle((s32*)angleDiff);
                if ((u32)absDiff <= (u32)sEnemyLynelSightAngle) {
                    sead::Vector3f* playerPosition3 = Actor::getPlayerPosition();
                    f32 x16 = mPosition.x - playerPosition3->x;
                    f32 x17 = mPosition.z - playerPosition3->z;
                    if (range * range > x16 * x16 + x17 * x17) {
                        isSeen = v;
                        goto L8A;
                    }
                }
            }
            isSeen = v3;
        L8A:;
            mSeesPlayer = isSeen;
            return isSeen;
        }
    }
L5F:;
    mSeesPlayer = v;
    return v;
}

void EnemyLynel::enterReaction()
{
    f32 x;
    mIsReacting = true;
    mSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    disableAttack();
}

void EnemyLynel::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u32)((u8)reaction - 0x15) > 7) return;
    changeAnim(9, -1, 0);
}

EnemyReactionKind EnemyLynel::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    setKnockBackAnim(0xB, -1, 0x7FFF);
    s8 kind = damage->mKind;
    if (kind == 2 || reaction == cRT_HammerFlatDie || mLife <= 0) {
        mStatus |= 128;
        return reaction;
    }
    if (kind == 9 || kind == 0xA) {
        startInvalidEffect(mHit);
        setKnockBackAnim(0xC, -1, 0x7FFF);
    }
    if ((u8)damage->mKind == 3) {
        if (damage->mElement != 2) return cRT_SmallKnockBack;
        setKnockBackAnim(0xC, -1, 0x7FFF);
    }
    s8 kind2 = damage->mKind;
    if (kind2 == 0xB || kind2 == 0xC || kind2 == 0x12) setKnockBackAnim(0xC, -1, 0x7FFF);
    return cRT_SmallKnockBack;
}

bool EnemyLynel::turnToTarget(bool isFast)
{
    s32 angleDiff[2];
    f32 rate = 0.2f;
    s32 min = sEnemyLynelTurnMin;
    s32 max = sEnemyLynelTurnMax;
    if (isFast) {
        min = sEnemyLynelFastTurnMin;
        max = sEnemyLynelFastTurnMax;
        rate = 1.0f;
    }
    s32 v = max;
    s32 isDone = chaseRate(&mAngle, mTargetAngle, min, max, rate);
    s32 headAngle = mJointCallback.mAngle;
    if (headAngle != 0) {
        field<s32>(angleDiff, 0x0) = mAngle - mTargetAngle;
        absAngle((s32*)angleDiff);
        headAngle = chaseRate(&mJointCallback.mAngle, 0, 0xB60B60, v, 1.0f);
    }
    s32 v6 = isDone;
    s32 v7 = 0;
    if (v6 != v7) headAngle = mJointCallback.mAngle;
    if (v6 != v7) {
        v6 = headAngle;
        v7 = 0xB60B60;
    }
    return v6 <= v7 ? isDone : 0;
}

void EnemyLynel::calc()
{
    s32 buffer[22];
    f32 x;
    s32 y;
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 6 && state != 7 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        applyGravity(&mVelocity.y, true, getGravity());
        stopFall(&mVelocity.y);
        move();
        updateCollision();
        updateModel(NULL, 0);
        s32 mouthJoint = mMouthJoint;
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)buffer + 0x18), &mModel->mSkeletonState->mMatrices[mouthJoint]);
        copy<3>(buffer, (void*)&sead::Vector3f::zero);
        s32 x38 = bits(sead::Vector3f::zero.x);
        y = bits(sead::Vector3f::zero.y);
        field<s32>(buffer, 0x14) = bits(sead::Vector3f::zero.z);
        field<s32>(buffer, 0xC) = x38;
        field<s32>(buffer, 0x10) = y;
        field<s32>(buffer, 0x0) = field<s32>(buffer, 0x24);
        field<s32>(buffer, 0x4) = field<s32>(buffer, 0x34);
        field<s32>(buffer, 0x8) = field<s32>(buffer, 0x44);
        s32 noseJoint = mNoseJoint;
        copyMatrix((sead::Matrix34f*)((s32)buffer + 0x18), &mModel->mSkeletonState->mMatrices[noseJoint]);
        field<s32>(buffer, 0xC) = field<s32>(buffer, 0x24);
        field<s32>(buffer, 0x10) = field<s32>(buffer, 0x34);
        field<s32>(buffer, 0x14) = field<s32>(buffer, 0x44);
        ((sead::Vector3f*)((s32)buffer + 0xC))->setSub(*(sead::Vector3f*)((s32)buffer + 0xC), *(sead::Vector3f*)buffer);
        mFireAngle = getAngle(field<f32>(buffer, 0xC), field<f32>(buffer, 0x14));
        copy<3>((void*)((s32)buffer + 0xC), (void*)&sEnemyLynelFireOffset);
        rotateY((sead::Vector3f*)((s32)buffer + 0xC), mFireAngle);
        mFirePitch = 0;
        if ((u32)(sStageMgr->mLocation.mCourse - 0x18) > 2) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 heightDiff = playerPosition->y - mPosition.y;
            if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
            if (heightDiff > 0.1f) {
                ((sead::Vector3f*)buffer)->setAdd(*(sead::Vector3f*)buffer, *(sead::Vector3f*)((s32)buffer + 0xC));
                sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                s32 x56 = bits(playerPosition2->x);
                s32 y2 = bits(playerPosition2->y);
                field<s32>(buffer, 0x14) = bits(playerPosition2->z);
                field<s32>(buffer, 0xC) = x56;
                field<s32>(buffer, 0x10) = y2;
                field<f32>(buffer, 0x10) = flt(y2) + 0.75f;
                ((sead::Vector3f*)((s32)buffer + 0x48))->setSub(*(sead::Vector3f*)buffer, *(sead::Vector3f*)((s32)buffer + 0xC));
                f32 x61 = field<f32>(buffer, 0x48);
                f32 x62 = field<f32>(buffer, 0x50);
                mFirePitch = getAngle(field<f32>(buffer, 0x4C), __builtin_sqrtf(x61 * x61 + x62 * x62));
            }
        }
        copy<3>(&mMouthPosition, buffer);
        mHasTurnedAtWall = false;
    }
}

void EnemyLynel::executeDie()
{
    mEnemyFlags |= 0x1000;
}

// Turns around at a wall.
bool EnemyLynel::onCollide(ContactInfo* contact)
{
    s32 normalDiff;
    s32 turnDiff;
    f32 y = contact->mNormal.y;
    bool hasTurnedAtWall = mHasTurnedAtWall;
    if (!(y > 0.0f)) y = -y;
    f32 x = y;
    if (!hasTurnedAtWall && x < 0.6f) {
        s32 angle = getAngle(contact->mNormal.x, contact->mNormal.z);
        s32 opposite = mAngle + (s32)(s32)0x80000000;
        normalDiff = opposite - angle;
        if (absAngle(&normalDiff) < 0x60000000) {
            turnDiff = mAngle - mTargetAngle;
            if ((u32)absAngle(&turnDiff) < 0xB60B60) {
                mTargetAngle = opposite;
                mHasTurnedAtWall = true;
            }
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyLynel::executeFind()
{
    s32 isDone = chaseRate(&mJointCallback.mAngle, mTargetAngle, 0xB60B60, 0x38E38E3, 0.4f);
    if ((isAnimEnd() & isDone) == 0) return;
    chooseState();
}

void EnemyLynel::executeFire()
{
    s32 param;
    if (!mHasFired) {
        if (isAnimFrame(30.0f)) {
            param = mId;
            createEnemyShot(&mMouthPosition, mFireAngle, &param, cEnemyShotKind_FireBall, 0);
            mHasFired = true;
        }
    } else if (isAnimEnd()) {
        chooseState();
    }
}

void EnemyLynel::executeMove()
{
    sead::Vector3f toHome;
    f32 x;
    if (findPlayer()) {
        mStateMachine.change(cState_Find);
        return;
    }
    f32 x5 = mHomePosition.x - mPosition.x;
    f32 x6 = mHomePosition.z - mPosition.z;
    if (x5 * x5 + x6 * x6 <= 30.25f) {
        u32 time = mStateTimer.mTime;
        if (mStateTimer.mDuration > time) {
            mStateTimer.mTime = (s32)time + 1;
        } else if (!mHasTurnedAtWall) {
            mStateMachine.change(cState_Wait);
            return;
        }
    } else {
        toHome.setSub(mHomePosition, mPosition);
        mTargetAngle = getAngle(toHome.x, toHome.z);
    }
    turnToTarget(false);
    s32 angle_ = mAngle;
    f32 gravity = getGravity();
    f32 speedY = mVelocity.y - gravity;
    f32 minSpeedY = -getMaxFallSpeed();
    if (speedY < minSpeedY) speedY = minSpeedY;
    mVelocity.y = speedY;
    f32 speed = mSpeed;
    f32 newSpeed = speed + (0.03f - speed) * 0.25f;
    mSpeed = newSpeed;
    setVelocity(angle_, newSpeed);
    mVelocity.y = speedY;
}

void EnemyLynel::executeWait()
{
    lookAround();
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Move);
    }
    if (findPlayer()) mStateMachine.change(cState_Find);
}

EnemyLynel::EnemyLynel(ActorParam* param)
    : EnemyBase(param, &sEnemyLynelParam)
{
    mStateMachine.mOwner = NULL;
    f32 x = data_00697A40;
    f32 x2 = data_00697A44;
    mOwnCollisionDelegate.mOwner = this;
    (f32&)mOwnCollisionDelegate.mFunction[0] = x;
    (f32&)mOwnCollisionDelegate.mFunction[1] = x2;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mChestJoint = -1;
    field<s32>(this, 0x900) = -1;
    mJointCallback.mOwner = this;
    mJointCallback.mAngle = 0;
    mJointCallback.unk18 = 0;
    mMouthPosition = mPosition;
    f32 x3 = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    mNoseJoint = 0;
    mMouthJoint = 0;
    mHomePosition.x = x3;
    mHomePosition.y = y;
    mHomePosition.z = z;
    mSpeed = 0.0f;
    mTargetAngle = 0;
    mFirePitch = 0;
    mTargetHeadAngle = 0;
    mFireAngle = 0;
    unk940 = 0;
    unk944.mTime = 0;
    unk944.mDuration = 0;
    unk944.mRate = 1.0f;
    mBlazeTimer.mTime = 0;
    mBlazeTimer.mDuration = 0;
    mBlazeTimer.mRate = 1.0f;
    mLookTimer.mTime = 0;
    mLookTimer.mDuration = 0;
    mLookTimer.mRate = 1.0f;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mLookStep = 5;
    mBlazeStep = 3;
    unk976 = -1;
    mSeesPlayer = false;
    unk978 = 0;
    mHasFired = false;
    mHasTurnedAtWall = false;
    mIsReacting = false;
    s32 args = (u16)param->mArgs[1];
    if (args != 0) args = 1;
    mThrowsFireBalls = args;
    createAnim(0xE);
    for (s32 i = 0; i < 0xE; i++) {
        addAnim(i, sEnemyLynelAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    s32 v9 = data_00697A48;
    s32 v10 = data_00697A4C;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v9;
    mOwnCollisionDelegate.mFunction[1] = v10;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    s32 v11 = mModel->findJoint("head");
    if (v11 != 0xFFFF) {
        mJointCallback.mHeadJoint = v11;
        H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[v11];
        h3dBoneTransform->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    s32 v13 = mModel->findJoint("chest");
    if (v13 != 0xFFFF) {
        mJointCallback.mChestJoint = v13;
        H3dBoneTransform* h3dBoneTransform2 = &mModel->mSkeletonState->mTransforms[v13];
        h3dBoneTransform2->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    createMaterialAnim(1);
    addMaterialAnim(0, "Lynel");
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    if (mThrowsFireBalls) setMaterialAnimFrame(1.0f);
    updateMaterialAnim(1);
    mAngle = toInt((sGlobalRandom->getF32() * 360.0f + -180.0f) * 11930464.0f);
    mBlazeTimer.mDuration = 5;
    mBlazeTimer.mRate = 0.2f;
    mBlazeTimer.mTime = 0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.initialize(this, 8);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyLynel::enterWait, &EnemyLynel::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyLynel::enterMove, &EnemyLynel::executeMove, NULL);
    mStateMachine.registerState(cState_Find, "cState_Find", &EnemyLynel::enterFind, &EnemyLynel::executeFind, NULL);
    mStateMachine.registerState(cState_Search, "cState_Search", &EnemyLynel::enterSearch, &EnemyLynel::executeSearch, NULL);
    mStateMachine.registerState(cState_Fire, "cState_Fire", &EnemyLynel::enterFire, &EnemyLynel::executeFire, NULL);
    mStateMachine.registerState(cState_Blaze, "cState_Blaze", &EnemyLynel::enterBlaze, &EnemyLynel::executeBlaze, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyLynel::enterReaction, &EnemyLynel::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyLynel::enterDie, &EnemyLynel::executeDie, NULL);
    mStunAnim = 0xA;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setKnockBackAnim(0xB, -1, 0x7FFF);
    setDieKnockBack(0xD, -1, -1, 0.4f, 0.0f, 16, false, 0x7FFF);
    mEnemyFlags |= 0x8000;
    setLaunchAnim(9, -1);
    setFallAnim(9);
    mStateMachine.change(cState_Wait);
    mNoseJoint = mModel->findJoint("nose");
    mMouthJoint = mModel->findJoint("mouth");
    mHomePosition = mStartPosition;
}

EnemyLynel::~EnemyLynel()
{

}
