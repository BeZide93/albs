#include "Actor/Enemy/EnemyKuChase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "Types.hpp"

extern s32 data_0069779C;
extern s32 data_006977A0;
extern u8 data_006977AC[];

f32 EnemyKuChase::getDamageRate(HitInfo* hit)
{
    HitKind kind = hit->mKind;
    if (kind == cHitKind_Fire || (kind == cHitKind_Rod && hit->mElement == 1)) return 100.0f;
    return 1.0f;
}

void EnemyKuChase::enterReturn()
{
    mVelocity.y = getGravity();
    mSpeed = 0.04f;
    playAnim(1, -1, 0);
    mWaterFrames = 0;
}

// A point near the player, or beside them when they look toward it.
F3 EnemyKuChase::chooseTargetOffset()
{
    s32 b1038;
    s32 b1034;
    sead::Vector3f offset;
    sead::Vector3f fromPlayer;
    sead::Vector3f vector;
    s32 difference;
    f32 x;
    f32 x8;
    s32 playerAngle = *sPlayerMgr->mPlayerAngle;
    vector.setSub(mPosition, *Actor::getPlayerPosition());
    f32 y = vector.y;
    f32 z = vector.z;
    fromPlayer.x = vector.x;
    fromPlayer.y = y;
    fromPlayer.z = z;
    s32 angle = angleOf(fromPlayer);
    difference = playerAngle - angle;
    if ((u32)absAngle(&difference) >= 0x40000000 || (s32)(mChaseTimer.mDuration - mChaseTimer.mTime) <= 0x1E) {
        offset.x = getRandom()->getF32() * 1.0f - 0.5f;
        x8 = 0.0f;
        offset.z = getRandom()->getF32() * 1.0f - 0.5f;
    } else {
        f32 x9 = getRandom()->getF32();
        b1038 = playerAngle - (angle + (s32)(s32)0xC0000000);
        f32 distance = x9 * 1.0f + 2.5f;
        s32 absDifference = absAngle(&b1038);
        b1034 = playerAngle - (angle + 0x40000000);
        if ((u32)absDifference >= (u32)absAngle(&b1034)) {
            makeVector(&offset, angle + (s32)(s32)0xC0000000, distance);
            x8 = 0.0f;
        } else {
            makeVector(&offset, angle + 0x40000000, distance);
            x8 = 0.0f;
        }
    }
    return pack(offset.x, x8, offset.z);
}

bool EnemyKuChase::isWaterAhead()
{
    s32 query[11];
    s32 start[3];
    s32 end[3];
    sead::Vector3f offset;
    sead::Vector3f ahead;
    f32 x;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0xC) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    makeVector(&offset, mAngle, 2.0f);
    offset.y = 0.0f;
    ahead.setAdd(mPosition, offset);
    s32 x9 = bits(ahead.x);
    f32 x10 = ahead.y - 1.5f;
    field<s32>(start, 0x8) = bits(ahead.z);
    field<s32>(start, 0x0) = x9;
    field<f32>(start, 0x4) = x10;
    s32 v3 = field<s32>(start, 0x8);
    field<s32>(end, 0x0) = x9;
    field<f32>(end, 0x4) = x10;
    field<s32>(end, 0x8) = v3;
    field<f32>(end, 0x4) = x10 + 3.0f;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0x20) = (s32)start;
    field<s32>(query, 0x4) = (s32)&mWaterFilter;
    field<s32>(query, 0x14) = 0xD87;
    field<s32>(query, 0x0) = 0;
    bool isHit = sCollisionMgr->checkLine((SweepQuery*)query, 3);
    if (isHit) isHit = true;
    return isHit;
}

void EnemyKuChase::enterReaction()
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

void EnemyKuChase::enterToFieldEd()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = getGravity();
    playAnim(5, 0, 0);
}

void EnemyKuChase::enterToFieldSt()
{
    makeVector(&mVelocity, mAngle, 0.03f);
    mVelocity.y = getGravity();
    playAnim(4, -1, 0);
    mEnemyFlags |= 128;
}

void EnemyKuChase::enterToWaterEd()
{
    makeVector(&mVelocity, mAngle, 0.03f);
    mVelocity.y = getGravity();
    playAnim(3, 0, 0);
    playSE(sead::SafeString("SE_Zora_DISAPPEAR"), NULL);
}

void EnemyKuChase::enterToWaterSt()
{
    f32 x;
    mTargetHeadAngle = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = getGravity();
    playAnim(2, -1, 0);
}

bool EnemyKuChase::filterWater(ContactInfo* contact)
{
    u16 attribute = contact->mAttribute;
    return (attribute & 0x7E0) != 0x180 || (attribute & 0x1F) != 7 ? 0 : 1;
}

void EnemyKuChase::calc()
{
    sead::Vector3f shadowScale;
    f32 x;
    f32 y;
    setDieKnockBack(9, -1, -1, 0.27f, 0.03f, 0x14, false, 0x7FFF);
    if (updateDamage()) {
        if ((u8)mStateMachine.mState != cState_Reaction) {
            if (mGuardContact->mActorId != 0) sPlayerMgr->getPlayerId();
            if (checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        }
        mStateMachine.execute();
        u32 time = mWaitTimer.mTime;
        if (time < mWaitTimer.mDuration) mWaitTimer.mTime = (s32)time + 1;
        if (!touchesValley()) {
            if (!isOnGround()) {
                if ((u8)mStateMachine.mState != cState_Reaction) {
                    f32 gravity = getGravity();
                    f32 velocityY = mVelocity.y - gravity;
                    if (velocityY < -0.2f) velocityY = -0.2f;
                    mVelocity.y = velocityY;
                }
            } else {
                mVelocity.y = getGroundVelocityY();
            }
        }
        s32 targetHeadAngle = mTargetHeadAngle;
        if (targetHeadAngle == 0) {
            chaseRate(&mJointCallback.mAngle, targetHeadAngle, 0xB60B60, 0x7FFFFFFF, 0.1f);
        } else {
            chaseRate(&mJointCallback.mAngle, targetHeadAngle, 0xB60B60, 0x7FFFFFFF, 0.3f);
        }
        move();
        updateCollision();
        updateModel(NULL, 0);
        Shadow* shadow = mShadow;
        f32 x39 = shadow->mScale.x;
        y = shadow->mScale.y;
        shadowScale.z = shadow->mScale.z;
        shadowScale.x = x39;
        shadowScale.y = y;
        f32 landShadowScale = mLandShadowScale;
        shadowScale.x = landShadowScale;
        shadowScale.z = landShadowScale;
        mShadow->setScale(&shadowScale);
    }
}

void EnemyKuChase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyKuChase::executeWait()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    if (mWaitTimer.mTime >= mWaitTimer.mDuration) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 deltaX = mPosition.x - playerPosition->x;
        f32 deltaZ = mPosition.z - playerPosition->z;
        if (deltaX * deltaX + deltaZ * deltaZ < 144.0f) {
            mPosition = mStartPosition;
            vector.setSub(*Actor::getPlayerPosition(), mPosition);
            toPlayer = vector;
            mAngle = angleOf(toPlayer);
            if (!isWaterAhead()) {
                mEnemyFlags |= 0x84;
                mStateMachine.change(cState_ToFieldSt);
                playSE(sead::SafeString("SE_Ku_APPEAR"), NULL);
                return;
            }
            mWaitTimer.mDuration = 0x3C;
            mWaitTimer.mRate = 0.016666668f;
            mWaitTimer.mTime = 0;
        }
    }
}

EnemyKuChase::EnemyKuChase(ActorParam* param)
    : EnemyBase(param, &sEnemyKuChaseParam)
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
    mLandShadowScale = 0.0f;
    mWaterFrames = 0;
    mWaterFilter.mOwner = NULL;
    copy<2>((void*)mWaterFilter.mFunction, (void*)data_006977AC);
    mJointCallback.mOwner = this;
    mJointCallback.mHeadJoint = 0;
    mJointCallback.mAngle = 0;
    mTargetHeadAngle = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    createAnim(0xA);
    for (s32 i = 0; i < 0xA; i++) {
        addAnim(i, sEnemyKuChaseAnimNames[i]);
    }
    startAnim();
    changeAnim(3, 0, 0);
    setAnimFrame(getAnimFrameMax());
    setAnimSpeed(0.0f);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyKuChase::enterWait, &EnemyKuChase::executeWait, NULL);
    mStateMachine.registerState(cState_ToFieldSt, "cState_ToFieldSt", &EnemyKuChase::enterToFieldSt, &EnemyKuChase::executeToFieldSt, NULL);
    mStateMachine.registerState(cState_ToFieldEd, "cState_ToFieldEd", &EnemyKuChase::enterToFieldEd, &EnemyKuChase::executeToFieldEd, NULL);
    mStateMachine.registerState(cState_Chase, "cState_Chase", &EnemyKuChase::enterChase, &EnemyKuChase::executeChase, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyKuChase::enterReaction, &EnemyKuChase::executeReaction, NULL);
    mStateMachine.registerState(cState_Return, "cState_Return", &EnemyKuChase::enterReturn, &EnemyKuChase::executeReturn, NULL);
    mStateMachine.registerState(cState_ToWaterSt, "cState_ToWaterSt", &EnemyKuChase::enterToWaterSt, &EnemyKuChase::executeToWaterSt, NULL);
    mStateMachine.registerState(cState_ToWaterEd, "cState_ToWaterEd", &EnemyKuChase::enterToWaterEd, &EnemyKuChase::executeToWaterEd, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyKuChase::enterDie, &EnemyKuChase::executeDie, NULL);
    mStateMachine.change(cState_Wait);
    mPosition.y = -15.0f;
    updateModel(NULL, 0);
    setMoveKind(4);
    mStunAnim = 8;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setLaunchAnim(7, -1);
    setKnockBackAnim(6, -1, 0x7FFF);
    setDieKnockBack(9, -1, -1, 0.27f, 0.03f, 0x14, false, 0x7FFF);
    setFallAnim(7);
    s32 v23 = data_0069779C;
    s32 v24 = data_006977A0;
    mWaterFilter.mOwner = this;
    mWaterFilter.mFunction[0] = v23;
    mWaterFilter.mFunction[1] = v24;
    s32 headJoint = mModel->findJoint("head");
    mJointCallback.mHeadJoint = headJoint;
    H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[headJoint];
    h3dBoneTransform->mFlags |= 16;
    mModel->mJointCallback = &mJointCallback;
}

EnemyKuChase::~EnemyKuChase()
{

}
