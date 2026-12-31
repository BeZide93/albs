#include "Actor/Boss/ObjMediumGanonMagicDark.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorStageWork.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A21A4;
extern s32 data_006A21A8;
extern u8 data_006A21B4[];

void ObjMediumGanonMagicDark::enterMgr()
{
    sActorMgr->mStageWork->mMagicDarkId = mId;
    mIsAttacking = 0;
    mTimer = 0;
}

void ObjMediumGanonMagicDark::enterAttack()
{
    mTimer = 0;
    CollisionShapeCylinder* shape = mShape;
    f32 radius = mMaxRadius * 0.1f;
    shape->mRadius = radius;
    f32 diameter = radius * 2.0f;
    shape->mSize.z = diameter;
    shape->mSize.x = diameter;
}

// Also true when the last attacks take longer than 300 frames.
bool ObjMediumGanonMagicDark::isFinished()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        Actor* actor = sActorMgr2->mTable.findById(sActorMgr2->mStageWork->mMagicDarkId);
        ObjMediumGanonMagicDark* manager = sead::DynamicCast<ObjMediumGanonMagicDark>(actor);
        if (manager && (manager->mIsAttacking != 0 || (manager->mActiveNum != 0 && (u32)manager->mTimer < 0x12C))) return false;
    }
    return true;
}

void ObjMediumGanonMagicDark::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

bool ObjMediumGanonMagicDark::onContact(ContactInfo* contact)
{
    sead::Vector3f toPlayer;
    toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
    toPlayer.normalize();
    mCollider->mAttr.mAttackDirection = toPlayer;
    return true;
}

void ObjMediumGanonMagicDark::executeMgr()
{
    s32 spawnParam[177];
    sead::Vector3f target;
    sead::Vector3f playerMove;
    s32 nextTimer;
    f32 x;
    f32 y;
    s32 timer = mTimer;
    if (mIsAttacking == 0) {
        nextTimer = timer + 1;
    } else {
        if (timer == 0) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            target = *sPlayerMgr2->mPlayerPosition;
            playerMove = *sPlayerMgr2->mPlayerVelocity;
            playerMove.y = 0.0f;
            target.setMulAdd(55.0f, playerMove, target);
            target.y = mPosition.y;
            target.setSub(target, mPosition);
            f32 toTargetX = target.x;
            f32 toTargetZ = target.z;
            if (__builtin_sqrtf(toTargetX * toTargetX + toTargetZ * toTargetZ) >= 6.0f) {
                y = target.y;
                f32 distance = __builtin_sqrtf(toTargetX * toTargetX + y * y + toTargetZ * toTargetZ);
                if (distance > 0.0f) {
                    f32 scale = 6.0f / distance;
                    target.z = toTargetZ * scale;
                    target.x = toTargetX * scale;
                    target.y = y * scale;
                }
            }
            target.setAdd(target, mPosition);
            ((ActorParam*)spawnParam)->mAngleY = 0;
            ((ActorParam*)spawnParam)->mAngleZ = 0;
            ((ActorParam*)spawnParam)->mAngleX = 0;
            ((ActorParam*)spawnParam)->mPlacementType = 0;
            ((ActorParam*)spawnParam)->mParentId = 0;
            field<s32>(((ActorParam*)spawnParam), 0x2C0) = 0;
            ((ActorParam*)spawnParam)->reset();
            ((ActorParam*)spawnParam)->mProfile = ActorProfile::get(cActorId_ObjMediumGanonMagicDark);
            ((ActorParam*)spawnParam)->mRoom = sMapMgr->getCurrentRoom();
            f32 x15 = target.x;
            ((ActorParam*)spawnParam)->mArgs[1] = 1;
            ((ActorParam*)spawnParam)->mPosition.x = x15;
            ((ActorParam*)spawnParam)->mPosition.y = target.y;
            ((ActorParam*)spawnParam)->mPosition.z = target.z;
            ((ActorParam*)spawnParam)->mParentId = mId;
            sActorMgr->requestSpawn(((ActorParam*)spawnParam));
            s32 spawnedNum = mSpawnedNum + 1;
            mSpawnedNum = spawnedNum;
            mActiveNum++;
            if ((u32)spawnedNum >= 7) {
                mIsAttacking = 0;
                mSpawnedNum = 0;
            } else {
                mTimer = 0x23;
            }
            return;
        }
        nextTimer = timer - 1;
    }
    mTimer = nextTimer;
}

ObjMediumGanonMagicDark::ObjMediumGanonMagicDark(ActorParam* param)
    : Actor(param)
{
    s32 work[3];
    ObjMediumGanonMagicDark* objMediumGanonMagicDark;
    mShape = NULL;
    mCollider = NULL;
    mOwnContactDelegate.mOwner = NULL;
    copy<2>((void*)mOwnContactDelegate.mFunction, (void*)data_006A21B4);
    work[2] = (s32)&mSoundSources.mCount;
    mMaxRadius = 0.0f;
    mIsAttacking = 0;
    mSpawnedNum = 0;
    mActiveNum = 0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Mgr, "cState_Mgr", &ObjMediumGanonMagicDark::enterMgr, &ObjMediumGanonMagicDark::executeMgr, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ObjMediumGanonMagicDark::enterAttack, &ObjMediumGanonMagicDark::executeAttack, NULL);
    if ((u16)param->mArgs[1] == 0) {
        mStateMachine.change(cState_Mgr);
    } else {
        mCollider = new Collider();
        CollisionShape* newShape = createShape(0);
        mShape = (CollisionShapeCylinder*)newShape;
        if (!mCollider || !newShape) {
            objMediumGanonMagicDark = this;
            mIsDead = true;
            return;
        }
        HitAttr* hitAttr = getHitAttr(0);
        mHitAttr = hitAttr;
        mDefaultHitAttr = hitAttr;
        work[0] = mId;
        initCollider(mCollider, mShape, hitAttr, (s32*)work, mRoom, (ContactDelegate*)&mOwnContactDelegate, 0x100);
        CollisionShapeCylinder* shape = mShape;
        shape->mFlags |= 0x8000;
        mCollider->mIsEnabled = false;
        CollisionShapeCylinder* shape2 = mShape;
        shape2->mPosition = mPosition;
        mShape->update();
        s32 function0 = data_006A21A4;
        s32 function1 = data_006A21A8;
        mOwnContactDelegate.mOwner = this;
        mOwnContactDelegate.mFunction[0] = function0;
        mOwnContactDelegate.mFunction[1] = function1;
        field<s32>(work[2], 0x48) = bits(mShape->mRadius);
        mStateMachine.change(cState_Attack);
    }
    objMediumGanonMagicDark = this;
}

ObjMediumGanonMagicDark::~ObjMediumGanonMagicDark()
{

}
