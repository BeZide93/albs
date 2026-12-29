#include "Actor/Enemy/EnemyIceBubble.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/AngleTables.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

extern s32 data_00696FE4;
extern s32 data_00696FE8;
extern s32 data_00696FEC;
extern s32 data_00696FF0;
extern s32 data_00696FF4;
extern s32 data_00696FF8;
extern s32 data_00696FFC;
extern s32 data_00697000;
extern s32 data_00697004;
extern s32 data_00697008;

f32 EnemyIceBubble::getDamageRate(HitInfo* hit)
{
    f32 rate;
    s8 state = mStateMachine.mState;
    if (state == 1 || state == 2) {
        if (mFireTimer == 0) {
            mFireTimer = 0x14;
        } else {
            HitKind kind = hit->mKind;
            rate = 0.0f;
            if (kind == cHitKind_Fire || (kind == cHitKind_Rod && hit->mElement == 1)) return rate;
        }
    }
    rate = 1.0f;
    return rate;
}

void EnemyIceBubble::enterEscape()
{
    playAnim(3, -1, 0);
    mBounceFrame = 0.0f;
    changeHitAttr(mBareHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
    mCounter = 0;
    mAngle = ((u32)(getAngleToPlayer() + (s32)(s32)0xC0000000) >> 0x1E << 0x1E) + (s32)(s32)0xE0000000;
    mWaitTimer = 0x1E;
    mBounceSpeed = 0.2f;
}

void EnemyIceBubble::enterRevival()
{
    playAnim(4, -1, 0);
}

void EnemyIceBubble::enterTornado()
{
    playAnim(1, -1, 0);
    mCounter = 0;
    mBounceFrame = 0.0f;
    changeHitAttr(mBareHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
    playSE(sead::SafeString("SE_Bubble_TORNADO_DRIVE_UP"), NULL);
}

void EnemyIceBubble::enterReaction()
{
    f32 x;
    changeHitAttr(mBareHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyIceBubble::updateOwnModel()
{
    updateModel(&mModelAngle, 0);
}

bool EnemyIceBubble::filterOwnHit(ContactInfo* contact)
{
    mBodyShape->mAttribute = 0;
    if (mBurningHitAttr == mHitAttr) {
        HitKind hitKind = contact->mOtherAttr->mHitKind;
        if (hitKind == cHitKind_Boomerang || hitKind == cHitKind_HookShot || hitKind == cHitKind_Arrow) mBodyShape->mAttribute = 0xA0;
    }
    return filterHit(contact);
}

EnemyReactionKind EnemyIceBubble::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction != cRT_AttackBack) {
        s8 kind = damage->mKind;
        if (kind != 0xF || mBurningHitAttr != mHitAttr) {
            HitAttr* burningHitAttr = mBurningHitAttr;
            HitAttr* hitAttr = mHitAttr;
            if (burningHitAttr != hitAttr || (kind != 9 && kind != 0xA && kind != 7 && kind != 6)) {
                if (burningHitAttr == hitAttr && kind == 5) {
                    sPlayerMgr->damageWithIce(-mAttack->mAttr.mDamage);
                    return cRT_None;
                }
                mStatus |= 128;
                return reaction;
            }
        }
    }
    return cRT_None;
}

void EnemyIceBubble::calc()
{
    u8 fireTimer = mFireTimer;
    if (fireTimer != 0) mFireTimer = fireTimer - 1;
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 5 && state != 6) {
        if (mLife > 0) {
            HitInfo* hit = mHit;
            if (hit->mKindMask != 0 && (mEnemyFlags & 128) != 0) {
                HitKind kind = hit->mKind;
                if (kind == cHitKind_Fire || (kind == cHitKind_Rod && hit->mElement == 1)) {
                    if (mBurningHitAttr == mHitAttr) {
                        if (state == 1 || state == 2) goto L4D;
                        mFireTimer = 0x14;
                        mStateMachine.change(cState_Tornado);
                        goto L4D;
                    }
                    if (state == 1 || state == 2) goto L4D;
                }
                if (mBurningHitAttr == mHitAttr && kind == cHitKind_Rod && hit->mElement == 2) goto L4D;
                if (kind == cHitKind_Ice) {
                    if (state != 3 && state != 2) goto L4D;
                    mStateMachine.change(cState_Revival);
                    goto L4D;
                }
            }
            if ((mStatus & 0x2000000) != 0) {
                s32 difference = *sPlayerMgr->mPlayerAngle - (mAngle + (s32)(s32)0x80000000);
                if ((u32)(difference + 0x3FFFFFFF) < 0x7FFFFFFF) {
                    s32 newReflectAngle = mAngle + difference + difference + (s32)(s32)0x80000000;
                    mIsReflected = true;
                    mReflectAngle = newReflectAngle;
                }
            }
        }
        if (checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    }
L4D:;
    mStateMachine.execute();
    move();
    updateCollision();
    updateModel(&mModelAngle, 0);
}

void EnemyIceBubble::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyIceBubble::onActorHit(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        Actor* actor2 = sead::DynamicCast<Actor>(actor);
        if (actor2) {
            s32 angleTo = getAngleTo(&actor2->mPosition, &mPosition, 0);
            s32 difference = angleTo - (mAngle + (s32)(s32)0x80000000);
            if ((u32)(difference + 0x3FFFFFFF) < 0x7FFFFFFF) {
                s32 newReflectAngle = difference + mAngle + difference + (s32)(s32)0x80000000;
                mIsReflected = true;
                mReflectAngle = newReflectAngle;
            }
        }
    }
    return true;
}

bool EnemyIceBubble::onCollide(ContactInfo* contact)
{
    s32 wallAngle;
    s8 state = mStateMachine.mState;
    if (state == 0 || state == 3) {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y < 0.4f) {
            f32 normalZ = contact->mNormal.z;
            f32 normalX = contact->mNormal.x;
            if (normalZ == 0.0f && normalX == 0.0f) {
                wallAngle = 0;
            } else if (!(normalZ >= 0.0f)) {
                if (!(normalX >= 0.0f)) {
                    if (!(normalZ <= normalX)) {
                        wallAngle = (s32)(s32)0xC0000000 - atanTable(normalZ / normalX);
                    } else {
                        wallAngle = atanTable(normalX / normalZ) + (s32)(s32)0x80000000;
                    }
                } else if (!(-normalZ >= normalX)) {
                    wallAngle = atanTable(-normalZ / normalX) + 0x40000000;
                } else {
                    wallAngle = (s32)(s32)0x80000000 - atanTable(normalX / -normalZ);
                }
            } else if (!(normalX >= 0.0f)) {
                if (!(normalZ >= -normalX)) {
                    wallAngle = atanTable(normalZ / -normalX) + (s32)(s32)0xC0000000;
                } else {
                    wallAngle = -atanTable(-normalX / normalZ);
                }
            } else if (!(normalZ >= normalX)) {
                wallAngle = 0x40000000 - atanTable(normalZ / normalX);
            } else {
                wallAngle = atanTable(normalX / normalZ);
            }
            s32 difference = wallAngle - (mAngle + (s32)(s32)0x80000000);
            if ((u32)(difference + 0x3FFFFFFF) < 0x7FFFFFFF) {
                s32 newReflectAngle = mAngle + difference + difference + (s32)(s32)0x80000000;
                mIsReflected = true;
                mReflectAngle = newReflectAngle;
            }
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyIceBubble::executeMove()
{
    f32 x;
    s32 reflectAngle;
    checkHitInRoom(mAttackShape, (ContactDelegate*)&mActorHitDelegate, 4, NULL, NULL);
    if (mIsReflected) {
        reflectAngle = mReflectAngle;
        mIsReflected = false;
        mAngle = reflectAngle;
    } else {
        reflectAngle = mAngle;
    }
    f32* sinCos = &sSinCosTable[((u32)reflectAngle >> 0x18) * 4];
    mPosition.x = mPosition.x + (*sinCos + sinCos[1] * ((f32)(u32)(reflectAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.075f;
    mPosition.z = mPosition.z + (sinCos[2] + sinCos[3] * ((f32)(u32)(reflectAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.075f;
    playSE2(sead::SafeString("SE_IceBubble_BURNING"), NULL);
}

EnemyIceBubble::EnemyIceBubble(ActorParam* param)
    : EnemyBase(param, &sEnemyIceBubbleParam)
{
    s32 v = data_00696FE4;
    s32 v2 = data_00696FE8;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v;
    mCollideDelegate.mFunction[1] = v2;
    s32 v4 = data_00696FEC;
    s32 v3 = data_00696FF0;
    mModelDelegate.mOwner = this;
    mModelDelegate.mFunction[0] = v4;
    mModelDelegate.mFunction[1] = v3;
    s32 v6 = data_00696FF4;
    s32 v5 = data_00696FF8;
    mOwnHitFilter.mOwner = this;
    mOwnHitFilter.mFunction[0] = v6;
    mOwnHitFilter.mFunction[1] = v5;
    s32 v8 = data_00696FFC;
    s32 v7 = data_00697000;
    mActorHitDelegate.mOwner = this;
    mActorHitDelegate.mFunction[0] = v8;
    mActorHitDelegate.mFunction[1] = v7;
    mBounceFrame = 0.0f;
    mBounceSpeed = 0.0f;
    mModelAngle = 0;
    mReflectAngle = 0;
    mCounter = 0;
    mWaitTimer = 0;
    mFireTimer = 0;
    mBurningHitAttr = NULL;
    mBareHitAttr = NULL;
    mStateMachine.mOwner = NULL;
    mIsReflected = false;
    s32 v9 = data_00697004;
    s32 v10 = data_00697008;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v9;
    mCollideDelegate.mFunction[1] = v10;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createAnim(9);
    for (s32 i = 0; i < 9; i++) {
        addAnim(i, sEnemyIceBubbleAnimNames[i]);
    }
    startAnim();
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyIceBubbleMaterialAnimNames[0]);
    startMaterialAnim();
    setMaterialAnimFrame(1.0f);
    setMaterialAnimSpeed(0.0f);
    updateMaterialAnim(0);
    mBurningHitAttr = mHitAttr;
    mBareHitAttr = getHitAttr(1);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyIceBubble::enterMove, &EnemyIceBubble::executeMove, NULL);
    mStateMachine.registerState(cState_Tornado, "cState_Tornado", &EnemyIceBubble::enterTornado, &EnemyIceBubble::executeTornado, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyIceBubble::enterFall, &EnemyIceBubble::executeFall, NULL);
    mStateMachine.registerState(cState_Escape, "cState_Escape", &EnemyIceBubble::enterEscape, &EnemyIceBubble::executeEscape, NULL);
    mStateMachine.registerState(cState_Revival, "cState_Revival", &EnemyIceBubble::enterRevival, &EnemyIceBubble::executeRevival, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyIceBubble::enterReaction, &EnemyIceBubble::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyIceBubble::enterDie, &EnemyIceBubble::executeDie, NULL);
    mStateMachine.change(cState_Move);
    mEnemyFlags |= 0x8000;
    s16 direction = param->mArgs[1];
    mAngle = (s32)(direction == 1 ? (void*)(s32)0xA0000000 : direction == 2 ? (void*)(s32)0xE0000000 : direction != 3 ? (void*)0x60000000 : (void*)0x20000000);
    mOwnUpdateModel = &mModelDelegate;
    mHitFilter = (EnemyBaseDelegate*)&mOwnHitFilter;
    setLaunchAnim(5, -1);
    mStunAnim = 6;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    mBreakMaterial = 2;
    setKnockBackAnim(7, -1, (u32)-1 >> 0x11);
    setDieKnockBack(8, -1, -1, -1.0f, -1.0f, -1, false, (u32)-1 >> 0x11);
}

EnemyIceBubble::~EnemyIceBubble()
{

}
