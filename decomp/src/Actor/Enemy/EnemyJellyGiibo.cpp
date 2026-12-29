#include "Actor/Enemy/EnemyJellyGiiboParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyGiibo.hpp"
#include "Actor/Enemy/EnemyJellyGiibo.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

extern u8 data_006971DC[];
extern u8 data_006971E4[];

// The jelly was frozen while the nucleus was inside.
void EnemyGiibo::freezeWithJelly()
{
    setIceColor();
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

// The jelly always looks to the camera.
void EnemyJellyGiibo::postCalc(s32 result)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f* vector3f = sCameraMgr->getPosition();
    vector2.setSub(*vector3f, *sCameraMgr->getAt());
    vector = vector2;
    approach(&mAngle, angleOf(vector), 0.4f);
    EnemyBase::postCalc(result);
}

void EnemyJellyGiibo::enterDie()
{
    if (!mIsNucleusFrozen) return;
    Actor* actor = sActorMgr->mTable.findById(mNucleusId);
    if (actor) {
        EnemyGiibo* enemyGiibo = sead::DynamicCast<EnemyGiibo>(actor);
        if (enemyGiibo) enemyGiibo->dieWithJelly();
    }
}

void EnemyJellyGiibo::enterMove()
{
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 height = playerPosition->y - mPosition.y;
    if (!(height > 0.0f)) height = -height;
    if (height < 0.5f) {
        sead::Vector3f toPlayer;
        toPlayer.setSub(*playerPosition, mPosition);
        mTargetAngle = angleOf(toPlayer);
    } else {
        mTargetAngle = sPadMgr->mRandom.getU32();
    }
    mMoveAngle = mTargetAngle;
    setVelocity(mMoveAngle, 0.03f);
    mMoveFrames = sPadMgr->mRandom.getU32(60) + 120;
}

void EnemyJellyGiibo::enterWait()
{
    f32 x;
    changeAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 v3 = (s32)sPadMgr->mRandom.getU32(0x1E) + 0x5A;
    mWaitTimer.mDuration = v3;
    if (v3 == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)v3;
    }
    mWaitTimer.mTime = 0;
}

void EnemyJellyGiibo::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    mStateMachine.change(mLife <= 0 ? 3 : 0);
}

f32 EnemyJellyGiibo::getDamageRate(HitInfo* hit)
{
    f32 x5;
    HitKind kind = hit->mKind;
    if (!isFrozen()) {
        if (kind == cHitKind_Ice) {
            if (hasNucleus(false)) goto L24;
        } else if (kind != cHitKind_Object && kind != cHitKind_Sword && kind != cHitKind_SwordBeam && kind != cHitKind_Arrow && kind != cHitKind_Hammer && kind != cHitKind_HookShot && kind != cHitKind_Boomerang && kind != cHitKind_Lantern && kind != cHitKind_Net && kind != cHitKind_Bomb) {
            goto L24;
        }
        return 0.0f;
    }
    if (kind == cHitKind_Hammer) {
        x5 = 100.0f;
        return x5;
    }
L24:;
    x5 = 1.0f;
    return x5;
}

void EnemyJellyGiibo::enterReaction()
{

}

bool EnemyJellyGiibo::filterPush(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_EnemyGiibo) return false;
    }
    return EnemyBase::filterPush(contact);
}

void EnemyJellyGiibo::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction != cRT_None) {
        if (damage->mDamage == 0) return;
        reaction = cRT_SandPillarLiftUp;
    }
    mWasHurt = reaction;
}

EnemyReactionKind EnemyJellyGiibo::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s8 kind = damage->mKind;
    if (!isFrozen()) {
        if (kind == 0 || kind == 5 || kind == 6 || kind == 7 || kind == 8 || kind == 9 || kind == 0xA || kind == 0xD || kind == 0xE || kind == 0xF) goto L2D;
        s8 kind2 = damage->mKind;
        if (kind2 == 3) {
            if (damage->mElement == 2) goto L2D;
        } else if (kind2 == 0xB || kind2 == 9 || kind2 == 0xA) {
            goto L2D;
        }
    }
    if (reaction != cRT_AttackBack) {
        if (kind != 2) {
            setKnockBackAnim(4, 0, 1 * 0x7FFF);
            return cRT_ZeroKnockBack;
        }
        mIceReaction = 5;
        setFreezeFrames(-1, -1);
        if (hasNucleus(false)) {
            Actor* actor = sActorMgr->mTable.findById(mNucleusId);
            if (actor) {
                EnemyGiibo* enemyGiibo = sead::DynamicCast<EnemyGiibo>(actor);
                if (enemyGiibo) enemyGiibo->freezeWithJelly();
            }
            mIsNucleusFrozen = true;
        }
        return cRT_IceFreeze;
    }
L2D:;
    setKnockBackAnim(3, 0, 1 * 0x7FFF);
    if (kind == 5) {
        sPlayerMgr->startSwordRecoil(&mPosition, false, 0.3f);
    } else if (kind == 8) {
        sPlayerMgr->startHammerRecoil(&mPosition, 0.3f);
    }
    return cRT_ZeroKnockBack;
}

void EnemyJellyGiibo::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 3 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    if (!mIsUnited) {
        if (hasNucleus(false) && !mHadNucleus) {
            mIsUnited = true;
            playAnim(2, -1, 0);
        }
    } else if ((u8)mStateMachine.mState == cState_Move && mHadNucleus) {
        mIsUnited = false;
        playAnim(1, -1, 0);
    }
    if (isAnimEnd()) {
        s32 anim = getAnim();
        if (anim == 1 || anim == 2) changeAnim(0, -1, 0);
    }
    mHadNucleus = hasNucleus(false);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyJellyGiibo::executeDie()
{
    s32 anim = getAnim();
    if (!mIsNucleusFrozen && anim == 7) {
        f32 x = getAnimFrame();
        if (x != getAnimFrameMax()) goto L17;
    }
    die(-1);
    mEnemyFlags |= 0x1000;
L17:;
    if (mIsNucleusFrozen) {
        Actor* actor = sActorMgr->mTable.findById(mNucleusId);
        if (actor) {
            EnemyGiibo* enemyGiibo = sead::DynamicCast<EnemyGiibo>(actor);
            if (enemyGiibo) enemyGiibo->dieWithJelly();
        }
    }
}

bool EnemyJellyGiibo::onCollide(ContactInfo* contact)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if ((lsl(1, contact->mAttribute & 0x1F) & 0x78) != 0) {
        f32 x = mVelocity.x * contact->mNormal.x + mVelocity.y * contact->mNormal.y + mVelocity.z * contact->mNormal.z;
        vector.setMul(contact->mNormal, 2.0f);
        vector2 = vector;
        vector5.setMul(vector2, x);
        vector3 = vector5;
        vector4.setSub(mVelocity, vector3);
        mMoveAngle = angleOf(vector4);
        mVelocity = vector4;
    }
    return EnemyBase::onCollide(contact);
}

void EnemyJellyGiibo::executeMove()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    f32 height;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 heightDiff = playerPosition->y - mPosition.y;
    if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
    if (heightDiff < 0.5f) {
        vector.setSub(*playerPosition, mPosition);
        toPlayer = vector;
        s32 v = angleOf(toPlayer);
        mTargetAngle = v;
        chase(&mMoveAngle, v, sEnemyJellyGiiboTurnStep);
        setVelocity(mMoveAngle, 0.03f);
    }
    f32 targetHeight = mStartPosition.y;
    f32 y2 = mPosition.y;
    if (!(y2 < targetHeight)) {
        if (!(y2 > targetHeight)) goto L3D;
        height = y2 - 0.02f;
        if (!(height <= targetHeight) && !(height > y2)) goto L3C;
    } else {
        height = y2 + 0.02f;
        if (!(targetHeight <= height) && !(y2 > height)) goto L3C;
    }
    mPosition.y = targetHeight;
    goto L3D;
L3C:;
    mPosition.y = height;
L3D:;
    if ((s32)mStateMachine.mTimer > mMoveFrames) mStateMachine.change(cState_Wait);
}

void EnemyJellyGiibo::executeWait()
{
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if (actor) {
        EnemyGiibo* enemyGiibo = sead::DynamicCast<EnemyGiibo>(actor);
        if (enemyGiibo && (u8)enemyGiibo->mStateMachine.mState == cState_Move) return;
    }
    if (hasNucleus(false)) {
        u32 time = mWaitTimer.mTime;
        if (mWaitTimer.mDuration > time) {
            mWaitTimer.mTime = (s32)time + 1;
        } else {
            mStateMachine.change(cState_Move);
        }
    }
}

EnemyJellyGiibo::EnemyJellyGiibo(ActorParam* param)
    : EnemyBase(param, &sEnemyJellyGiiboParam)
{
    mStateMachine.mOwner = NULL;
    mNucleusId = param->mParentId;
    mWaitTimer.mDuration = 0xFFFF;
    mWaitTimer.mRate = 0.000015259022f;
    mWaitTimer.mTime = 0;
    mTargetAngle = 0;
    mMoveAngle = 0;
    mMoveFrames = 0;
    mWasHurt = false;
    mIsUnited = true;
    mHadNucleus = true;
    mIsNucleusFrozen = false;
    copy<2>((void*)mOwnPushFilterDelegate.mFunction, (void*)data_006971DC);
    mOwnPushFilterDelegate.mOwner = this;
    copy<2>((void*)mOwnCollisionDelegate.mFunction, (void*)data_006971E4);
    mOwnCollisionDelegate.mOwner = this;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    mPushFilter = (EnemyBaseDelegate*)&mOwnPushFilterDelegate;
    createAnim(8);
    for (s32 i = 0; i < 8; i++) {
        addAnim(i, sEnemyJellyGiiboAnimNames[i]);
    }
    startAnim();
    mModelOffset.y = 1.5f;
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyJellyGiibo::enterWait, &EnemyJellyGiibo::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyJellyGiibo::enterMove, &EnemyJellyGiibo::executeMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyJellyGiibo::enterReaction, &EnemyJellyGiibo::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyJellyGiibo::enterDie, &EnemyJellyGiibo::executeDie, NULL);
    mStateMachine.change(cState_Wait);
    mEnemyFlags |= 0x8000;
    setLaunchAnim(5, -1);
    mStunAnim = 6;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setKnockBackAnim(4, 0, (u32)-1 >> 0x11);
    setDieKnockBack(7, -1, 0, -1.0f, -1.0f, -1, false, (u32)-1 >> 0x11);
    setMoveKind(1);
}

EnemyJellyGiibo::~EnemyJellyGiibo()
{

}

bool EnemyJellyGiibo::hasNucleus(bool checksHeight)
{
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if (actor) {
        EnemyGiibo* enemyGiibo = sead::DynamicCast<EnemyGiibo>(actor);
        if (enemyGiibo) return enemyGiibo->isInJelly(checksHeight);
    }
    return false;
}

void EnemyJellyGiibo::getNucleusPosition(sead::Vector3f* position)
{
    f32 x;
    s32 v = mModel->findJoint("Giibo_nucleus");
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[v];
    position->x = matrix34f->m[0][3];
    position->y = matrix34f->m[1][3];
    position->z = matrix34f->m[2][3];
}
