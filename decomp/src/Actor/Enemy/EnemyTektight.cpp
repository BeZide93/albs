#include "Actor/Enemy/EnemyTektight.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/TektightTarget.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

extern u8 data_0069AB6C[];

void EnemyTektight::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) updateMaterialAnim(1);
    }
}

void EnemyTektight::enterDie()
{
    die(-1);
}

void EnemyTektight::enterJump()
{
    f32 x;
    f32 toHomeX;
    f32 toHomeZ;
    f32 y = mVelocity.y;
    mJumpStep = 0;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    if (y > 0.0f) mVelocity.y = 0.0f;
    findFirePillar();
    TektightTarget target = mTarget;
    if (target != cTektightTarget_Player) {
        if (target == cTektightTarget_Home) {
            if (!isPlayerInRange(8.0f, 0.0f)) goto L3F;
        } else if (target == cTektightTarget_Wander) {
            if (!isPlayerInRange(8.0f, 0.0f)) goto L3F;
        } else {
            if (target != cTektightTarget_FirePillar || mFirePillar) goto L3F;
            if (!isPlayerInRange(8.0f, 0.0f)) goto L3E;
        }
        mTarget = cTektightTarget_Player;
        goto L3F;
    }
    toHomeX = mStartPosition.x - mPosition.x;
    toHomeZ = mStartPosition.z - mPosition.z;
    if (toHomeX * toHomeX + toHomeZ * toHomeZ <= 49.0f) goto L3F;
L3E:;
    mTarget = cTektightTarget_Home;
L3F:;
    TektightTarget target2 = mTarget;
    if (target2 == cTektightTarget_Player) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        mTargetPosition.x = playerPosition->x;
        mTargetPosition.y = playerPosition->y;
        mTargetPosition.z = playerPosition->z;
    } else if (target2 == cTektightTarget_Home) {
        mTargetPosition = mStartPosition;
    } else if (target2 == cTektightTarget_Wander) {
        makeVector(&mTargetPosition, getRandom()->getU32((s32)(s32)0xFF49F49F), 5.6f);
        mTargetPosition.y = 0.0f;
        mTargetPosition.setAdd(mTargetPosition, mStartPosition);
    } else if (target2 == cTektightTarget_FirePillar) {
        Actor* firePillar = mFirePillar;
        mTargetPosition = firePillar->mPosition;
    }
    playAnim(1, -1, 0);
}

void EnemyTektight::enterWait()
{
    f32 x;
    mJumpStep = 0;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    mRepeatNum = (s32)getRandom()->getU32(3) + 1;
    playAnim(5, -1, 0);
    mWalkSpeed = 1.0f;
    setAnimSpeed(1.0f);
}

void EnemyTektight::enterWalk()
{
    sead::Vector3f toTarget;
    f32 z;
    f32 toHomeX;
    f32 toHomeZ;
    mJumpStep = 0;
    mWalkSpeed = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    TektightTarget target = mTarget;
    if (target != cTektightTarget_Player) {
        if (target == cTektightTarget_Home) {
            if (!isPlayerInRange(8.0f, 0.0f)) goto L3D;
        } else if (target == cTektightTarget_Wander) {
            if (!isPlayerInRange(8.0f, 0.0f)) goto L3D;
        } else {
            if (target != cTektightTarget_FirePillar || mFirePillar) goto L3D;
            if (!isPlayerInRange(8.0f, 0.0f)) goto L3C;
        }
        mTarget = cTektightTarget_Player;
        goto L3D;
    }
    toHomeX = mStartPosition.x - mPosition.x;
    toHomeZ = mStartPosition.z - mPosition.z;
    if (toHomeX * toHomeX + toHomeZ * toHomeZ <= 49.0f) goto L3D;
L3C:;
    mTarget = cTektightTarget_Home;
L3D:;
    TektightTarget target2 = mTarget;
    if (target2 == cTektightTarget_Player) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        mTargetPosition.x = playerPosition->x;
        mTargetPosition.y = playerPosition->y;
        mTargetPosition.z = playerPosition->z;
    } else if (target2 == cTektightTarget_Home) {
        mTargetPosition = mStartPosition;
    } else if (target2 == cTektightTarget_Wander) {
        makeVector(&mTargetPosition, getRandom()->getU32((s32)(s32)0xFF49F49F), 5.6f);
        mTargetPosition.y = 0.0f;
        mTargetPosition.setAdd(mTargetPosition, mStartPosition);
    } else if (target2 == cTektightTarget_FirePillar) {
        Actor* firePillar = mFirePillar;
        mTargetPosition = firePillar->mPosition;
    }
    toTarget.setSub(mTargetPosition, mPosition);
    z = toTarget.z;
    mMoveVelocity.x = toTarget.x;
    mMoveVelocity.z = z;
    mMoveVelocity.y = 0.0f;
    mMoveVelocity.normalize();
    playAnim(0, -1, 0);
}

void EnemyTektight::executeReaction()
{
    f32 x;
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    mModelScale.x = 1.0f;
    mModelScale.y = 1.0f;
    mModelScale.z = 1.0f;
    if (mLife <= 0) {
        mStateMachine.change(cState_Die);
        return;
    }
    if (!isOnGround()) {
        mStateMachine.change(cState_Wait);
        return;
    }
    mStateMachine.change(cState_Jump);
}

void EnemyTektight::findFirePillar()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    f32 nearestDistance = 8.0f;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorTable* actorTable = &sActorMgr2->mTable;
    mFirePillar = NULL;
    ActorBase** entry = actorTable->mActors;
    while (entry != end) {
        actorTable = (ActorTable*)data_00725B44;
        ActorBase* actor = *entry;
        actor = sead::DynamicCast<Actor>(actor);
        if (actor) {
            f32 diffX = field<f32>(actor, 0x3D0) - mPosition.x;
            f32 diffZ = field<f32>(actor, 0x3D8) - mPosition.z;
            f32 distance = __builtin_sqrtf(diffX * diffX + diffZ * diffZ);
            actorTable = (ActorTable*)((Actor*)*entry)->getActorId();
            if ((u32)(s32)actorTable == (u32)cActorId_ObjFirePillar) {
                actorTable = (ActorTable*)bits(distance);
                if ((s32)actorTable < 0x41000000 && distance < nearestDistance) {
                    nearestDistance = distance;
                    mFirePillar = (Actor*)actor;
                    mTarget = cTektightTarget_FirePillar;
                }
            }
        }
        entry = &entry[1];
    }
}

void EnemyTektight::enterReaction()
{

}

void EnemyTektight::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    f32 x;
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    setAnimSpeed(1.0f);
    playAnim(6, -1, 0);
}

bool EnemyTektight::onCollide(ContactInfo* contact)
{
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.1f || (contact->mAttribute & 0x1F) == 3) mWallNormalSum.setAdd(mWallNormalSum, contact->mNormal);
    return EnemyBase::onCollide(contact);
}

void EnemyTektight::calc()
{
    s32 b18;
    f32 x;
    s32 targetEyeAngle;
    s32 state = updateDamage();
    if (state != 0) {
        s8 state2 = mStateMachine.mState;
        if (state2 != 3 && state2 != 4 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        if ((u8)mStateMachine.mState != cState_Jump) {
            f32 fallSpeed = mVelocity.y - 0.018f;
            if (fallSpeed < -0.3f) fallSpeed = -0.3f;
            mVelocity.y = fallSpeed;
            stopFall(&mVelocity.y);
        }
        move();
        mWallNormalSum.x = 0.0f;
        mWallNormalSum.y = 0.0f;
        mWallNormalSum.z = 0.0f;
        updateCollision();
        if (isOnWall()) mWallNormalSum.normalize();
        if (!isFrozen()) {
            s32 anim = getAnim();
            if (anim != 5 && anim != 0 && anim != 1) {
                targetEyeAngle = 0;
            } else {
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                s32 angleTo = getAngleTo(&mPosition, playerPosition, mAngle);
                s32 eyeAngle = angleTo;
                b18 = angleTo;
                s32 absoluteAngle = absAngle(&b18);
                s32 limit = sTektightEyeAngleMax;
                if ((u32)absoluteAngle >= 0x40000000) eyeAngle = (s32)(s32)0x80000000 - eyeAngle;
                if ((u32)eyeAngle <= (u32)limit || (u32)eyeAngle > (u32)(limit + 0x40000000)) {
                    if ((u32)eyeAngle < (u32)(limit + (s32)(s32)0x80000000)) goto L87;
                    limit = -limit;
                    if ((u32)limit <= (u32)eyeAngle) goto L87;
                }
                eyeAngle = limit;
            L87:;
                targetEyeAngle = eyeAngle;
            }
            chase(&mEyeAngle, targetEyeAngle, sTektightEyeTurnSpeed);
            mJointCallback.mAngle = mEyeAngle;
        }
        updateModel(NULL, 0);
        state = (u8)mStateMachine.mState;
        if (state == 1) setPlayerLook(2, 5.0f);
    }
}

void EnemyTektight::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyTektight::executeJump()
{
    sead::Vector3f toTarget;
    f32 x;
    s32 jumpStep = mJumpStep;
    if (jumpStep == 0) {
        if (isAnimEnd()) {
            mJumpStep++;
            mStateMachine.mTimer = 0;
            playAnim(2, 0, 0);
            toTarget.setSub(mTargetPosition, mPosition);
            toTarget.y = 0.0f;
            toTarget.normalize();
            f32 speedX = toTarget.x * 0.0625f;
            mMoveVelocity.x = speedX;
            f32 speedZ = toTarget.z * 0.0625f;
            mMoveVelocity.z = speedZ;
            mMoveVelocity.y = 0.0f;
            mVelocity.y = 0.5f;
            mVelocity.x = speedX;
            mVelocity.z = speedZ;
            playSE(sead::SafeString("SE_Tektight_JUMP"), NULL);
        }
    } else {
        if (jumpStep == 1) {
            if (isOnWall()) {
                f32 wallSpeed = mVelocity.x * mWallNormalSum.x + mVelocity.y * mWallNormalSum.y + mVelocity.z * mWallNormalSum.z;
                if (0.0f > wallSpeed) {
                    mVelocity.setMulAdd(wallSpeed * -1.5f, mWallNormalSum, mVelocity);
                    if (mVelocity.y < 0.0f) mVelocity.y = 0.3f;
                    f32 x25 = mVelocity.z * 0.3f;
                    mVelocity.x *= 0.3f;
                    mVelocity.z = x25;
                }
            }
            mVelocity.y -= 0.018f;
            if (!isOnGround()) {
                if (mVelocity.y < -0.4f) mVelocity.y = -0.4f;
                return;
            }
            mJumpStep++;
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            playAnim(3, 0, 0);
            playSE(sead::SafeString("SE_Tektight_LAND"), NULL);
            return;
        }
        if (jumpStep == 2 && isAnimEnd()) {
            s32 repeatNum = mRepeatNum - 1;
            mRepeatNum = repeatNum;
            if (repeatNum > 0) {
                enterJump();
                return;
            }
            mStateMachine.change(cState_Walk);
        }
    }
}

void EnemyTektight::executeWait()
{
    s32 animLoopNum = getAnimLoopNum();
    if (animLoopNum >= mRepeatNum) {
        if (!isPlayerInRange(8.0f, 0.0f) || !isOnGround()) {
            mStateMachine.change(cState_Wait);
            return;
        }
        mStateMachine.change(cState_Jump);
        mRepeatNum = 2;
    }
}

void EnemyTektight::executeWalk()
{
    f32 walkSpeed = mWalkSpeed;
    f32 newSpeed = walkSpeed + (0.04f - walkSpeed) * 0.08f;
    mWalkSpeed = newSpeed;
    mVelocity.x = mMoveVelocity.x * newSpeed;
    mVelocity.z = mMoveVelocity.z * newSpeed;
    f32 x2 = newSpeed * 40.0f;
    if (x2 > 1.0f) x2 = 1.0f;
    setAnimSpeed(x2);
    if (mStateMachine.mTimer >= 0x3C) mStateMachine.change(cState_Wait);
}

EnemyTektight::EnemyTektight(ActorParam* param)
    : EnemyBase(param, &sEnemyTektightParam)
{
    f32 minHeightDiff;
    f32 maxHeightDiff;
    mStateMachine.mOwner = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mJoint = -1;
    mJointCallback.mAngle = 0;
    mTarget = cTektightTarget_Wander;
    copy<2>((void*)mCollideDelegate.mFunction, (void*)data_0069AB6C);
    mCollideDelegate.mOwner = this;
    mEyeAngle = 0;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createAnim(9);
    for (s32 i = 0; i < 9; i++) {
        addAnim(i, sEnemyTektightAnimNames[i]);
    }
    startAnim();
    setAnimFrame(0.0f);
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyTektightMaterialAnimNames[0]);
    startMaterialAnim();
    setMaterialAnimFrame(0.0f);
    setMaterialAnimSpeed(0.0f);
    updateMaterialAnim(0);
    s32 eyeJoint = mModel->findJoint("eye0");
    if (eyeJoint != 0xFFFF) {
        mJointCallback.mJoint = eyeJoint;
        H3dBoneTransform* eyeTransform = &mModel->mSkeletonState->mTransforms[eyeJoint];
        eyeTransform->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    s32 strength = (u8)(u16)param->mArgs[1];
    if (strength == 0) {
        setMaterialAnimFrame(0.0f);
        updateMaterialAnim(0);
    } else if (strength == 1) {
        setLife(mLife << 1);
        Collider* attack = mAttack;
        attack->mAttr.mDamage = 0xFFFF & attack->mAttr.mDamage << 1;
        setMaterialAnimFrame(1.0f);
        updateMaterialAnim(0);
    }
    setLaunchAnim(7, -1);
    mStunAnim = 8;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setFallAnim(7);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyTektight::enterWait, &EnemyTektight::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyTektight::enterWalk, &EnemyTektight::executeWalk, NULL);
    mStateMachine.registerState(cState_Jump, "cState_Jump", &EnemyTektight::enterJump, &EnemyTektight::executeJump, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyTektight::enterReaction, &EnemyTektight::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyTektight::enterDie, &EnemyTektight::executeDie, NULL);
    mStateMachine.change(cState_Wait);
    mBodyOffset.y -= 0.75f;
    if ((u16)param->mArgs[2] == 1) {
        minHeightDiff = -3.5f;
        maxHeightDiff = 3.5f;
    } else {
        minHeightDiff = -2.5f;
        maxHeightDiff = 2.5f;
    }
    mMinHeightDiff = minHeightDiff;
    mMaxHeightDiff = maxHeightDiff;
}

EnemyTektight::~EnemyTektight()
{

}
