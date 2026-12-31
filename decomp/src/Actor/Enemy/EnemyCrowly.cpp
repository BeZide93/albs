#include "Actor/Enemy/EnemyCrowly.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyCrowlyStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "Types.hpp"

// Looks for ground below it every 25 frames; without any it gets a taller body, so that the player can still hit it.
void EnemyCrowly::updateBodySize()
{
    s32 query[11];
    s32 lineEnd[3];
    sead::Vector3f lineStart;
    sead::Vector3f push;
    f32 x;
    u16 bodyCheckWaitFrames = mBodyCheckWaitFrames;
    if (bodyCheckWaitFrames == 0) {
        mBodyCheckWaitFrames = 0x19;
        field<s32>(query, 0x4) = 0;
        field<s32>(query, 0x8) = 0;
        field<s32>(query, 0x14) = 0xFF;
        field<s32>(query, 0xC) = 0;
        field<s16>(query, 0x10) = -1;
        field<s32>(query, 0x18) = 0;
        field<s32>(query, 0x1C) = 0;
        field<s32>(query, 0x20) = 0;
        field<f32>(query, 0x24) = 0.0f;
        field<u8>(query, 0x28) = 0;
        field<u8>(query, 0x29) = 1;
        lineStart = mPosition;
        field<s32>(query, 0x20) = (s32)&lineStart;
        s32 y = bits(mPosition.y);
        s32 positionZ = bits(mPosition.z);
        field<s32>(lineEnd, 0x0) = bits(mPosition.x);
        field<s32>(lineEnd, 0x4) = y;
        field<s32>(lineEnd, 0x8) = positionZ;
        field<f32>(lineEnd, 0x4) = flt(y) - 2.4f;
        field<s32>(query, 0x1C) = (s32)lineEnd;
        push = *&sead::Vector3f::zero;
        field<s32>(query, 0x0) = (s32)&push;
        field<s32>(query, 0x14) = 0x78;
        if (sCollisionMgr->checkLine((SweepQuery*)query, 3)) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            if (mPosition.y - 2.4f + field<f32>(field<s32>(query, 0x0), 0x4) > playerPosition->y + 0.5f) {
                mBodySize = mNormalBodySize;
                mBodyOffset.x = 0.0f;
                mBodyOffset.y = 0.0f;
                mBodyOffset.z = 0.0f;
                return;
            }
        }
        extendBody();
        return;
    }
    mBodyCheckWaitFrames = bodyCheckWaitFrames - 1;
}

void EnemyCrowly::extendBody()
{
    f32 z = mNormalBodySize.z;
    mBodySize.x = mNormalBodySize.x;
    mBodySize.y = 3.0f;
    mBodySize.z = z;
    mBodyOffset.x = 0.0f;
    mBodyOffset.y = -0.6f;
    mBodyOffset.z = 0.0f;
}

void EnemyCrowly::calc()
{
    f32 heightRate = (mPosition.y - mGroundHeight) * 0.09090909f * 0.5f;
    if (heightRate < 0.0f) {
        heightRate = 0.0f;
    } else if (heightRate > 0.35f) {
        heightRate = 0.35f;
    }
    mScale = heightRate + 1.0f;
    updateBodySize();
    s32 state = updateDamage();
    if (state != 0) {
        s8 state2 = mStateMachine.mState;
        if (state2 != 4 && state2 != 5 && !isTouchingPlayer() && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        move();
        updateCollision();
        updateModel(NULL, 0);
        f32 movedX = mPosition.x - mPrevPosition.x;
        f32 movedZ = mPosition.z - mPrevPosition.z;
        mMovedDistanceSq = movedX * movedX + movedZ * movedZ;
        state = mStateMachine.mState;
        if (state == 1 || state == 2) setPlayerLook(2, 5.0f);
    }
}

void EnemyCrowly::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyCrowly::executeWait()
{
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 toPlayerX = playerPosition->x - mPosition.x;
    f32 toPlayerZ = playerPosition->z - mPosition.z;
    EnemyCrowly* roomAt = (EnemyCrowly*)bits(toPlayerX * toPlayerX + toPlayerZ * toPlayerZ);
    if (0x41F20000 >= (s32)roomAt) {
        s16 room = mRoom;
        roomAt = this;
        if (room >= 0) {
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            roomAt = (EnemyCrowly*)sMapMgr->getRoomAt(playerPosition2);
            if ((u32)(s32)roomAt == (u32)room) {
                mStateMachine.change(cState_Hovering);
                s32 actorId = getActorId();
                if (actorId != cActorId_EnemyKyune) {
                    playSE(sead::SafeString("SE_Crowly_V_FLY_START"), NULL);
                    return;
                }
                playSE(sead::SafeString("SE_Kyune_V_FLY_START"), NULL);
            }
        }
    }
}

EnemyCrowly::EnemyCrowly(ActorParam* param)
    : EnemyBase(param, &sEnemyCrowlyParam)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    mDiveTimer.mDuration = 0xFFFF;
    mDiveTimer.mRate = 0.000015259022f;
    mDiveTimer.mTime = 0;
    unk8EC = 0.0f;
    unk8F0 = 0.0f;
    unk8F4 = 0.0f;
    mTargetDirection.x = 0.0f;
    mTargetDirection.y = 0.0f;
    mTargetDirection.z = 0.0f;
    mNormalBodySize = *&sead::Vector3f::ones;
    mClimbAcceleration = 0.0f;
    mMovedDistanceSq = 0.0f;
    mGroundHeight = 0.0f;
    mStep = 0;
    mWallClimbFrames = 0;
    mBodyCheckWaitFrames = 0;
    createAnim(6);
    for (s32 i = 0; i < 6; i++) {
        addAnim(i, sEnemyCrowlyAnimNames[i]);
    }
    startAnim();
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 groundHeight = playerPosition->y;
    mGroundHeight = groundHeight;
    f32 heightRate = (mPosition.y - groundHeight) * 0.09090909f * 0.5f;
    if (heightRate < 0.0f) {
        heightRate = 0.0f;
    } else if (heightRate > 0.35f) {
        heightRate = 0.35f;
    }
    mScale = heightRate + 1.0f;
    updateModel(NULL, 0);
    mNormalBodySize = mBodySize;
    extendBody();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyCrowly::enterWait, &EnemyCrowly::executeWait, NULL);
    mStateMachine.registerState(cState_Hovering, "cState_Hovering", &EnemyCrowly::enterHovering, &EnemyCrowly::executeHovering, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyCrowly::enterAttack, &EnemyCrowly::executeAttack, NULL);
    mStateMachine.registerState(cState_GoHome, "cState_GoHome", &EnemyCrowly::enterGoHome, &EnemyCrowly::executeGoHome, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyCrowly::enterReaction, &EnemyCrowly::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyCrowly::enterDie, &EnemyCrowly::executeDie, NULL);
    mStateMachine.change(cState_Wait);
    setMoveKind(2);
    disableCodes5And6();
    mStunAnim = 5;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setDieKnockBack(4, -1, -1, -1.0f, -1.0f, -1, false, (u32)-1 >> 0x11);
    setKnockBackAnim(3, -1, (u32)-1 >> 0x11);
}

EnemyCrowly::~EnemyCrowly()
{

}
