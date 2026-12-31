#include "Actor/Enemy/EnemyBubble.hpp"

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
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_00695868;
extern s32 data_0069586C;
extern s32 data_00695870;
extern s32 data_00695874;
extern s32 data_00695878;
extern s32 data_0069587C;
extern s32 data_00695880;
extern s32 data_00695884;

f32 EnemyBubble::getDamageRate(HitInfo* hit)
{
    HitKind kind = hit->mKind;
    s8 state = mStateMachine.mState;
    return ((state != 1 && state != 2) || kind != cHitKind_Tornado) && kind != cHitKind_Fire && (kind != cHitKind_Rod || hit->mElement != 1) ? 1.0f : 0.0f;
}

void EnemyBubble::enterEscape()
{
    playAnim(3, -1, 0);
    mHopTime = 0.0f;
    changeHitAttr(mPutOutHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
    mTimer = 0;
    mAngle = ((u32)(getAngleToPlayer() + (s32)(s32)0xC0000000) >> 0x1E << 0x1E) + (s32)(s32)0xE0000000;
    mHopWaitFrames = 0x1E;
    mHopSpeed = 0.2f;
}

void EnemyBubble::enterRevival()
{
    changeAnim(4, -1, 0);
    playSE(sead::SafeString("SE_Bubble_BURN"), NULL);
}

void EnemyBubble::enterTornado()
{
    playAnim(1, -1, 0);
    mTimer = 0;
    mHopTime = 0.0f;
    changeHitAttr(mPutOutHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
    playSE(sead::SafeString("SE_Bubble_TORNADO_DRIVE_UP"), NULL);
}

void EnemyBubble::enterReaction()
{
    f32 x;
    changeHitAttr(mPutOutHitAttr);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x20000;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyBubble::onFocusEnd()
{
    mIsCameraFocused = false;
}

void EnemyBubble::onFocusStart()
{
    mIsCameraFocused = true;
}

EnemyReactionKind EnemyBubble::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction != cRT_AttackBack) {
        s8 kind = damage->mKind;
        if (kind != 0xF || mBurningHitAttr != mHitAttr) {
            HitAttr* burningHitAttr = mBurningHitAttr;
            HitAttr* hitAttr = mHitAttr;
            if (burningHitAttr != hitAttr || (kind != 9 && kind != 0xA && kind != 7 && kind != 6)) {
                if (burningHitAttr != hitAttr || kind != 5) {
                    mStatus |= 128;
                    return reaction;
                }
                s32 hitAngle = angleOf(mHit->mDirection);
                sPlayerMgr->damageWithFire(false, hitAngle, -mAttack->mAttr.mDamage, 0.1f);
                return cRT_None;
            }
        }
    }
    return cRT_None;
}

void EnemyBubble::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 6 && state != 7) {
        if (mLife > 0) {
            HitInfo* hit = mHit;
            if (hit->mKindMask != 0 && (mEnemyFlags & 128) != 0) {
                HitKind kind = hit->mKind;
                if (kind == cHitKind_Tornado) {
                    if (state == 1 || state == 2) goto L3F;
                    mStateMachine.change(cState_Tornado);
                    goto L3F;
                }
                if (kind == cHitKind_Fire || kind == cHitKind_Lantern) {
                    if (state != 3) goto L3F;
                } else {
                    if (kind != cHitKind_Rod || hit->mElement != 1) goto L22;
                    if (state != 3) goto L3F;
                }
                mStateMachine.change(cState_Revival);
                goto L3F;
            }
        L22:;
            if ((mStatus & 0x2000000) != 0) {
                s32 angleDiff = *sPlayerMgr->mPlayerAngle - (mAngle + (s32)(s32)0x80000000);
                if ((u32)(angleDiff + 0x3FFFFFFF) < 0x7FFFFFFF) {
                    s32 bounceAngle = mAngle + angleDiff + angleDiff + (s32)(s32)0x80000000;
                    mHasBounced = true;
                    mBounceAngle = bounceAngle;
                }
            }
        }
        if (checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    }
L3F:;
    mStateMachine.execute();
    move();
    updateCollision();
    updateModel(&mModelAngle, 0);
}

void EnemyBubble::executeDie()
{
    mEnemyFlags |= 0x1000;
}

// Bounces off a wall like light off a mirror.
bool EnemyBubble::onCollide(ContactInfo* contact)
{
    s8 state = mStateMachine.mState;
    if (state == 0 || state == 3) {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y < 0.4f) {
            s32 normalAngle = angleOf(contact->mNormal);
            s32 angleDiff = normalAngle - (mAngle + (s32)(s32)0x80000000);
            if ((u32)(angleDiff + 0x3FFFFFFF) < 0x7FFFFFFF) {
                s32 bounceAngle = mAngle + angleDiff + angleDiff + (s32)(s32)0x80000000;
                mHasBounced = true;
                mBounceAngle = bounceAngle;
            }
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyBubble::executeMove()
{
    f32 x;
    if (mIsCameraFocused) return;
    if (mHasBounced) {
        s32 bounceAngle = mBounceAngle;
        mHasBounced = false;
        mAngle = bounceAngle;
    }
    s32 angle = mAngle;
    f32* table = &sSinCosTable[((u32)angle >> 0x18) * 4];
    mPosition.x = mPosition.x + (*table + table[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.075f;
    mPosition.z = mPosition.z + (table[2] + table[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.075f;
    playSE2(sead::SafeString("SE_Bubble_BURNING"), NULL);
}

EnemyBubble::EnemyBubble(ActorParam* param)
    : EnemyBase(param, &sEnemyBubbleParam)
{
    s32 v = data_00695868;
    s32 v2 = data_0069586C;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v;
    mCollideDelegate.mFunction[1] = v2;
    s32 v4 = data_00695870;
    s32 v3 = data_00695874;
    mUpdateModelDelegate.mOwner = this;
    mUpdateModelDelegate.mFunction[0] = v4;
    mUpdateModelDelegate.mFunction[1] = v3;
    s32 v6 = data_00695878;
    s32 v5 = data_0069587C;
    mOwnHitFilterDelegate.mOwner = this;
    mOwnHitFilterDelegate.mFunction[0] = v6;
    mOwnHitFilterDelegate.mFunction[1] = v5;
    mHopTime = 0.0f;
    mHopSpeed = 0.0f;
    mModelAngle = 0;
    mBounceAngle = 0;
    mTimer = 0;
    mHopWaitFrames = 0;
    mBurningHitAttr = NULL;
    mPutOutHitAttr = NULL;
    mStateMachine.mOwner = NULL;
    mHasBounced = false;
    mIsCameraFocused = false;
    s32 v7 = data_00695880;
    s32 v8 = data_00695884;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v7;
    mCollideDelegate.mFunction[1] = v8;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createAnim(9);
    for (s32 i = 0; i < 9; i++) {
        addAnim(i, sEnemyBubbleAnimNames[i]);
    }
    startAnim();
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyBubbleMaterialAnimNames[0]);
    startMaterialAnim();
    setMaterialAnimFrame(0.0f);
    setMaterialAnimSpeed(0.0f);
    updateMaterialAnim(0);
    mBurningHitAttr = mHitAttr;
    mPutOutHitAttr = getHitAttr(1);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.initialize(this, 8);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyBubble::enterMove, &EnemyBubble::executeMove, NULL);
    mStateMachine.registerState(cState_Tornado, "cState_Tornado", &EnemyBubble::enterTornado, &EnemyBubble::executeTornado, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyBubble::enterFall, &EnemyBubble::executeFall, NULL);
    mStateMachine.registerState(cState_Escape, "cState_Escape", &EnemyBubble::enterEscape, &EnemyBubble::executeEscape, NULL);
    mStateMachine.registerState(cState_Revival, "cState_Revival", &EnemyBubble::enterRevival, &EnemyBubble::executeRevival, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &EnemyBubble::enterEvent, &EnemyBubble::executeEvent, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyBubble::enterReaction, &EnemyBubble::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyBubble::enterDie, &EnemyBubble::executeDie, NULL);
    if ((u16)param->mArgs[2] == 0) {
        mStateMachine.change(cState_Move);
    } else {
        mStateMachine.change(cState_Event);
    }
    mEnemyFlags |= 0x8000;
    s16 args = param->mArgs[1];
    mAngle = (s32)(args == 1 ? (void*)(s32)0xA0000000 : args == 2 ? (void*)(s32)0xE0000000 : args != 3 ? (void*)0x60000000 : (void*)0x20000000);
    mOwnUpdateModel = &mUpdateModelDelegate;
    mHitFilter = (EnemyBaseDelegate*)&mOwnHitFilterDelegate;
    setLaunchAnim(5, -1);
    mStunAnim = 6;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setKnockBackAnim(7, -1, (u32)-1 >> 0x11);
    setDieKnockBack(8, -1, -1, -1.0f, -1.0f, -1, false, (u32)-1 >> 0x11);
    mBreakMaterial = 2;
}

EnemyBubble::~EnemyBubble()
{

}
