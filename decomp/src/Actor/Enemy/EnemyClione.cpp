#include "Actor/Enemy/EnemyClione.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyClione::calc()
{
    f32 scale = 1.0f;
    f32 heightRate = (mPosition.y - mGroundHeight) * 0.22222222f;
    if (heightRate < 0.0f) {
        heightRate = 0.0f;
    } else if (heightRate > 1.0f) {
        heightRate = scale;
    }
    if (!(heightRate <= 0.0f)) scale = heightRate >= 1.0f ? 1.3f : scale + 0.29999995f * heightRate;
    mScale = scale;
    mFloatPhase += 0x2222222;
    bool v = updateDamage();
    if (!v) return;
    s8 state = mStateMachine.mState;
    if (state != 7 && state != 8 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    move();
    updateCollision();
    updateModel(NULL, 0);
    setExtraSphere(&sEnemyClioneExtraSphereOffset, 0, 0.75f);
}

void EnemyClione::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyClione::executeHide()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Appear);
}

void EnemyClione::executeWait()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 floatPhase = mFloatPhase;
    f32* table = &sSinCosTable[((u32)floatPhase >> 0x18) * 4];
    mVelocity.y = (*table + table[1] * ((f32)(u32)(floatPhase & 0xFFFFFF) * 5.9604645e-8f)) * 0.02f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 toPlayerX = playerPosition->x - mPosition.x;
    f32 toPlayerY = playerPosition->y - mPosition.y;
    f32 toPlayerZ = playerPosition->z - mPosition.z;
    if (toPlayerX * toPlayerX + toPlayerY * toPlayerY + toPlayerZ * toPlayerZ <= 42.25f) mStateMachine.change((u8)mStateMachine.mState == cState_Wait ? 4 : 3);
}

EnemyClione::EnemyClione(ActorParam* param)
    : EnemyBase(param, &sEnemyClioneParam)
{
    f32 x;
    f32 z;
    mStateMachine.mOwner = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mHeadPosition.x = 0.0f;
    mJointCallback.mHeadPosition.y = 0.0f;
    mJointCallback.mHeadPosition.z = 0.0f;
    mStrokePhase = 0;
    mFloatPhase = 0;
    mDistancePhase = 0;
    unk904 = 0;
    mGroundHeight = 0.0f;
    mChaseTimer.mDuration = (u32)-1 >> 16;
    mChaseTimer.mRate = 0.000015259022f;
    mChaseTimer.mTime = 0;
    mAppearTimer.mDuration = (u32)-1 >> 16;
    mAppearTimer.mRate = 0.000015259022f;
    mAppearTimer.mTime = 0;
    unk928 = -1;
    mIsCirclingBackward = false;
    x = param->mPosition.x;
    f32 x2 = param->mPosition.y + 4.0f;
    z = param->mPosition.z;
    mPrevPosition.x = x;
    mPrevPosition.y = x2;
    mPrevPosition.z = z;
    mPosition.x = x;
    mPosition.y = x2;
    mPosition.z = z;
    createAnim(6);
    for (s32 i = 0; i < 6; i++) {
        addAnim(i, sEnemyClioneAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mAttackOffset = sead::Vector3f::zero;
    mBodyOffset = sead::Vector3f::zero;
    mGroundHeight = param->mPosition.y + 0.5f;
    s32 headJoint = mModel->findJoint("head");
    if (headJoint != (s32)((u32)-1 >> 16)) {
        mJointCallback.mHeadJoint = headJoint;
        H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[headJoint];
        h3dBoneTransform->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyClione::enterHide, &EnemyClione::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyClione::enterAppear, &EnemyClione::executeAppear, &EnemyClione::exitAppear);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyClione::enterWait, &EnemyClione::executeWait, NULL);
    mStateMachine.registerState(cState_Chase, "cState_Chase", &EnemyClione::enterChase, &EnemyClione::executeChase, NULL);
    mStateMachine.registerState(cState_BombSt, "cState_BombSt", &EnemyClione::enterBombSt, &EnemyClione::executeBombSt, NULL);
    mStateMachine.registerState(cState_BombEd, "cState_BombEd", &EnemyClione::enterBombEd, &EnemyClione::executeBombEd, NULL);
    mStateMachine.registerState(cState_GoHome, "cState_GoHome", &EnemyClione::enterGoHome, &EnemyClione::executeGoHome, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyClione::enterReaction, &EnemyClione::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyClione::enterDie, &EnemyClione::executeDie, NULL);
    if (mFlagNums[0] != 0 && !isFlagOn(0)) {
        mStateMachine.change(cState_Hide);
    } else {
        mStateMachine.change(cState_Wait);
    }
    setMoveKind(2);
    disableCodes5And6();
    mBodyMask |= 0x800;
    setKnockBackAnim(4, -1, 0x7FFF);
    setKnockBackAnimBlend(0);
    setDieKnockBack(4, -1, 0, -1.0f, -1.0f, -1, false, 0x7FFF);
    setDieAnimBlend(0);
}

EnemyClione::~EnemyClione()
{

}
