#include "Actor/Enemy/EnemySoldierStateBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShooterStateBaseParts.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemySoldierBase.hpp"
#include "Actor/Enemy/EnemySoldierStateBaseStates.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyKyameron.hpp"
#include "System/StateMachineEnemyRupeeLike.hpp"
#include "System/StateMachineEnemySoldier.hpp"
#include "Types.hpp"

void func_0010BDF0();
extern u8 data_0069A67C[];
extern u8 data_0069A684[];
extern f32 data_0069A688;
extern u8 data_0069A68C[];
extern s32 data_0069A694;
extern s32 data_0069A698;
extern s32 data_0069A69C;
extern s32 data_0069A6A0;
extern s32 data_0069A6A4;
extern f32 data_0069A6A8;
extern f32 data_0069A6AC;
extern f32 data_0069A6B0;
extern s32 data_0069A6B4;
extern s32 data_0069A6B8;
extern s32 data_0069A6BC;
extern s32 data_0069A6C0;
extern s32 data_0069A6C4;
extern s32 data_0069A6C8;
extern s32 data_0069A6CC;
extern s32 data_0069A6D0;
extern s32 data_0069A6D4;
extern s32 data_0069A6D8;
extern s32 data_0069A6DC;
extern s32 data_0069A6E0;
extern s32 data_0069A6E4;
extern s32 data_0069A6E8;
extern s32 data_0069A6EC;
extern s32 data_0069A6F0;
extern f32 data_0069A6F4;
extern f32 data_0069A6F8;
extern f32 data_0069A6FC;
extern f32 data_0069A700;
extern s32 data_0069A704;
extern s32 data_0069A708;
extern s32 data_0069A70C;
extern s32 data_0069A710;
extern f32 data_0069A714;
extern f32 data_0069A718;
extern f32 data_0069A71C;
extern f32 data_0069A720;
extern f32 data_0069A724;
extern f32 data_0069A728;
extern f32 data_0069A72C;
extern f32 data_0069A730;
extern f32 data_0069A734;
extern f32 data_0069A738;
extern f32 data_0069A73C;
extern f32 data_0069A740;
extern s32 data_0069A744;
extern s32 data_0069A748;
extern s32 data_0069A74C;
extern s32 data_0069A750;
extern s32 data_0069A754;
extern s32 data_0069A758;

EnemySoldierStateBase::~EnemySoldierStateBase()
{

}

void EnemySoldierStateBase::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) {
        stopSE(sead::SafeString("SE_Soldier_DASH"), 0);
        if (!mIsAlert) func_00150DEC("SE_Soldier_DASH", 0);
        setAnim(5, -1, false);
    } else if ((u32)((u8)reaction - 0x15) <= 7) {
        setAnim(0xA, -1, false);
    }
}

EnemyReactionKind EnemySoldierStateBase::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (mLife <= 0 && ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3)) {
        if (!damage->isFromBehind(0)) {
            setDieKnockBack(6, 7, -1, 0.2f, 0.0f, 0x14, false, 0x7FFF);
        } else {
            setDieKnockBack(8, 9, -1, 0.2f, 0.0f, 0x14, true, 0x7FFF);
        }
    }
    mStatus |= 128;
    return reaction;
}

bool EnemySoldierStateBase::onWallContact(ContactInfo* contact)
{
    sead::Vector3f toMass;
    s32 angleDifference;
    f32 x;
    f32 z;
    f32 y;
    s32 isBlocked = onCollide(contact);
    if (isBlocked != 0) {
        if ((lsl(1, contact->mAttribute & 0x1F) & 7) != 0 || contact->mNormal.y > 0.707f) mVelocity.y = getGroundVelocityY();
        if (((lsl(1, contact->mAttribute & 0x1F) & 0x78) != 0 && 0x3F353F7D > bits(contact->mNormal.y)) || 0x3DCCCCCD > bits(contact->mNormal.y)) {
            mHitWallNormal = contact->mNormal;
            if (mIsBlocked || (u8)mStateMachine.mState != 1) return isBlocked;
            s32 angle = getAngle(contact->mNormal.x, contact->mNormal.z);
            angleDifference = mTargetAngle - angle;
            s32 absDifference = absAngle(&angleDifference);
            if ((u32)absDifference >= 0x60000000) {
                mIsBlocked = true;
                return isBlocked;
            }
        }
        if (!mIsBlocked && (u8)mStateMachine.mState == 1) {
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            MassBase* massBase = sead::DynamicCast<MassBase>(actor);
            if (massBase) {
                y = massBase->mPosition.y;
                if (mPosition.y - 0.1f <= y) {
                    z = massBase->mPosition.z;
                    toMass.x = massBase->mPosition.x;
                    toMass.y = y;
                    toMass.z = z;
                    toMass.setSub(toMass, mPosition);
                    s32 angle6 = getAngle(toMass.x, toMass.z);
                    mIsBlocked = (s32)((u32)(angle6 + 0x20000000) >> 0x1E) == (s32)((u32)(mAngle + 0x20000000) >> 0x1E) ? 1 : 0;
                }
            }
        }
    }
    return isBlocked;
}

void EnemySoldierStateBase::calc()
{
    sead::Vector3f shadowPosition;
    f32 x;
    s32 isStuck;
    s8 state2;
    bool v = updateDamage();
    if (!v) {
        mIsUpdated = v;
    } else {
        s32 waitFrames = mWaitFrames;
        if (waitFrames != 0) mWaitFrames = waitFrames - 1;
        s32 attackWaitFrames = mAttackWaitFrames;
        if (attackWaitFrames != 0) {
            mAttackWaitFrames = attackWaitFrames - 1;
            if (attackWaitFrames == 1) {
                mAttack->mIsEnabled = true;
                s8 state = mStateMachine.mState;
                if (state == 6 || state == 8) goto L25;
                mEnemyFlags |= 128;
            }
        }
        state2 = mStateMachine.mState;
        if (state2 == 4 || state2 == 5) goto L4C;
    L25:;
        if (!checkReaction(0, NULL)) {
            if ((u8)mStateMachine.mState != 3 && mWatchesForPlayer && noticesPlayer()) {
                exitState(&mStateMachine, 3);
                ((StateMachineBase*)&mStateMachine)->setState(3);
                enterState(&mStateMachine);
            }
        } else {
            exitState(&mStateMachine, 4);
            ((StateMachineBase*)&mStateMachine)->setState(4);
            enterState(&mStateMachine);
        }
    L4C:;
        mStateMachine.execute();
        mIsUpdated = true;
        s8 state3 = mStateMachine.mState;
        if (state3 != 6 && state3 != 8) applyGravity(&mVelocity.y, true, getGravity());
        stopFall(&mVelocity.y);
        move();
        updateCollision();
        updateModel(NULL, 0);
        s32 shadowJoint = mShadowJoint;
        sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[shadowJoint];
        shadowPosition.x = matrix34f->m[0][3];
        shadowPosition.y = matrix34f->m[1][3];
        shadowPosition.z = matrix34f->m[2][3];
        mShadow->setPosition(&shadowPosition);
        if ((u8)mStateMachine.mState == 1) {
            f32 velocityX = mVelocity.x;
            if (velocityX != 0.0f || mVelocity.z != 0.0f) {
                f32 dx = mPosition.x - mPrevPosition.x;
                f32 dz = mPosition.z - mPrevPosition.z;
                f32 velocityZ = mVelocity.z;
                if ((velocityX * velocityX + velocityZ * velocityZ) * 0.25f > dx * dx + dz * dz) {
                    isStuck = 1;
                    goto LA9;
                }
            }
            isStuck = 0;
        LA9:;
            mIsStuck = isStuck;
        }
    }
}

bool EnemySoldierStateBase::onBodyContact(ContactInfo* contact)
{
    sead::Vector3f toActor;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 angleDifference;
    f32 x;
    if (mIsAppearing) return false;
    if ((u8)mStateMachine.mState == 1 && mAngle == mTargetAngle) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        actor = sead::DynamicCast<Actor>(actor);
        if (actor) {
            HitAttr* hitAttr = actor->mHitAttr;
            if (hitAttr) {
                s32 layer = (u8)hitAttr->mLayer;
                if (layer == 1 || layer == 2 || layer == 4 || layer == 5) {
                    actor = sead::DynamicCast<Actor>(actor);
                    if (actor) {
                        vector.setSub(actor->mPosition, mPosition);
                        vector2 = vector;
                        toActor.setSub(actor->mPosition, mPosition);
                        s32 angle = getAngle(toActor.x, toActor.z);
                        angleDifference = angle - mAngle;
                        if ((u32)absAngle(&angleDifference) <= 0x15555555) mIsBlocked = true;
                    }
                }
            }
        }
    }
    return onGuardContact(contact);
}

void EnemySoldierStateBase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemySoldierStateBase::executeFind()
{
    EnemySoldierStateBase* soldier;
    chaseRate(&mJointCallback.mAngle, mTargetAngle, 0xB60B60, 0x38E38E3, 0.4f);
    if (mWaitFrames == 0) {
        mEnemyFlags |= 0x100;
        if (mOnFound[0] == 0) {
            s32 onFound = mOnFound[1];
            if ((onFound & 1) == 0 || onFound == 0) goto L38;
        }
        soldier = (EnemySoldierStateBase*)checkDerivedRuntimeTypeInfo(EnemySoldier::getRuntimeTypeInfoStatic());
        if (soldier) soldier = this;
        if (soldier) {
            s32 onFound2 = mOnFound[1];
            s32 object = (s32)((u8*)soldier + (onFound2 >> 1));
            ((void (*)(s32))((onFound2 & 1) == 0 ? mOnFound[0] : field<s32>(field<s32>(object, 0x0), mOnFound[0])))(object);
            return;
        }
    L38:;
        exitState(&mStateMachine, 1);
        ((StateMachineBase*)&mStateMachine)->setState(1);
        enterState(&mStateMachine);
    }
}

void EnemySoldierStateBase::executeWait()
{
    if (mWaitFrames == 0) {
        if (getRandom()->getU32(0x64) >= 0x32) {
            exitState(&mStateMachine, 2);
            ((StateMachineBase*)&mStateMachine)->setState(2);
            enterState(&mStateMachine);
            return;
        }
        exitState(&mStateMachine, 1);
        ((StateMachineBase*)&mStateMachine)->setState(1);
        enterState(&mStateMachine);
    }
}

void EnemySoldierStateBase::executeWalk()
{
    sead::Vector3f toTarget;
    f32 x;
    if (walk()) {
        s32 waitFrames = mWaitFrames;
        mLastDirection = 4;
        if (waitFrames == 0) {
            exitState(&mStateMachine, 2);
            ((StateMachineBase*)&mStateMachine)->setState(2);
            enterState(&mStateMachine);
            return;
        }
        if (chooseTarget(false)) {
            toTarget.setSub(mTarget, mPosition);
            mTargetAngle = getAngle(toTarget.x, toTarget.z);
        }
    }
    if (!mIsStuck) {
        mStuckFrames = 0;
    } else {
        s32 stuckFrames = mStuckFrames + 1;
        mStuckFrames = stuckFrames;
        if ((u32)stuckFrames <= 0xA) {
            mIsBlocked = false;
        } else {
            f32 fromStartX = mPosition.x - mStartPosition.x;
            f32 fromStartZ = mPosition.z - mStartPosition.z;
            if (!(mTerritoryRadiusSq > fromStartX * fromStartX + fromStartZ * fromStartZ)) goto L3B;
            mIsBlocked = true;
        }
    }
    if (!mIsBlocked) return;
    mIsWalkBlocked = true;
L3B:;
    exitState(&mStateMachine, 1);
    ((StateMachineBase*)&mStateMachine)->setState(1);
    enterState(&mStateMachine);
}

EnemySoldierStateBase::EnemySoldierStateBase(ActorParam* param, s32 stateNum, EnemySoldier* owner)
    : EnemySoldierBase(param)
{
    s32 b3c;
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    copy<2>((void*)mUpdateModelDelegate.mFunction, (void*)data_0069A68C);
    mUpdateModelDelegate.mOwner = this;
    mWaitFrames = 0;
    mStuckFrames = 0;
    mAttackWaitFrames = 0x14;
    mAppearAnim = -1;
    mIsUpdated = false;
    mIsBlocked = false;
    mIsAppearing = false;
    mTurnsFast = false;
    mIsStuck = false;
    s32 v = data_0069A694;
    s32 v2 = data_0069A698;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v;
    mCollideDelegate.mFunction[1] = v2;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    s32 v3 = data_0069A69C;
    s32 v4 = data_0069A6A0;
    mGuardContactDelegate.mOwner = this;
    mGuardContactDelegate.mFunction[0] = v3;
    mGuardContactDelegate.mFunction[1] = v4;
    b3c = mId;
    initCollider(mAttack, mAttackShape, mHitAttr, &b3c, mRoom, (ContactDelegate*)&mGuardContactDelegate, (u32)-1 >> 16);
    s32 v7 = (u8)stateNum << 1;
    mAttack->mIsEnabled = false;
    mEnemyFlags &= ~128;
    mStateMachine.mOwner = owner;
    mStateMachine.mStateNum = stateNum;
    void* p = operator new[]((u8)stateNum << 4);
    s32 v9 = (s32)((u8*)p + mStateMachine.mStateNum * 8);
    mStateMachine.mEnter = (StateMachine<EnemySoldier>::Enter*)p;
    mStateMachine.mExecute = (StateMachine<EnemySoldier>::Execute*)v9;
    if (v7 > 0) {
        s32 v10 = (s32)((u8*)p + -0x8);
        s32 v11 = v7 >> 1;
        if (v11 != 0) {
            do {
                s32 v12 = v10 + 8;
                v10 += 16;
                copy<2>((void*)v12, (void*)data_0069A67C);
                v11--;
                copy<2>((void*)v10, (void*)data_0069A67C);
            } while (v11 != 0);
        }
    }
    u8 stateNum2 = mStateMachine.mStateNum;
    void* p2 = operator new[](stateNum2 << 3);
    mStateMachine.mExit = (StateMachine<EnemySoldier>::Exit*)p2;
    if (stateNum2 > 0) {
        s32 v14 = (s32)((u8*)p2 + -0x8);
        if ((stateNum2 & 1) != 0) {
            v14 += 8;
            copy<2>((void*)v14, (void*)data_0069A684);
        }
        s32 v15 = stateNum2 >> 1;
        if (v15 != 0) {
            do {
                s32 v16 = v14 + 8;
                v14 += 16;
                v15--;
                copy<2>((void*)v16, (void*)data_0069A684);
                copy<2>((void*)v14, (void*)data_0069A684);
            } while (v15 != 0);
        }
    }
    if ((u8)stateNum > 0) {
        void* p3 = operator new[]((u8)stateNum * 0x24 + 8, NULL, 4);
        if (p3) {
            field<s32>(p3, 0x0) = 0x24;
            field<s32>(p3, 0x4) = (u8)stateNum;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p3 + 0x8, (void*)&func_0010BDF0, 0x24, (u8)stateNum);
            p3 = (u8*)p3 + 0x8;
        }
        if (p3) {
            field<s32>(this, 0x918) = (s32)p3;
            field<s32>(this, 0x914) = (u8)stateNum;
        }
    }
    owner->mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    owner->mEventPlayer.mStateNum = stateNum;
    copyText((sead::BufferedSafeString*)field<s32>(this, 0x918), sead::SafeString("cBaseState_Wait"), -1);
    StateMachine<EnemySoldier>::Enter* enter = mStateMachine.mEnter;
    f32 x22 = data_0069A6AC;
    f32 x23 = (f32&)data_0069A684;
    f32 x24 = data_0069A6A8;
    f32 x25 = data_0069A6B0;
    f32 x26 = data_0069A688;
    field<s32>(enter, 0x0) = data_0069A6A4;
    field<f32>(enter, 0x4) = x24;
    StateMachine<EnemySoldier>::Execute* execute = mStateMachine.mExecute;
    field<f32>(execute, 0x0) = x22;
    field<f32>(execute, 0x4) = x25;
    StateMachine<EnemySoldier>::Exit* exit = mStateMachine.mExit;
    field<f32>(exit, 0x0) = x23;
    field<f32>(exit, 0x4) = x26;
    sead::BufferedSafeString* bufferedSafeString = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 1) bufferedSafeString = (sead::BufferedSafeString*)((u8*)bufferedSafeString + 0x24);
    copyText(bufferedSafeString, sead::SafeString("cBaseState_Walk"), -1);
    StateMachine<EnemySoldier>::Enter* enter2 = mStateMachine.mEnter;
    s32 v23 = data_0069A6B8;
    s32 v24 = data_0069A6BC;
    s32 v25 = data_0069A6C0;
    s32 v26 = data_0069A6C4;
    s32 v27 = data_0069A6C8;
    field<s32>(enter2, 0x8) = data_0069A6B4;
    field<s32>(enter2, 0xC) = v23;
    StateMachine<EnemySoldier>::Execute* execute2 = mStateMachine.mExecute;
    field<s32>(execute2, 0x8) = v24;
    field<s32>(execute2, 0xC) = v25;
    StateMachine<EnemySoldier>::Exit* exit2 = mStateMachine.mExit;
    field<s32>(exit2, 0x8) = v26;
    field<s32>(exit2, 0xC) = v27;
    sead::BufferedSafeString* bufferedSafeString2 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 2) bufferedSafeString2 = (sead::BufferedSafeString*)((u8*)bufferedSafeString2 + 0x48);
    copyText(bufferedSafeString2, sead::SafeString("cBaseState_Search"), -1);
    StateMachine<EnemySoldier>::Enter* enter3 = mStateMachine.mEnter;
    s32 v30 = data_0069A6D0;
    s32 v32 = data_0069A6D4;
    s32 v31 = data_0069A6D8;
    s32 v33 = (s32&)data_0069A684;
    s32 v34 = (s32&)data_0069A688;
    field<s32>(enter3, 0x10) = data_0069A6CC;
    field<s32>(enter3, 0x14) = v30;
    StateMachine<EnemySoldier>::Execute* execute3 = mStateMachine.mExecute;
    field<s32>(execute3, 0x10) = v32;
    field<s32>(execute3, 0x14) = v31;
    StateMachine<EnemySoldier>::Exit* exit3 = mStateMachine.mExit;
    field<s32>(exit3, 0x10) = v33;
    field<s32>(exit3, 0x14) = v34;
    sead::BufferedSafeString* bufferedSafeString3 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 3) bufferedSafeString3 = (sead::BufferedSafeString*)((u8*)bufferedSafeString3 + 0x6C);
    copyText(bufferedSafeString3, sead::SafeString("cBaseState_Find"), -1);
    StateMachine<EnemySoldier>::Enter* enter4 = mStateMachine.mEnter;
    s32 v37 = data_0069A6E0;
    s32 v38 = data_0069A6E4;
    s32 v39 = data_0069A6E8;
    s32 v40 = data_0069A6EC;
    s32 v41 = data_0069A6F0;
    field<s32>(enter4, 0x18) = data_0069A6DC;
    field<s32>(enter4, 0x1C) = v37;
    StateMachine<EnemySoldier>::Execute* execute4 = mStateMachine.mExecute;
    field<s32>(execute4, 0x18) = v38;
    field<s32>(execute4, 0x1C) = v39;
    StateMachine<EnemySoldier>::Exit* exit4 = mStateMachine.mExit;
    field<s32>(exit4, 0x18) = v40;
    field<s32>(exit4, 0x1C) = v41;
    sead::BufferedSafeString* bufferedSafeString4 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 4) bufferedSafeString4 = (sead::BufferedSafeString*)((u8*)bufferedSafeString4 + 0x90);
    copyText(bufferedSafeString4, sead::SafeString("cBaseState_Reaction"), -1);
    StateMachine<EnemySoldier>::Enter* enter5 = mStateMachine.mEnter;
    f32 x43 = data_0069A6FC;
    f32 x44 = data_0069A700;
    f32 x45 = data_0069A6F8;
    f32 x46 = (f32&)data_0069A684;
    f32 x47 = data_0069A688;
    field<f32>(enter5, 0x20) = data_0069A6F4;
    field<f32>(enter5, 0x24) = x45;
    StateMachine<EnemySoldier>::Execute* execute5 = mStateMachine.mExecute;
    field<f32>(execute5, 0x20) = x43;
    field<f32>(execute5, 0x24) = x44;
    StateMachine<EnemySoldier>::Exit* exit5 = mStateMachine.mExit;
    field<f32>(exit5, 0x20) = x46;
    field<f32>(exit5, 0x24) = x47;
    sead::BufferedSafeString* bufferedSafeString5 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 5) bufferedSafeString5 = (sead::BufferedSafeString*)((u8*)bufferedSafeString5 + 0xB4);
    copyText(bufferedSafeString5, sead::SafeString("cBaseState_Die"), -1);
    StateMachine<EnemySoldier>::Enter* enter6 = mStateMachine.mEnter;
    s32 v46 = data_0069A708;
    s32 v47 = data_0069A70C;
    s32 v48 = data_0069A710;
    field<s32>(enter6, 0x28) = data_0069A704;
    field<s32>(enter6, 0x2C) = v46;
    StateMachine<EnemySoldier>::Execute* execute6 = mStateMachine.mExecute;
    field<s32>(execute6, 0x28) = v47;
    field<s32>(execute6, 0x2C) = v48;
    StateMachine<EnemySoldier>::Exit* exit6 = mStateMachine.mExit;
    field<f32>(exit6, 0x28) = x46;
    field<f32>(exit6, 0x2C) = x47;
    sead::BufferedSafeString* bufferedSafeString6 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 6) bufferedSafeString6 = (sead::BufferedSafeString*)((u8*)bufferedSafeString6 + 0xD8);
    copyText(bufferedSafeString6, sead::SafeString("cBaseState_Appear"), -1);
    StateMachine<EnemySoldier>::Enter* enter7 = mStateMachine.mEnter;
    f32 x56 = data_0069A718;
    f32 x57 = data_0069A71C;
    f32 x58 = data_0069A720;
    f32 x59 = data_0069A724;
    f32 x60 = data_0069A728;
    field<f32>(enter7, 0x30) = data_0069A714;
    field<f32>(enter7, 0x34) = x56;
    StateMachine<EnemySoldier>::Execute* execute7 = mStateMachine.mExecute;
    field<f32>(execute7, 0x30) = x57;
    field<f32>(execute7, 0x34) = x58;
    StateMachine<EnemySoldier>::Exit* exit7 = mStateMachine.mExit;
    field<f32>(exit7, 0x30) = x59;
    field<f32>(exit7, 0x34) = x60;
    sead::BufferedSafeString* bufferedSafeString7 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 7) bufferedSafeString7 = (sead::BufferedSafeString*)((u8*)bufferedSafeString7 + 0xFC);
    copyText(bufferedSafeString7, sead::SafeString("cBaseState_GrassAppear"), -1);
    StateMachine<EnemySoldier>::Enter* enter8 = mStateMachine.mEnter;
    f32 x65 = data_0069A730;
    f32 x66 = data_0069A734;
    f32 x67 = data_0069A738;
    f32 x68 = data_0069A73C;
    f32 x69 = data_0069A740;
    field<f32>(enter8, 0x38) = data_0069A72C;
    field<f32>(enter8, 0x3C) = x65;
    StateMachine<EnemySoldier>::Execute* execute8 = mStateMachine.mExecute;
    field<f32>(execute8, 0x38) = x66;
    field<f32>(execute8, 0x3C) = x67;
    StateMachine<EnemySoldier>::Exit* exit8 = mStateMachine.mExit;
    field<f32>(exit8, 0x38) = x68;
    field<f32>(exit8, 0x3C) = x69;
    sead::BufferedSafeString* bufferedSafeString8 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 8) bufferedSafeString8 = (sead::BufferedSafeString*)((u8*)bufferedSafeString8 + 0x120);
    copyText(bufferedSafeString8, sead::SafeString("cBaseState_AppearAfter"), -1);
    s32 v55 = data_0069A750;
    StateMachine<EnemySoldier>::Enter* enter9 = mStateMachine.mEnter;
    s32 v56 = data_0069A748;
    s32 v57 = data_0069A74C;
    s32 v58 = data_0069A754;
    s32 v59 = data_0069A758;
    field<s32>(enter9, 0x40) = data_0069A744;
    field<s32>(enter9, 0x44) = v56;
    StateMachine<EnemySoldier>::Execute* execute9 = mStateMachine.mExecute;
    field<s32>(execute9, 0x40) = v57;
    field<s32>(execute9, 0x44) = v55;
    StateMachine<EnemySoldier>::Exit* exit9 = mStateMachine.mExit;
    field<s32>(exit9, 0x40) = v58;
    field<s32>(exit9, 0x44) = v59;
    setLaunchAnim(0xA, -1);
    mStunAnim = 0xB;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    mOwnUpdateModel = &mUpdateModelDelegate;
}
