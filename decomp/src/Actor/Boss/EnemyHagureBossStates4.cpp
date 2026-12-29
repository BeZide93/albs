#include "Actor/Boss/EnemyHagureBossStates4.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Actor/Boss/EnemyHagureHead.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

bool EnemyHagureBoss::onSwordHit(ContactInfo* contact)
{
    bool isHit = mHit->add(mSwordHitAttr, contact);
    if (isHit) {
        sPlayerMgr->startSwordRecoil(&mHit->mPosition, false, 0.5f);
        if (canBlock()) {
            mHasBlocked = true;
            mStep = 0;
            mStateMachine.change(cState_BackStep);
        }
        isHit = true;
    }
    return isHit;
}

void EnemyHagureBoss::enterDosunWait()
{
    mVelocity.y = 0.0f;
    mStateFlag = false;
    mStep = 0;
    mStateTimer.mDuration = 0x64;
    mStateTimer.mRate = 0.01f;
    mStateTimer.mTime = 0;
    disableContacts();
    endAttack();
    mEnemyFlags &= ~1;
}

void EnemyHagureBoss::executeOffShieldDemo()
{
    sead::Vector3f toPlayer2;
    s32 param[177];
    sead::Matrix34f wristMatrix;
    sead::Vector3f toPlayer;
    f32 x;
    updateAlpha(true);
    if (mStep < 2) {
        mCameraTarget.setAdd(mPosition, sEnemyHagureBossOffShieldCameraOffset);
        mEvent.update();
    }
    toPlayer = *&sead::Vector3f::zero;
    u8 step = mStep;
    if (step == 0) {
        toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
        if (chaseRate(&mAngle, angleOf(toPlayer2), 0xB60B60, sEnemyHagureBossDemoTurnMaxStep, 1.0f)) {
            sead::Vector3f* at = sCameraMgr->getAt();
            f32 fromCameraX = mPosition.x - at->x;
            f32 fromCameraZ = mPosition.z - at->z;
            if (fromCameraX * fromCameraX + fromCameraZ * fromCameraZ <= 25.0f) {
                u32 time = mStateTimer.mTime;
                if (time < mStateTimer.mDuration) {
                    mStateTimer.mTime = (s32)time + 1;
                } else {
                    changeAnim(0x11, -1, 0);
                    mStep++;
                }
            }
        }
    } else {
        if (step == 1) {
            if (isAnimFrame(120.0f)) {
                s32 leftWristJoint = mLeftWristJoint;
                nn::math::MTX34Copy(&wristMatrix, &mModel->mSkeletonState->mMatrices[leftWristJoint]);
                ((ActorParam*)param)->mAngleY = 0;
                ((ActorParam*)param)->mAngleZ = 0;
                ((ActorParam*)param)->mAngleX = 0;
                ((ActorParam*)param)->mPlacementType = 0;
                ((ActorParam*)param)->mParentId = 0;
                field<s32>(((ActorParam*)param), 0x2C0) = 0;
                ((ActorParam*)param)->reset();
                ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemyHagureShield);
                ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
                ((ActorParam*)param)->mPosition.x = wristMatrix.m[0][3];
                ((ActorParam*)param)->mPosition.y = wristMatrix.m[1][3];
                ((ActorParam*)param)->mPosition.z = wristMatrix.m[2][3];
                ((ActorParam*)param)->mAngleY = mAngle;
                ((ActorParam*)param)->mParentId = mId;
                ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
                if (actorBase) copyMatrix((sead::Matrix34f*)((u8*)actorBase + 0x8EC), &wristMatrix);
                mHasLostShield = true;
                Shadow* shieldShadow = mShieldShadow;
                shieldShadow->mScale.x = 0.001f;
                shieldShadow->mScale.y = 0.001f;
                shieldShadow->mScale.z = 0.001f;
                shieldShadow->updateScale2();
                mParts.removeModel(mShieldModel);
                mShieldModel->setVisible(false);
                mShieldShadow->setVisible(false);
                mShieldBody->mIsEnabled = false;
            }
            mEvent.setActorsActive(cActorId_EnemyHagureShield);
            if (!isAnimEnd()) return;
            mStep++;
        } else if (step != 2) {
            return;
        }
        mEvent.end();
        if (mEvent.update()) {
            mEvent.clearActorsActive(cActorId_EnemyHagureShield);
            mStateMachine.change(cState_Move);
        }
    }
}

bool EnemyHagureBoss::onBodyHit(ContactInfo* contact)
{
    mBodyShape->mAttribute = 0xA0;
    if (bits(mAlpha) == 0x3F800000) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr) {
            HitKind hitKind = otherAttr->mHitKind;
            if (hitKind == cHitKind_Boomerang || hitKind == cHitKind_HookShot || (mPhase < 3 && hitKind == cHitKind_SwordBeam)) return filterHit(contact);
            if (canBlock()) {
                mBodyShape->mAttribute = 0x247;
                mHasBlocked = true;
                mStep = 0;
                mStateMachine.change(cState_BackStep);
                return false;
            }
        }
        mBodyShape->mAttribute = 0;
    } else if (mPhase < 3) {
        mBodyShape->mAttribute = 0x247;
        mAlpha = mTargetAlpha;
        return false;
    }
    return filterHit(contact);
}

void EnemyHagureBoss::onShieldTouch(s32* actorId)
{

}

bool EnemyHagureBoss::onShieldHit(ContactInfo* contact)
{
    mArmShakeAmplitude = 0.2f;
    if (!mHasLostShield && mHit->add(mSwordHitAttr, contact)) {
        s8 state = mStateMachine.mState;
        if (state != 16 && state != 0x11) {
            sPlayerMgr->startSwordRecoil(&mHit->mPosition, false, 0.5f);
            if (canBlock()) {
                mHasBlocked = true;
                mStep = 0;
                mStateMachine.change(cState_BackStep);
            }
            return true;
        }
    }
    return false;
}

void EnemyHagureBoss::executeSeparationDemo()
{
    sead::Vector3f toPlayer2;
    sead::Vector3f toPlayer;
    s32 parentId;
    f32 x;
    updateAlpha(true);
    if (mStep < 2) {
        mCameraTarget.setAdd(mPosition, sEnemyHagureBossSeparationCameraOffset);
        mEvent.update();
    }
    toPlayer = *&sead::Vector3f::zero;
    u8 step = mStep;
    if (step == 0) {
        toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
        if (!chaseRate(&mAngle, angleOf(toPlayer2), 0xB60B60, sEnemyHagureBossDemoTurnMaxStep, 1.0f)) return;
        sead::Vector3f* at = sCameraMgr->getAt();
        f32 fromCameraX = mPosition.x - at->x;
        f32 fromCameraZ = mPosition.z - at->z;
        if (fromCameraX * fromCameraX + fromCameraZ * fromCameraZ > 25.0f) return;
        u32 time = mStateTimer.mTime;
        if (time < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time + 1;
            return;
        }
        changeAnim(0x12, -1, 0);
    } else {
        if (step != 1) {
            if (step != 2) return;
            mEvent.end();
            if (!mEvent.update()) return;
            mEvent.clearActorsActive(cActorId_EnemyHagureHead);
            mStateMachine.change(cState_Attack5);
            return;
        }
        if (isAnimFrame(48.0f)) {
            parentId = mId;
            spawnHagureHead(&mHeadPosition, mAngle, &parentId);
        }
        mEvent.setActorsActive(cActorId_EnemyHagureHead);
        if (!isAnimEnd()) return;
    }
    mStep++;
    return;
}

void EnemyHagureBoss::enterReactionWait()
{
    changeAnim(0x1B, -1, 0);
}

void EnemyHagureBoss::enterOffShieldDemo()
{
    mStep = 0;
    startState(false);
    mCameraTarget.setAdd(mPosition, sEnemyHagureBossOffShieldCameraOffset);
    mEvent.mCameraMode = cBossCameraMode_Target;
    mEvent.mCameraTarget = &mCameraTarget;
    mEvent.start(-1, -1, false);
    mStateTimer.mDuration = 0x1E;
    mStateTimer.mRate = 0.033333335f;
    mStateTimer.mTime = 0;
}

void EnemyHagureBoss::enterSeparationDemo()
{
    mStep = 0;
    startState(false);
    enableContacts();
    mCameraTarget.setAdd(mPosition, sEnemyHagureBossSeparationCameraOffset);
    mEvent.mCameraMode = cBossCameraMode_Target;
    mEvent.mCameraTarget = &mCameraTarget;
    mEvent.start(-1, -1, false);
    mStateTimer.mDuration = 0x1E;
    mStateTimer.mRate = 0.033333335f;
    mStateTimer.mTime = 0;
}
