#include "Actor/Enemy/EnemyKuLand.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "Types.hpp"

extern u8 data_0069782C[];

f32 EnemyKuLand::getDamageRate(HitInfo* hit)
{
    HitKind kind = hit->mKind;
    if (kind == cHitKind_Fire || (kind == cHitKind_Rod && hit->mElement == 1)) return 100.0f;
    return 1.0f;
}

F3 EnemyKuLand::chooseTargetOffset()
{
    s32 difference2;
    s32 rest;
    sead::Vector3f offset;
    sead::Vector3f fromPlayer;
    sead::Vector3f difference;
    s32 angleDiff;
    f32 x;
    f32 x8;
    s32 playerAngle = *sPlayerMgr->mPlayerAngle;
    difference.setSub(mPosition, *Actor::getPlayerPosition());
    f32 fromPlayerY = difference.y;
    f32 fromPlayerZ = difference.z;
    fromPlayer.x = difference.x;
    fromPlayer.y = fromPlayerY;
    fromPlayer.z = fromPlayerZ;
    s32 fromPlayerAngle = angleOf(fromPlayer);
    angleDiff = playerAngle - fromPlayerAngle;
    if ((u32)absAngle(&angleDiff) >= 0x40000000 || (s32)(mChaseTimer.mDuration - mChaseTimer.mTime) <= 0x1E) {
        offset.x = getRandom()->getF32() * 1.0f - 0.5f;
        x8 = 0.0f;
        offset.z = getRandom()->getF32() * 1.0f - 0.5f;
    } else {
        f32 random = getRandom()->getF32();
        difference2 = playerAngle - (fromPlayerAngle + (s32)(s32)0xC0000000);
        f32 distance = random * 1.0f + 2.5f;
        s32 distanceLeft = absAngle(&difference2);
        rest = playerAngle - (fromPlayerAngle + 0x40000000);
        if ((u32)distanceLeft >= (u32)absAngle(&rest)) {
            makeVector(&offset, fromPlayerAngle + (s32)(s32)0xC0000000, distance);
            x8 = 0.0f;
        } else {
            makeVector(&offset, fromPlayerAngle + 0x40000000, distance);
            x8 = 0.0f;
        }
    }
    return pack(offset.x, x8, offset.z);
}

void EnemyKuLand::enterReaction()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTargetHeadAngle = 0;
    if (mLife > 0) {
        playSE(sead::SafeString("SE_Ku_V_DAMAGE"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Ku_V_DIE"), NULL);
}

void EnemyKuLand::enterToFieldEd()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = getGravity();
    playAnim(3, 0, 0);
}

void EnemyKuLand::enterToFieldSt()
{
    makeVector(&mVelocity, mAngle, 0.03f);
    mVelocity.y = getGravity();
    playAnim(2, -1, 0);
    mEnemyFlags |= 128;
}

void EnemyKuLand::calc()
{
    setDieKnockBack(7, -1, -1, 0.27f, 0.03f, 0x14, false, 0x7FFF);
    bool v2 = updateDamage();
    if (!v2) return;
    if ((u8)mStateMachine.mState != cState_Reaction) {
        if (mGuardContact->mActorId != 0) sPlayerMgr->getPlayerId();
        bool v4 = checkReaction(0, NULL);
        if (v4) mStateMachine.change(cState_Reaction);
    }
    mStateMachine.execute();
    u32 time = mWaitTimer.mTime;
    if (time < mWaitTimer.mDuration) mWaitTimer.mTime = (s32)time + 1;
    bool v13 = touchesValley();
    if (!v13) {
        bool v14 = isOnGround();
        if (!v14) {
            if ((u8)mStateMachine.mState != cState_Reaction) {
                f32 gravity = getGravity();
                f32 fallSpeed = mVelocity.y - gravity;
                if (fallSpeed < -0.2f) fallSpeed = -0.2f;
                mVelocity.y = fallSpeed;
            }
        } else {
            mVelocity.y = getGroundVelocityY();
        }
    }
    s32 targetHeadAngle = mTargetHeadAngle;
    chaseRate(&mJointCallback.mAngle, targetHeadAngle, 0xB60B60, 0x7FFFFFFF, targetHeadAngle == 0 ? 0.1f : 0.3f);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyKuLand::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyKuLand::executeWait()
{
    sead::Vector3f toPlayer;
    sead::Vector3f difference;
    if (mFlagNums[0] == 0) {
        if (mWaitTimer.mTime < mWaitTimer.mDuration) return;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 distanceX = mPosition.x - playerPosition->x;
        f32 distanceZ = mPosition.z - playerPosition->z;
        if (distanceX * distanceX + distanceZ * distanceZ >= 144.0f) return;
    } else {
        if (!isFlagOn(0)) return;
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        f32 distanceX2 = mPosition.x - playerPosition2->x;
        f32 distanceZ2 = mPosition.z - playerPosition2->z;
        if (distanceX2 * distanceX2 + distanceZ2 * distanceZ2 >= 144.0f) return;
    }
    mEnemyFlags |= 1;
    mParts.showModels(true);
    mEnemyFlags |= 2;
    mParts.showShadows(true);
    mPosition = mStartPosition;
    difference.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer = difference;
    mAngle = angleOf(toPlayer);
    mEnemyFlags |= 0x84;
    mStateMachine.change(cState_ToFieldSt);
    playSE(sead::SafeString("SE_EN_APPEAR"), NULL);
}

EnemyKuLand::EnemyKuLand(ActorParam* param)
    : EnemyBase(param, &sEnemyKuLandParam)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    unk8E0 = 0;
    mWaitTimer.mTime = 0;
    mWaitTimer.mDuration = 0;
    mWaitTimer.mRate = 1.0f;
    mChaseTimer.mDuration = 0xFFFF;
    mChaseTimer.mRate = 0.000015259022f;
    mChaseTimer.mTime = 0;
    mTargetTimer.mDuration = 0xFFFF;
    mTargetTimer.mRate = 0.000015259022f;
    mTargetTimer.mTime = 0;
    mTargetOffset = *&sead::Vector3f::zero;
    unk918 = 0.0f;
    mDelegate.mOwner = NULL;
    copy<2>((void*)mDelegate.mFunction, (void*)data_0069782C);
    mJointCallback.mOwner = this;
    mJointCallback.mHeadJoint = 0;
    mJointCallback.mAngle = 0;
    mTargetHeadAngle = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    createAnim(8);
    for (s32 i = 0; i < 8; i++) {
        addAnim(i, sEnemyKuLandAnimNames[i]);
    }
    startAnim();
    changeAnim(2, 0, 0);
    setAnimFrame(0.0f);
    setAnimSpeed(0.0f);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyKuLand::enterWait, &EnemyKuLand::executeWait, NULL);
    mStateMachine.registerState(cState_ToFieldSt, "cState_ToFieldSt", &EnemyKuLand::enterToFieldSt, &EnemyKuLand::executeToFieldSt, NULL);
    mStateMachine.registerState(cState_ToFieldEd, "cState_ToFieldEd", &EnemyKuLand::enterToFieldEd, &EnemyKuLand::executeToFieldEd, NULL);
    mStateMachine.registerState(cState_Chase, "cState_Chase", &EnemyKuLand::enterChase, &EnemyKuLand::executeChase, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyKuLand::enterReaction, &EnemyKuLand::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyKuLand::enterDie, &EnemyKuLand::executeDie, NULL);
    mEnemyFlags &= ~1;
    mParts.showModels(false);
    mEnemyFlags &= ~2;
    mParts.showShadows(false);
    mStateMachine.change(cState_Wait);
    mPosition.y = 0.0f;
    updateModel(NULL, 0);
    setMoveKind(0);
    mStunAnim = 6;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setLaunchAnim(5, -1);
    setKnockBackAnim(4, -1, 0x7FFF);
    setDieKnockBack(7, -1, -1, 0.27f, 0.03f, 0x14, false, 0x7FFF);
    setFallAnim(5);
    s32 headJoint = mModel->findJoint("head");
    mJointCallback.mHeadJoint = headJoint;
    H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[headJoint];
    h3dBoneTransform->mFlags |= 16;
    mModel->mJointCallback = &mJointCallback;
}

EnemyKuLand::~EnemyKuLand()
{

}
