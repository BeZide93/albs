#include "Actor/Boss/EnemyHagureHead.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjLynelFire.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

extern s32 sEnemyHagureTypeInfo;

bool EnemyHagureHead::preCalc()
{
    return Actor::preCalc();
}

void EnemyHagureHead::executeReturn()
{
    sead::Vector3f target2;
    sead::Vector3f target;
    f32 x;
    f32 speed;
    f32 slowedSpeed;
    f32 newSpeed;
    f32 y;
    updateMaterialAnim(0);
    if (getBoss()) {
        if (getBoss()) {
            EnemyHagureBoss* boss11 = getBoss();
            if (boss11->mHasExploded) goto L15;
        }
        target = mPosition;
        mMoveAngle = mAngle;
        if (getBoss()) {
            target2.setSub(getBoss()->mHeadPosition, mPosition);
            mMoveAngle = angleOf(target2);
            EnemyHagureBoss* boss27 = getBoss();
            f32 x12 = boss27->mHeadPosition.x;
            y = boss27->mHeadPosition.y;
            target.z = boss27->mHeadPosition.z;
            target.x = x12;
            target.y = y;
            f32 x13 = y + 1.0f;
            target.y = x13;
            f32 y2 = mPosition.y;
            mPosition.y = y2 + (x13 - y2) * 0.3f;
        }
        mMoveAngle = mCurveAngle + mMoveAngle;
        mAngle -= sEnemyHagureHeadSpinStep;
        approachIn(&mCurveAngle, 0, 0x28);
        if (mStep == 0) {
            f32 diffX = target.x - mPosition.x;
            f32 diffZ = target.z - mPosition.z;
            if (diffX * diffX + diffZ * diffZ >= 0.010000001f) {
                if (isSphereInView(sWorldRenderer, &mPosition, 1.0f)) {
                    newSpeed = 0.05f;
                } else {
                    newSpeed = 0.2f;
                }
                mSpeed = newSpeed;
                goto L7D;
            }
        }
        speed = mSpeed;
        slowedSpeed = speed + -speed * 0.3f;
        mSpeed = slowedSpeed;
        mStep = 1;
        if (slowedSpeed < 0.01f) mPosition = target;
    L7D:;
        f32 y3 = mVelocity.y;
        setVelocity(mMoveAngle, mSpeed);
        mVelocity.y = y3;
        mPosition.setAdd(mPosition, mVelocity);
        return;
    }
L15:;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~3;
    mModelScale.x = 0.1f;
    mModelScale.y = 0.1f;
    mModelScale.z = 0.1f;
    mIsDead = true;
}

void EnemyHagureHead::enterMove()
{
    mStep = 0;
    mSpeed = 0.1f;
    mHoverHeight = mPosition.y + 1.0f;
    mVelocity.y = 0.8f;
    mFireTimer.mDuration = 0x64;
    mFireTimer.mRate = 0.01f;
    mFireTimer.mTime = 0;
    s32 angle = mAngle;
    mMoveAngle = angle;
    mCurveAngle = angle;
}

void EnemyHagureHead::enterReturn()
{
    mCurveAngle = 0x40000000;
    changeAnim(1, -1, 0);
    mStep = 0;
    setMaterialAnimSpeed(1.0f);
    updateMaterialAnim(0);
}

void spawnHagureHead(sead::Vector3f* position, s32 angle, s32* parentId)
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
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemyHagureHead);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mParentId = *parentId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void EnemyHagureHead::calc()
{
    sead::Matrix34f mouthMatrix;
    sead::Vector3f mouthPosition;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mModel->mAlpha = mAlpha;
    move();
    updateModel(NULL, 0);
    if (mBreathesFire) {
        ActorModel* model = mModel;
        s32 mouthJoint = mModel->findJoint("mouth");
        nn::math::MTX34Copy(&mouthMatrix, &model->mSkeletonState->mMatrices[mouthJoint]);
        mouthPosition.x = mouthMatrix.m[0][3];
        mouthPosition.y = mouthMatrix.m[1][3];
        mouthPosition.z = mouthMatrix.m[2][3];
        ObjLynelFire::create(&mouthPosition, mAngle, &mParentId, sEnemyHagureHeadFirePitch, 2, 2);
        mBreathesFire = false;
    }
}

EnemyHagureBoss* EnemyHagureHead::getBoss()
{
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    Actor* actor2 = actor;
    if (actor2) {
        actor = (Actor*)actor2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)EnemyHagureBoss::getRuntimeTypeInfoStatic());
        if (actor) actor = actor2;
    }
    return (EnemyHagureBoss*)actor;
}

void EnemyHagureHead::executeMove()
{
    sead::Vector3f drift2;
    sead::Vector3f drift;
    f32 z;
    f32 x;
    f32 y;
    drift = *&sead::Vector3f::zero;
    if (getBoss()) {
        if (getBoss()) {
            EnemyHagureBoss* boss11 = getBoss();
            if (boss11->mHasExploded) goto L17;
        }
        f32 speed = mSpeed;
        mSpeed = speed + (0.1f - speed) * 0.01f;
        if (mStep == 0) {
            mAngle -= sEnemyHagureHeadSpinStep;
            f32 gravity = getGravity();
            x = mVelocity.y - gravity;
            f32 x2 = -getMaxFallSpeed();
            if (x < x2) x = x2;
            mVelocity.y = x;
            f32 hoverHeight = mHoverHeight;
            f32 x3 = mPosition.y;
            f32 x4 = hoverHeight;
            if (x3 < x4) {
                x3 = x;
                x4 = 0.0f;
                if (x3 < x4) mPosition.y = hoverHeight;
            }
            if (x3 < x4) mVelocity.y = 0.0f;
            if (isSphereInView(sWorldRenderer, &mPosition, 1.0f)) {
                y = mVelocity.y;
                setVelocity(mMoveAngle, mSpeed);
                mVelocity.y = y;
                mPosition.setAdd(mPosition, mVelocity);
                return;
            }
            mVelocity.y = 0.0f;
            mSpeed = 0.0f;
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
            mStep = 1;
        }
        mAngle -= sEnemyHagureHeadSpinStep;
        if (getBoss()) {
            EnemyHagureBoss* boss22 = getBoss();
            if (boss22->mIsDefeated) {
                mStateMachine.change(cState_Return);
                return;
            }
        }
        f32 x8 = mPosition.x;
        mPosition.x = x8 + (25.5f - x8) * 0.01f;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        z = mPosition.z;
        mPosition.z = z + (playerPosition->z - z) * 0.01f;
        s32 v2 = sEnemyHagureHeadDriftStepX + mMoveAngle;
        mMoveAngle = v2;
        f32* p = &sSinCosTable[((u32)v2 >> 0x18) * 4];
        drift.x = (*p + p[1] * ((f32)(u32)(v2 & 0xFFFFFF) * 5.9604645e-8f)) * 0.16f;
        s32 v3 = sEnemyHagureHeadDriftStepZ + mCurveAngle;
        mCurveAngle = v3;
        f32* p2 = &sSinCosTable[((u32)v3 >> 0x18) * 4];
        drift.z = (p2[2] + p2[3] * ((f32)(u32)(v3 & 0xFFFFFF) * 5.9604645e-8f)) * 0.04f;
        mPosition.setAdd(mPosition, drift);
        u32 time = mFireTimer.mTime;
        if (mFireTimer.mDuration > time) {
            mFireTimer.mTime = (s32)time + 1;
            return;
        }
        if (!isSphereInView(sWorldRenderer, &mPosition, 1.0f)) return;
        drift2.setSub(*Actor::getPlayerPosition(), mPosition);
        angleOf(drift2);
        mFireTimer.mDuration = 2;
        mFireTimer.mRate = 0.5f;
        mFireTimer.mTime = 0;
        mBreathesFire = true;
        return;
    }
L17:;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~3;
    mModelScale.x = 0.1f;
    mModelScale.y = 0.1f;
    mModelScale.z = 0.1f;
    mIsDead = true;
}

EnemyHagureHead::EnemyHagureHead(ActorParam* param)
    : EnemyBase(param, &sEnemyHagureHeadParam)
{
    mStateMachine.mOwner = NULL;
    mSpeed = 0.0f;
    mAlpha = 1.0f;
    mHoverHeight = 0.0f;
    mMoveAngle = 0;
    mCurveAngle = 0;
    unk8F4.mTime = 0;
    unk8F4.mDuration = 0;
    unk8F4.mRate = 1.0f;
    mFireTimer.mTime = 0;
    mFireTimer.mDuration = 0;
    mFireTimer.mRate = 1.0f;
    mStep = 0;
    mBreathesFire = false;
    createAnim(2);
    for (s32 i = 0; i < 2; i++) {
        addAnim(i, sEnemyHagureHeadAnimNames[i]);
    }
    startAnim();
    createMaterialAnim(1);
    addMaterialAnim(0, "end_head");
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    updateModel(NULL, 0);
    mEnemyFlags |= 0x800;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyHagureHead::enterMove, &EnemyHagureHead::executeMove, NULL);
    mStateMachine.registerState(cState_Return, "cState_Return", &EnemyHagureHead::enterReturn, &EnemyHagureHead::executeReturn, NULL);
    mStateMachine.change(cState_Move);
}

EnemyHagureHead::~EnemyHagureHead()
{

}
