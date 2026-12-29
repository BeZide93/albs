#include "Actor/Enemy/EnemyTendol.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/SweepQuery.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void EnemyTendol::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    sead::Vector3f toPlayer;
    s32 v = (u8)reaction;
    s32 v2 = 0x1E;
    if (v != v2) {
        v = (u8)reaction - 0xE;
        v2 = 3;
    }
    if ((u32)v <= (u32)v2) {
        toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
        mAngle = angleOf(toPlayer);
    }
}

void EnemyTendol::calc()
{
    s32 rotation[4];
    sead::Matrix34f rollMatrix;
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 5 && state != 6 && !isTouchingPlayer() && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        move();
        updateCollision();
        updateModel(NULL, 0);
        if ((u8)mStateMachine.mState == cState_Fly) {
            s32 rollAngle = mRollAngle;
            rotation[0] = 0;
            rotation[1] = 0;
            rotation[2] = rollAngle;
            makeMatrixZXY(&rollMatrix, (s32*)rotation, (sead::Vector3f*)&sead::Vector3f::zero);
            ActorModel* model = mModel;
            model->mFlags |= 0x40000000;
            multiplyMatrix(&model->mMatrix, &mModel->mMatrix, &rollMatrix);
            mModel->updateMatrix();
            chaseRate(&mRollAngle, sEnemyTendolRollAngle, 0xB60B60, 0x7FFFFFFF, 0.1f);
        }
    }
}

void EnemyTendol::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyTendol::executeFly()
{
    s32 query[11];
    sead::Vector3f from;
    s32 to[4];
    f32 x;
    s32 v7;
    s32 y;
    playSE2(sead::SafeString("SE_Tendol_FLY"), NULL);
    circleCamera(false);
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 targetHeight = 10.4f + playerPosition->y * 1.5f;
    if (targetHeight > 12.0f) targetHeight = 12.0f;
    mTargetPosition.y = targetHeight;
    moveToTarget(1.0f);
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        v7 = (s32)time + 1;
        mTimer.mTime = v7;
    } else {
        s32 frame = sSceneMgr->mFrame;
        s32 v8 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)frame)) >> 32) >> 1;
        s32 v9 = v8 - (v8 << 2);
        v7 = frame + v9;
        if (frame + v9 == 0) {
            from = mPosition;
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            s32 x14 = bits(playerPosition2->x);
            y = bits(playerPosition2->y);
            field<s32>(to, 0x8) = bits(playerPosition2->z);
            field<s32>(to, 0x0) = x14;
            field<s32>(to, 0x4) = y;
            field<s32>(query, 0x4) = 0;
            field<s16>(query, 0x10) = -1;
            field<s32>(query, 0x0) = 0;
            field<s32>(query, 0x8) = 0;
            field<s32>(query, 0xC) = 0;
            field<s32>(query, 0x18) = 0;
            field<f32>(query, 0x24) = 0.0f;
            field<s32>(query, 0x20) = (s32)&from;
            field<u8>(query, 0x28) = 0;
            field<s32>(query, 0x1C) = (s32)to;
            field<u8>(query, 0x29) = 1;
            field<s32>(query, 0x14) = 0x78;
            v7 = sCollisionMgr->checkLine((SweepQuery*)query, 0x33);
            if (v7 == 0) mStateMachine.change(cState_Attack);
        }
    }
}

void EnemyTendol::executeWait()
{
    s32 isNear;
    if (getPlayerDistanceSq() < 25.0f) {
        isNear = 1;
    } else {
        isNear = 0;
    }
    mIsPlayerNear = isNear;
    if (isNear != 0) mStateMachine.change(cState_Surface);
}

EnemyTendol::EnemyTendol(ActorParam* param)
    : EnemyBase(param, &sEnemyTendolParam)
{
    mStateMachine.mOwner = NULL;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    mTargetPosition.z = mPosition.z;
    mTargetPosition.x = x;
    mTargetPosition.y = y;
    mCircleAngle = 0;
    mRollAngle = 0;
    field<f32>(this, 0x8F4) = 0.0f;
    mLandingSpeed = 0.0f;
    mFollowRate = 0.0f;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mIsPlayerNear = false;
    createAnim(0xB);
    for (s32 i = 0; i < 0xB; i++) {
        addAnim(i, sEnemyTendolAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyTendol::enterWait, &EnemyTendol::executeWait, NULL);
    mStateMachine.registerState(cState_Surface, "cState_Surface", &EnemyTendol::enterSurface, &EnemyTendol::executeSurface, NULL);
    mStateMachine.registerState(cState_Fly, "cState_Fly", &EnemyTendol::enterFly, &EnemyTendol::executeFly, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyTendol::enterAttack, &EnemyTendol::executeAttack, NULL);
    mStateMachine.registerState(cState_Hover, "cState_Hover", &EnemyTendol::enterHover, &EnemyTendol::executeHover, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyTendol::enterReaction, &EnemyTendol::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyTendol::enterDie, &EnemyTendol::executeDie, NULL);
    mStateMachine.change(cState_Wait);
    mStunAnim = 5;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setLaunchAnim(5, -1);
    setKnockBackAnim(3, 0, (u32)-1 >> 0x11);
    setDieKnockBack(6, -1, 0, -1.0f, -1.0f, -1, false, (u32)-1 >> 0x11);
    mEnemyFlags &= ~0x30;
    setMoveKind(2);
    mBodyMask |= 0x800;
    CollisionShape* attackShape = mAttackShape;
    if (attackShape) attackShape->mFlags |= 8;
    mEnemyFlags |= 0x8000;
}

EnemyTendol::~EnemyTendol()
{

}
