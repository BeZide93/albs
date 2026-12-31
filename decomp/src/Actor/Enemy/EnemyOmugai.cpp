#include "Actor/Enemy/EnemyOmugai.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "Types.hpp"

s64 func_00658604(void*, s32);
extern s32 data_00698480;
extern s32 data_00698484;

void EnemyOmugai::init()
{
    sead::Vector3f shellPosition;
    f32 x;
    EnemyBase::init();
    s16 args = mArgs[1];
    if (args == 1 || args == 2) {
        f32 y = mPosition.y;
        f32 z = mPosition.z;
        f32 shellPosition2 = mPosition.x;
        shellPosition.y = y;
        shellPosition.z = z;
        shellPosition.x = (u16)mArgs[1] == 1 ? shellPosition2 + 3.0f : shellPosition2 - 3.0f;
        shellPosition.y = y + 0.1f;
        mShellId = ObjOmugaiShell::spawn(&shellPosition, this);
    } else {
        s32 shellId = ObjOmugaiShell::spawn(&mPosition, this);
        mShellId = shellId;
        Actor* actor = sActorMgr->mTable.findById(shellId);
        if (actor) {
            s32 shellJoint = mShellJoint;
            ((ObjOmugaiShell*)actor)->attachTo(&mModel->mSkeletonState->mMatrices[shellJoint], &mPosition, &mAngle);
        }
    }
}

void EnemyOmugai::executeHooked()
{

}

void EnemyOmugai::executeWalkEd()
{
    if (isAnimEnd()) {
        if (!turnToShell(true)) {
            mStateMachine.change(cState_WalkSt);
            playAnim(2, 0, 0);
            return;
        }
        mStateMachine.change(cState_FlyUp);
    }
}

void EnemyOmugai::executeWalkSt()
{
    s32 nextState;
    chaseRate(&mAngle, mTargetAngle, 0x2D82D82, 0x7FFFFFFF, 0.1f);
    setVelocity(mAngle, 0.05f);
    if (isAnimEnd()) {
        if (tryFall(0, NULL, false, 0)) {
            nextState = 0xB;
        } else {
            nextState = 9;
        }
        mStateMachine.change(nextState);
    }
}

void EnemyOmugai::postCalc(s32 result)
{
    if (result == 0 && sEventMgr->mCurrent != NULL) {
        if (mHasShell) {
            placeOnGround(1.0f);
            updateModel(NULL, false);
            ObjOmugaiShell* shell = (ObjOmugaiShell*)sActorMgr->mTable.findById(mShellId);
            if (shell != NULL) shell->attachTo(&mModel->mSkeletonState->mMatrices[mShellJoint], &mPosition, &mAngle);
        } else if (tryFall(false, NULL, false, false)) {
            mFlags |= 2;
            mStateMachine.change(cState_Reaction);
        }
    }
    EnemyBase::postCalc(result);
}

void EnemyOmugai::executeFlyHide()
{
    if (isAnimEnd()) playAnim(6, -1, 0);
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_FlyHideEd);
    setKnockBackAnim(5, 0, 0x7FFF);
}

void EnemyOmugai::executeFlyWait()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_FlyWalk);
}

void EnemyOmugai::executeFlyWalk()
{
    HitQuery query;
    s64 q1;
    s64 q2;
    chaseRate(&mAngle, mTargetAngle, 0x2D82D82, 0x7FFFFFFF, 0.1f);
    u32 time = mTimer.mTime;
    u32 duration = mTimer.mDuration;
    if (time < duration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        q1 = func_00658604(&mStateMachine, 0);
        duration = (s32)(q1 >> 32);
    }
    if (isOnWall()) {
        mHitWall = true;
        q2 = func_00658604(&mStateMachine, 0);
        duration = (s32)(q2 >> 32);
    }
    query.mCorrection = NULL;
    query.mContactDelegate = NULL;
    query.mFilterDelegate = NULL;
    query.mCodeMask = 0xFF;
    query.mOwnerId = 0;
    query.mRoom = -1;
    query.mHitAttr = NULL;
    query.mShape = NULL;
    query.unk20 = 0;
    query.mOwnerId = mId;
    query.mShape = mAttackShape;
    if (sCollisionMgr->checkHitInRoom(&query, 4)) mStateMachine.change(cState_FlyWait);
}

void EnemyOmugai::enterDie()
{
    die(-1);
    Actor* shell = sActorMgr->mTable.findById(mShellId);
    if (shell) ((ObjOmugaiShell*)shell)->onOwnerDie();
    mHasShell = false;
}

// Puts it on the ground, or a little above the water, within the range up and down.
void EnemyOmugai::placeOnGround(f32 range)
{
    sead::Vector3f from;
    s32 to[3];
    s32 query[11];
    sead::Vector3f correction;
    f32 x;
    from = mPosition;
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    s32 isOnGround = 0;
    field<s32>(to, 0x0) = bits(mPosition.x);
    field<s32>(to, 0x4) = y;
    field<s32>(to, 0x8) = z;
    from.y += range;
    field<f32>(to, 0x4) = flt(y) - range;
    correction = *&sead::Vector3f::zero;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x20) = (s32)&from;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x1C) = (s32)to;
    field<s32>(query, 0x14) = 3;
    field<s32>(query, 0x0) = (s32)&correction;
    if (sCollisionMgr->checkLine((SweepQuery*)query, 0xFF)) {
        isOnGround = 1;
        mPosition.y = field<f32>(to, 0x4) + correction.y + 0.01f;
    }
    field<s32>(query, 0x14) = 128;
    correction.x = 0.0f;
    correction.y = 0.0f;
    correction.z = 0.0f;
    if (sCollisionMgr->checkLine((SweepQuery*)query, 0xFF)) {
        f32 waterHeight = field<f32>(to, 0x4) + correction.y + 0.5f;
        if (isOnGround == 0 || waterHeight > mPosition.y) mPosition.y = waterHeight;
    }
}

// Looks for its shell, or the player if there is none. True if it was near enough to put the shell on.
bool EnemyOmugai::turnToShell(bool takesShell)
{
    s32 v2;
    Actor* shell = sActorMgr->mTable.findById(mShellId);
    if (!shell) {
        mTargetAngle = getAngleToPlayer();
        return false;
    }
    if (takesShell) {
        f32 deltaX = shell->mPosition.x - mPosition.x;
        f32 deltaZ = shell->mPosition.z - mPosition.z;
        if (deltaX * deltaX + deltaZ * deltaZ < 2.25f && ((ObjOmugaiShell*)shell)->startBinding()) {
            v2 = 1;
            return v2;
        }
    }
    mTargetAngle = getAngleTo(&mPosition, &shell->mPosition, mAngle);
    v2 = 0;
    return v2;
}

void EnemyOmugai::enterFlyHideEd()
{
    playAnim(7, -1, 0);
    playSE(sead::SafeString("SE_Omugai_APPEAR"), NULL);
}

EnemyReactionKind EnemyOmugai::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s8 kind = damage->mKind;
    if ((kind == 9 && (mHasShell || mHookShotWaitTimer.mTime < mHookShotWaitTimer.mDuration)) || reaction == cRT_AttackBack) return cRT_None;
    if (kind == 5) {
        if (mHasShell == 1) return cRT_ZeroKnockBack;
    } else {
        if (kind != 0xE) {
            if (kind == 0xB) {
                if (mHasShell != 1) goto L30;
                s8 state = mStateMachine.mState;
                if (state != 2 && state != 0xB) return cRT_ZeroKnockBack;
            } else {
                if (kind != 1) {
                    if (mHasShell != 1 || ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3 && reaction != cRT_SandRodFaint && reaction != cRT_DalianFaint)) goto L30;
                    return cRT_ZeroKnockBack;
                }
                s8 state2 = mStateMachine.mState;
                if (state2 != 2 && state2 != 0xB) return cRT_ZeroKnockBack;
            }
            mTimer.mDuration = 0x3C;
            mTimer.mRate = 0.016666668f;
            mTimer.mTime = 0;
            return cRT_None;
        }
        if (mHasShell == 1) {
            playReflectSound(kind, 0);
            return cRT_ZeroKnockBack;
        }
    }
L30:;
    mStatus |= 128;
    return reaction;
}

void EnemyOmugai::calc()
{
    u32 time = mHookShotWaitTimer.mTime;
    if (time < mHookShotWaitTimer.mDuration) mHookShotWaitTimer.mTime = (s32)time + 1;
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 0xB && state != 0xC && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        s8 state2 = mStateMachine.mState;
        if (state2 == 0 || state2 == 1 || state2 == 2 || state2 == 3 || state2 == 4) {
            mVelocity.y = 0.0f;
        } else {
            applyGravity(&mVelocity.y, true, getGravity());
            stopFall(&mVelocity.y);
        }
        move();
        updateCollision();
        updateModel(NULL, 0);
        if (mHasShell) {
            Actor* shell = sActorMgr->mTable.findById(mShellId);
            if (shell) {
                s32 shellJoint = mShellJoint;
                ((ObjOmugaiShell*)shell)->attachTo(&mModel->mSkeletonState->mMatrices[shellJoint], &mPosition, &mAngle);
            }
        }
    }
}

void EnemyOmugai::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyOmugai::executeWait()
{
    chaseRate(&mAngle, mTargetAngle, 0x2D82D82, 0x7FFFFFFF, 0.1f);
    Actor* shell = sActorMgr->mTable.findById(mShellId);
    if (!shell || ((ObjOmugaiShell*)shell)->hasLanded()) {
        if (!turnToShell(true)) {
            mStateMachine.change(cState_WalkSt);
            playAnim(2, -1, 0);
            return;
        }
        mStateMachine.change(cState_FlyUp);
    }
}

EnemyOmugai::EnemyOmugai(ActorParam* param)
    : EnemyBase(param, &sEnemyOmugaiParam)
{
    mStateMachine.mOwner = NULL;
    s32 v = data_00698480;
    mOwnHitDelegate.mFunction[1] = data_00698484;
    mOwnHitDelegate.mFunction[0] = v;
    mOwnHitDelegate.mOwner = this;
    mShellHitAttr = NULL;
    mBareHitAttr = NULL;
    mShellId = 0;
    mCaughtHookShotId = 0;
    mShellJoint = 0xFFFF;
    mTargetAngle = 0;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mHookShotWaitTimer.mTime = 0;
    mHookShotWaitTimer.mDuration = 0;
    mHookShotWaitTimer.mRate = 1.0f;
    mHasShell = false;
    mHitWall = false;
    mShellHitAttr = mHitAttr;
    HitAttr* hitAttr = getHitAttr(1);
    mHitCallback = (EnemyBaseDelegate*)&mOwnHitDelegate;
    mBareHitAttr = hitAttr;
    createAnim(16);
    for (s32 i = 0; i < 16; i++) {
        addAnim(i, sEnemyOmugaiAnimNames[i]);
    }
    startAnim();
    mShellJoint = mModel->findJoint("shell_root");
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xD;
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(cState_FlyWait, "cState_FlyWait", &EnemyOmugai::enterFlyWait, &EnemyOmugai::executeFlyWait, NULL);
    mStateMachine.registerState(cState_FlyWalk, "cState_FlyWalk", &EnemyOmugai::enterFlyWalk, &EnemyOmugai::executeFlyWalk, NULL);
    mStateMachine.registerState(cState_FlyHide, "cState_FlyHide", &EnemyOmugai::enterFlyHide, &EnemyOmugai::executeFlyHide, &EnemyOmugai::exitFlyHide);
    mStateMachine.registerState(cState_FlyHideEd, "cState_FlyHideEd", &EnemyOmugai::enterFlyHideEd, &EnemyOmugai::executeFlyHideEd, NULL);
    mStateMachine.registerState(cState_FlyUp, "cState_FlyUp", &EnemyOmugai::enterFlyUp, &EnemyOmugai::executeFlyUp, NULL);
    mStateMachine.registerState(cState_Hooked, "cState_Hooked", &EnemyOmugai::enterHooked, &EnemyOmugai::executeHooked, &EnemyOmugai::exitHooked);
    mStateMachine.registerState(cState_Carry, "cState_Carry", &EnemyOmugai::enterCarry, &EnemyOmugai::executeCarry, &EnemyOmugai::exitCarry);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyOmugai::enterWait, &EnemyOmugai::executeWait, NULL);
    mStateMachine.registerState(cState_WalkSt, "cState_WalkSt", &EnemyOmugai::enterWalkSt, &EnemyOmugai::executeWalkSt, &EnemyOmugai::exitWalkSt);
    mStateMachine.registerState(cState_WalkEd, "cState_WalkEd", &EnemyOmugai::enterWalkEd, &EnemyOmugai::executeWalkEd, NULL);
    mStateMachine.registerState(cState_Ready, "cState_Ready", &EnemyOmugai::enterReady, &EnemyOmugai::executeReady, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyOmugai::enterReaction, &EnemyOmugai::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyOmugai::enterDie, &EnemyOmugai::executeDie, NULL);
    s16 args = mArgs[1];
    if (args == 1 || args == 2) {
        mStateMachine.change(cState_Ready);
    } else {
        mStateMachine.change(cState_FlyWait);
        placeOnGround(10.0f);
    }
    updateModel(NULL, 0);
    setAnimBlend(8);
    setDieKnockBack(9, 0xA, -1, 0.2f, 0.02f, 0x1E, false, 0x7FFF);
    mEnemyFlags = (mEnemyFlags | 0x8000) & ~0x4000000;
    setLaunchAnim(0xD, -1);
    setFallAnim(0xD);
    mStunAnim = 0xE;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
}

EnemyOmugai::~EnemyOmugai()
{

}

bool ObjOmugaiShell::startBinding()
{
    s32 v;
    if ((u8)mStateMachine.mState != cState_Wait) {
        v = 0;
    } else {
        mStateMachine.change(cState_Binding);
        v = 1;
    }
    return v;
}

void ObjOmugaiShell::onOwnerDie()
{
    mIsOwnerDead = true;
    if ((u8)mStateMachine.mState != cState_Binding) return;
    mStateMachine.change(cState_Purple);
}

// Gives back the id of the shell, or 0.
s32 ObjOmugaiShell::spawn(sead::Vector3f* position, EnemyOmugai* owner)
{
    s32 param[178];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjOmugaiShell);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mScale.z = 0.95f;
    ((ActorParam*)param)->mScale.y = 0.95f;
    ((ActorParam*)param)->mScale.x = 0.95f;
    s16 args = owner->mArgs[0];
    ((ActorParam*)param)->mArgs[0] = args;
    ((ActorParam*)param)->mArgs[1] = (u16)owner->mArgs[1];
    if (args == 1) field<s32>(((ActorParam*)param), 0x2C0) |= 1;
    ((ActorParam*)param)->mParentId = owner->mId;
    ActorBase* id = sActorMgr->spawn(((ActorParam*)param), 0);
    ActorBase* shell = id;
    if (shell) id = (ActorBase*)id->mId;
    if (!shell) id = NULL;
    return (s32)id;
}

void ObjOmugaiShell::attachTo(sead::Matrix34f* joint, sead::Vector3f* position, s32* angle)
{
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, joint);
    mPosition.x = position->x;
    mPosition.y = position->y;
    mPosition.z = position->z;
    mAngle = *angle;
}

bool EnemyBase::tryFall(s32 struggles, sead::Vector3f* position, bool a3, s32 checksAround)
{
    return mReaction->tryFall(struggles, position, a3, checksAround);
}
