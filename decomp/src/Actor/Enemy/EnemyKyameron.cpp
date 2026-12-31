#include "Actor/Enemy/EnemyKyameron.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

extern s32 data_00697844;
extern s32 data_00697848;

void EnemyKyameron::postCalc(s32 result)
{
    if (mFollowsSurface == 1 && result == 0 && sEventMgr->mCurrent) {
        updateHeight();
        updateModel(NULL, 0);
    }
    EnemyBase::postCalc(result);
}

void EnemyKyameron::enterDie()
{
    die(-1);
}

void EnemyKyameron::enterMove()
{
    playAnim(0, 0, 0);
}

void EnemyKyameron::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Appear) return;
    mStateMachine.change(mLife <= 0 ? 3 : 1);
}

void EnemyKyameron::updateHeight()
{
    s32 end[3];
    s32 correction[3];
    s32 query[11];
    sead::Vector3f start;
    s32 x;
    start = mPosition;
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    field<s32>(end, 0x0) = bits(mPosition.x);
    field<s32>(end, 0x4) = y;
    field<s32>(end, 0x8) = z;
    start.y += 10.0f;
    field<f32>(end, 0x4) = flt(y) - 10.0f;
    x = bits(sead::Vector3f::zero.x);
    s32 y2 = bits(sead::Vector3f::zero.y);
    field<s32>(correction, 0x8) = bits(sead::Vector3f::zero.z);
    field<s32>(correction, 0x0) = x;
    field<s32>(correction, 0x4) = y2;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x20) = (s32)&start;
    field<s32>(query, 0x1C) = (s32)end;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 128;
    field<s32>(query, 0x0) = (s32)correction;
    if (sCollisionMgr->checkLine((SweepQuery*)query, 0xFF)) mPosition.y = field<f32>(end, 0x4) + field<f32>(correction, 0x4) + 0.01f;
}

EnemyReactionKind EnemyKyameron::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind result = reaction;
    if ((u8)damage->mKind != 0xB && result != cRT_AttackBack) {
        s32 kind = (u8)result;
        if (kind != 0x1E && (u32)(kind - 0xE) > 3) return result;
    }
    mStateMachine.change(cState_Die);
    result = cRT_None;
    return result;
}

void EnemyKyameron::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 3 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyKyameron::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyKyameron::onCollide(ContactInfo* contact)
{
    s32 normalAngle;
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.4f) {
        f32 z = contact->mNormal.z;
        f32 x = contact->mNormal.x;
        if (z == 0.0f && x == 0.0f) {
            normalAngle = 0;
        } else if (!(z >= 0.0f)) {
            if (!(x >= 0.0f)) {
                if (!(z <= x)) {
                    normalAngle = (s32)(s32)0xC0000000 - atanTable(z / x);
                } else {
                    normalAngle = atanTable(x / z) + (s32)(s32)0x80000000;
                }
            } else if (!(-z >= x)) {
                normalAngle = atanTable(-z / x) + 0x40000000;
            } else {
                normalAngle = (s32)(s32)0x80000000 - atanTable(x / -z);
            }
        } else if (!(x >= 0.0f)) {
            if (!(z >= -x)) {
                normalAngle = atanTable(z / -x) + (s32)(s32)0xC0000000;
            } else {
                normalAngle = -atanTable(-x / z);
            }
        } else if (!(z >= x)) {
            normalAngle = 0x40000000 - atanTable(z / x);
        } else {
            normalAngle = atanTable(x / z);
        }
        s32 moveAngle = mMoveAngle;
        s32 angleDiff = normalAngle - (moveAngle + (s32)(s32)0x80000000);
        if ((u32)(angleDiff + 0x3FFFFFFF) < 0x7FFFFFFF) {
            mHasBounced = true;
            mBounceAngle = angleDiff + moveAngle + angleDiff + (s32)(s32)0x80000000;
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyKyameron::executeMove()
{
    s32 effect2[2];
    HitQuery query;
    s32 effect[2];
    f32 x;
    s32 time = mMoveTime + 1;
    mMoveTime = time;
    if (time >= 0xB4) {
        xlink::UserInstanceELink* effects2 = mEventPlayer.mEffects;
        if (effects2) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect2), effects2, "Break");
        playSE(sead::SafeString("SE_Kyameron_DISAPPEAR"), NULL);
        mIsDead = true;
        return;
    }
    query.mCorrection = NULL;
    query.mContactDelegate = NULL;
    query.mFilterDelegate = NULL;
    query.mRoom = -1;
    query.mOwnerId = 0;
    query.mCodeMask = 0xFF;
    query.mHitAttr = NULL;
    query.mShape = NULL;
    query.unk20 = 0;
    query.mOwnerId = mId;
    query.mShape = mAttackShape;
    if (sCollisionMgr->checkHitInRoom(&query, 4)) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Break");
        playSE(sead::SafeString("SE_Kyameron_DISAPPEAR"), NULL);
        mIsDead = true;
    }
    if (mHasBounced) {
        mMoveAngle = mBounceAngle;
        mHasBounced = false;
    }
    s32 moveAngle = mMoveAngle;
    f32* sinCosEntry = &sSinCosTable[((u32)moveAngle >> 0x18) * 4];
    mPosition.x = mPosition.x + (*sinCosEntry + sinCosEntry[1] * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.112f;
    mPosition.z = mPosition.z + (sinCosEntry[2] + sinCosEntry[3] * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.112f;
}

EnemyKyameron::EnemyKyameron(ActorParam* param)
    : EnemyBase(param, &sEnemyKyameronParam)
{
    mStateMachine.mOwner = NULL;
    mMoveTime = 0;
    mMoveAngle = 0;
    mBounceAngle = 0;
    mHasBounced = false;
    mFollowsSurface = false;
    s32 v = data_00697844;
    s32 v2 = data_00697848;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v;
    mCollideDelegate.mFunction[1] = v2;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createAnim(2);
    for (s32 i = 0; i < 2; i++) {
        addAnim(i, sEnemyKyameronAnimNames[i]);
    }
    startAnim();
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyKyameronMaterialAnimNames[0]);
    startMaterialAnim();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyKyameron::enterAppear, &EnemyKyameron::executeAppear, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyKyameron::enterMove, &EnemyKyameron::executeMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyKyameron::enterReaction, &EnemyKyameron::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyKyameron::enterDie, &EnemyKyameron::executeDie, NULL);
    if (((u16)param->mArgs[2] & 2) == 0) {
        mStateMachine.change(cState_Appear);
    } else {
        mStateMachine.change(cState_Move);
    }
    updateModel(NULL, 0);
    s16 direction = param->mArgs[1];
    mMoveAngle = (s32)(direction == 1 ? (void*)(s32)0xA0000000 : direction == 2 ? (void*)(s32)0xE0000000 : direction != 3 ? (void*)0x60000000 : (void*)0x20000000);
    mFollowsSurface = (u16)param->mArgs[2] & 1;
    setMoveKind(3);
    mEnemyFlags = mEnemyFlags & ~0x4000000 | 0x20000000;
}

EnemyKyameron::~EnemyKyameron()
{

}
