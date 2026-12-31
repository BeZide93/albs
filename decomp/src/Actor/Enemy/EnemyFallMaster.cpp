#include "Actor/Enemy/EnemyFallMaster.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MojFloorBreakBase.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjShockWave.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_006964AC;
extern s32 data_006964B0;
extern s32 data_006964B4;
extern s32 data_006964B8;
extern u8 data_00726B3C[];

void EnemyFallMaster::postCalc(s32 result)
{
    if (result == 0) {
        PlayerMgr* playerMgr = sPlayerMgr;
        if (playerMgr && playerMgr->isGetDemoRunning()) mModel->setVisible(false);
    }
    EnemyBase::postCalc(result);
}

void EnemyFallMaster::carryPlayer()
{
    sead::Matrix34f grabMatrix;
    PlayerMgr* playerMgr = sPlayerMgr;
    if (playerMgr) {
        s32 centerJoint = mCenterJoint;
        sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[centerJoint];
        grabMatrix.m[0][0] = matrix34f->m[0][0];
        grabMatrix.m[0][1] = matrix34f->m[0][1];
        grabMatrix.m[0][2] = matrix34f->m[0][2];
        grabMatrix.m[0][3] = matrix34f->m[0][1] * -0.495f + matrix34f->m[0][2] * 0.0f + (matrix34f->m[0][3] + matrix34f->m[0][0] * 0.0f);
        grabMatrix.m[1][0] = matrix34f->m[1][0];
        grabMatrix.m[1][1] = matrix34f->m[1][1];
        grabMatrix.m[1][2] = matrix34f->m[1][2];
        grabMatrix.m[1][3] = matrix34f->m[1][1] * -0.495f + matrix34f->m[1][2] * 0.0f + (matrix34f->m[1][3] + matrix34f->m[1][0] * 0.0f);
        grabMatrix.m[2][0] = matrix34f->m[2][0];
        grabMatrix.m[2][1] = matrix34f->m[2][1];
        grabMatrix.m[2][2] = matrix34f->m[2][2];
        grabMatrix.m[2][3] = matrix34f->m[2][1] * -0.495f + matrix34f->m[2][2] * 0.0f + (matrix34f->m[2][3] + matrix34f->m[2][0] * 0.0f);
        playerMgr->setGrabMatrix(&grabMatrix);
    }
}

bool EnemyFallMaster::isInRange()
{
    EnemyBase::isInRange();
    return true;
}

void EnemyFallMaster::startLandAttack()
{
    playSE(sead::SafeString("SE_FallMaster_HIT_GROUND"), NULL);
    sCameraMgr->shake(7);
    ObjShockWave::create(&mPosition, mAngle, false, mId);
    mLandAttackTimer.mDuration = 0xA;
    mLandAttackTimer.mRate = 0.1f;
    mLandAttackTimer.mTime = 0;
    mLandAttack->mIsEnabled = true;
}

EnemyReactionKind EnemyFallMaster::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind v;
    s8 kind = damage->mKind;
    if (kind != 1) {
        if (kind == 2) {
            mLeavesAfterReaction = true;
        } else {
            if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) {
                v = cRT_SmallKnockBack;
                return v;
            }
            if (reaction == cRT_DalianFaint) goto L11;
        }
        v = reaction;
        return v;
    }
L11:;
    mLeavesAfterReaction = true;
    return cRT_SmallKnockBack;
}

// Light pots and skull pots don't stop it.
bool EnemyFallMaster::onMoveContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        Actor* mass = (Actor*)actor->checkDerivedRuntimeTypeInfo(MojFloorBreakBase::getRuntimeTypeInfoStatic());
        if (mass) mass = actor;
        if (mass) ((MojFloorBreakBase*)mass)->requestBreak();
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MassPotLight || actorId == cActorId_MassPotSkull) return false;
    }
    return onCollide(contact);
}

void EnemyFallMaster::calc()
{
    sead::Vector3f capsuleStart2;
    sead::Vector3f capsuleEnd2;
    sead::Vector3f attackPosition;
    sead::Vector3f attackSize;
    sead::Vector3f vector2;
    sead::Vector3f capsuleStart;
    sead::Vector3f vector;
    sead::Vector3f axis;
    sead::Vector3f capsuleEnd;
    f32 x;
    sead::Vector3f* vector3f;
    f32 z;
    s32 m;
    s32 m2;
    f32 x50;
    f32 y;
    f32 z2;
    f32 x58;
    f32 y2;
    f32 z3;
    s32 state = updateDamage();
    if (state != 0) {
        s8 state2 = mStateMachine.mState;
        if (state2 != 4 && state2 != 0xA && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        f32 newVelocityY = mVelocity.y - mGravity;
        if (newVelocityY < -0.8f) newVelocityY = -0.8f;
        mVelocity.y = newVelocityY;
        move();
        updateCollision();
        updateModel(NULL, 0);
        Collider* landAttack = mLandAttack;
        if (landAttack) {
            if (landAttack->mIsEnabled) {
                ActorModel* model = mModel;
                attackPosition.setAdd(mPosition, mLandAttackOffset);
                multiplyComponents(&attackSize, &model->mScale, &mProfile->mShapeTable.getShape(1)->mSize);
                CollisionShape* landAttackShape = mLandAttackShape;
                switch (landAttackShape->mType) {
                case cCollisionShapeType_Point:
                    vector3f = &landAttackShape->mPosition;
                    landAttackShape->mPosition.x = attackPosition.x;
                    landAttackShape->mPosition.y = attackPosition.y;
                    z = attackPosition.z;
                    break;
                case cCollisionShapeType_Plane:
                    m = bits(model->mMatrix.m[0][1]);
                    m2 = bits(model->mMatrix.m[1][1]);
                    field<s32>(landAttackShape, 0x60) = bits(model->mMatrix.m[2][1]);
                    field<s32>(landAttackShape, 0x58) = m;
                    field<s32>(landAttackShape, 0x5C) = m2;
                    goto LC7;
                case cCollisionShapeType_Sphere:
                    landAttackShape->mPosition = attackPosition;
                    field<f32>(landAttackShape, 0x58) = attackSize.x * 0.5f;
                    goto LC7;
                case cCollisionShapeType_Cylinder:
                    landAttackShape->mPosition = attackPosition;
                    copy<3>((u8*)landAttackShape + 0x58, &attackSize);
                    goto LC7;
                case cCollisionShapeType_Box:
                    landAttackShape->mPosition = attackPosition;
                    copyRotation((sead::Matrix33f*)((u8*)landAttackShape + 0x64), &model->mMatrix);
                    vector3f = (sead::Vector3f*)((u8*)landAttackShape + 0x58);
                    field<s32>(landAttackShape, 0x58) = bits(attackSize.x);
                    field<s32>(landAttackShape, 0x5C) = bits(attackSize.y);
                    z = attackSize.z;
                    break;
                case cCollisionShapeType_Capsule:
                    axis.x = model->mMatrix.m[0][1];
                    axis.y = model->mMatrix.m[1][1];
                    axis.z = model->mMatrix.m[2][1];
                    capsuleStart.setMul(axis, attackSize.y);
                    vector2 = capsuleStart;
                    capsuleStart2.setAdd(attackPosition, vector2);
                    x50 = capsuleStart2.x;
                    y = capsuleStart2.y;
                    z2 = capsuleStart2.z;
                    capsuleEnd.setMul(axis, attackSize.y);
                    vector = capsuleEnd;
                    capsuleEnd2.setSub(attackPosition, vector);
                    x58 = capsuleEnd2.x;
                    y2 = capsuleEnd2.y;
                    z3 = capsuleEnd2.z;
                    field<f32>(landAttackShape, 0x58) = x50;
                    field<f32>(landAttackShape, 0x5C) = y;
                    field<f32>(landAttackShape, 0x60) = z2;
                    field<f32>(landAttackShape, 0x64) = x58;
                    field<f32>(landAttackShape, 0x68) = y2;
                    field<f32>(landAttackShape, 0x6C) = z3;
                    field<f32>(landAttackShape, 0x70) = attackSize.x * 0.5f;
                    goto LC7;
                case 0: case 2: case 3: case 4: default:
                    goto LC7;
                }
                vector3f->z = z;
            LC7:;
                landAttackShape->update();
            }
            u32 time = mLandAttackTimer.mTime;
            if (time < mLandAttackTimer.mDuration) {
                mLandAttackTimer.mTime = (s32)time + 1;
            } else {
                mLandAttack->mIsEnabled = false;
            }
        }
        state = mStateMachine.mState;
        if (state == 9 || state == 8) {
            carryPlayer();
            return;
        }
        if (state != 0 && state != 2 && state != 3) setPlayerLook(2, 4.0f);
    }
}

void EnemyFallMaster::executeDie()
{
    sead::Vector3f dropOffset;
    f32 x;
    if ((u16)mArgs[0] == 1) {
        mEnemyFlags |= 0x1000;
        return;
    }
    dropOffset.x = 0.0f;
    dropOffset.y = 0.5f;
    dropOffset.z = 0.0f;
    dropItemAt(&dropOffset, mAngle);
    mStateMachine.change(cState_Hide);
}

bool EnemyFallMaster::kill(s32 dropsItem, u8 deathKind)
{
    sead::Vector3f dropOffset;
    f32 x;
    s32 canKill = mEnemyFlags & 0x100000;
    if (canKill != 0) {
        mGravity = 0.0f;
        forceDie(-1);
        if ((u16)mArgs[0] == 1) {
            mEnemyFlags |= 0x1000;
        } else {
            if (dropsItem != 0) {
                dropOffset.x = 0.0f;
                dropOffset.y = 0.5f;
                dropOffset.z = 0.0f;
                dropItemAt(&dropOffset, mAngle);
            }
            mStateMachine.change(cState_Hide);
        }
        canKill = 1;
    }
    return canKill;
}

bool EnemyFallMaster::onLandAttackContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_PlayerObject) return false;
    }
    return onGuardContact(contact);
}

void EnemyFallMaster::executeFall()
{

}

void EnemyFallMaster::executeHide()
{
    mPosition = mStartPosition;
    PlayerMgr* playerMgr = sPlayerMgr;
    if (playerMgr && !playerMgr->isPlayerScaled()) {
        u32 time = mStateTimer.mTime;
        if (time < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time + 1;
        } else {
            mStateMachine.change(cState_Appear);
        }
    }
}

void EnemyFallMaster::executeWait()
{
    sead::Vector3f shadowPosition;
    mFollowPosition = mPosition;
    if (mFallShadow) {
        f32 x = mFollowPosition.x;
        f32 y = mFollowPosition.y;
        shadowPosition.z = mFollowPosition.z;
        shadowPosition.x = x;
        shadowPosition.y = y;
        mFallShadow->setPosition(&shadowPosition);
    }
    if (isAnimEnd()) mStateMachine.change(cState_Disappear);
}

EnemyFallMaster::EnemyFallMaster(ActorParam* param)
    : EnemyBase(param, &sEnemyFallMasterParam)
{
    s32 ownerId;
    f32 y;
    f32 x;
    mLandAttackTimer.mTime = 0;
    mLandAttackTimer.mDuration = 0;
    mLandAttackTimer.mRate = 1.0f;
    mLandAttackOffset.x = 0.0f;
    mLandAttackOffset.y = 0.0f;
    mLandAttackOffset.z = 0.0f;
    mLandAttack = NULL;
    mLandAttackShape = NULL;
    mLandAttackHitAttr = NULL;
    s32 v = data_006964AC;
    s32 v2 = data_006964B0;
    mLandAttackDelegate.mOwner = this;
    mLandAttackDelegate.mFunction[0] = v;
    mLandAttackDelegate.mFunction[1] = v2;
    mBaseHeight = 0.0f;
    mFollowRate = 0.0f;
    mGravity = 0.0f;
    mGroundHeight = mStartPosition.y;
    mStep = 0;
    mCenterJoint = 0xFFFF;
    mStateTimer.mDuration = 0xFFFF;
    mStateTimer.mRate = 0.000015259022f;
    mStateTimer.mTime = 0;
    mFadeInTimer.mDuration = 0xFFFF;
    mFadeInTimer.mRate = 0.000015259022f;
    mFadeInTimer.mTime = 0;
    mChaseTimer.mDuration = 0xFFFF;
    mChaseTimer.mRate = 0.000015259022f;
    mChaseTimer.mTime = 0;
    mTargetAngle = 0;
    mStateMachine.mOwner = NULL;
    mFallShadow = NULL;
    mFollowPosition = *&sead::Vector3f::zero;
    y = sead::Vector3f::zero.y;
    x = sead::Vector3f::zero.x;
    mPlayerOffset.z = sead::Vector3f::zero.z;
    mPlayerOffset.y = y;
    mPlayerOffset.x = x;
    s32 v3 = data_006964B4;
    s32 v4 = data_006964B8;
    mMoveContactDelegate.mOwner = this;
    mMoveContactDelegate.mFunction[0] = v3;
    mMoveContactDelegate.mFunction[1] = v4;
    mLeavesAfterReaction = false;
    mHasGroundHeight = false;
    mContactDelegate = (ContactDelegate*)&mMoveContactDelegate;
    Shadow* shadow = createShadow(0);
    mFallShadow = shadow;
    if (shadow) shadow->followActor();
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 2;
    mLandAttack = new Collider();
    mLandAttackShape = createShape(1);
    mLandAttackHitAttr = getHitAttr(1);
    mLandAttackOffset.x = 0.0f;
    mLandAttackOffset.y = 0.5f;
    mLandAttackOffset.z = 0.0f;
    mLandAttackShape->update();
    ownerId = mId;
    initCollider(mLandAttack, mLandAttackShape, mLandAttackHitAttr, &ownerId, mRoom, (ContactDelegate*)&mLandAttackDelegate, 0xFFFF);
    CollisionShape* landAttackShape = mLandAttackShape;
    landAttackShape->mFlags |= 8;
    mLandAttack->mIsEnabled = false;
    disablePush();
    createAnim(6);
    addAnim(0, "chase");
    addAnim(1, "slap_st");
    addAnim(2, "slap_ed");
    addAnim(3, "catch");
    addAnim(4, "wait");
    addAnim(5, "return");
    startAnim();
    mCenterJoint = mModel->findJoint("center");
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xB;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyFallMaster::enterHide, &EnemyFallMaster::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyFallMaster::enterAppear, &EnemyFallMaster::executeAppear, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyFallMaster::enterWait, &EnemyFallMaster::executeWait, NULL);
    mStateMachine.registerState(cState_AirWait, "cState_AirWait", &EnemyFallMaster::enterAirWait, &EnemyFallMaster::executeAirWait, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyFallMaster::enterReaction, &EnemyFallMaster::executeReaction, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyFallMaster::enterFall, &EnemyFallMaster::executeFall, NULL);
    mStateMachine.registerState(cState_LookAround, "cState_LookAround", &EnemyFallMaster::enterLookAround, &EnemyFallMaster::executeLookAround, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &EnemyFallMaster::enterDisappear, &EnemyFallMaster::executeDisappear, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyFallMaster::enterAttack, &EnemyFallMaster::executeAttack, &EnemyFallMaster::exitAttack);
    mStateMachine.registerState(cState_AttackEnd, "cState_AttackEnd", &EnemyFallMaster::enterAttackEnd, &EnemyFallMaster::executeAttackEnd, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyFallMaster::enterDie, &EnemyFallMaster::executeDie, NULL);
    mEnemyFlags |= 0x8000;
    setMoveKind(1);
    mEnemyFlags |= 0x60000;
    mIceReaction = 0;
    setFreezeFrames(-1, -1);
    mStateMachine.change(cState_Hide);
}

EnemyFallMaster::~EnemyFallMaster()
{

}

void EnemyBase::forceDie(s8 dropItem)
{
    mDropItem = dropItem;
    die(0, 0, 1);
}
