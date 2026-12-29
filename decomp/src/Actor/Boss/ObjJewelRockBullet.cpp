#include "Actor/Boss/ObjJewelRockBullet.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A193C;
extern s32 data_006A1940;

void ObjJewelRockBullet::executeErase()
{
    mIsDead = true;
}

void ObjJewelRockBullet::exitMove(s32 next)
{
    mCollider->mIsEnabled = false;
}

void ObjJewelRockBullet::enterMove()
{
    f32 sine;
    f32 outCosine;
    sead::Vector3f toPlayer;
    s32 pitch;
    f32 x;
    s32 pitchToPlayer;
    setVelocity(mAngle, 0.3f);
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    f32 x9 = toPlayer.x;
    f32 y = toPlayer.y;
    f32 z = toPlayer.z;
    f32 distance = __builtin_sqrtf(x9 * x9 + z * z);
    if (distance == 0.0f && y == 0.0f) {
        pitchToPlayer = 0;
    } else if (!(distance >= 0.0f)) {
        if (!(y >= 0.0f)) {
            if (!(distance <= y)) {
                pitchToPlayer = (s32)(s32)0xC0000000 - atanTable(distance / y);
            } else {
                pitchToPlayer = atanTable(y / distance) + (s32)(s32)0x80000000;
            }
        } else if (!(-distance >= y)) {
            pitchToPlayer = atanTable(-distance / y) + 0x40000000;
        } else {
            pitchToPlayer = (s32)(s32)0x80000000 - atanTable(y / -distance);
        }
    } else if (!(y >= 0.0f)) {
        if (!(distance >= -y)) {
            pitchToPlayer = atanTable(distance / -y) + (s32)(s32)0xC0000000;
        } else {
            pitchToPlayer = -atanTable(-y / distance);
        }
    } else if (!(distance >= y)) {
        pitchToPlayer = 0x40000000 - atanTable(distance / y);
    } else {
        pitchToPlayer = atanTable(y / distance);
    }
    pitch = pitchToPlayer;
    s32 maxPitch = sJewelRockBulletMaxPitch;
    clampAngle(&pitch, -maxPitch, maxPitch);
    s32 shotPitch = pitch;
    mAngleX = 0x40000000 - shotPitch;
    sinCos(&sine, &outCosine, shotPitch);
    f32 cosine = outCosine;
    if (cosine == 0.0f) {
        mVelocity.y = -0.1f;
    } else {
        mVelocity.y = sine * 0.3f / cosine;
    }
}

void ObjJewelRockBullet::enterErase()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

bool ObjJewelRockBullet::onHit(ContactInfo* contact)
{
    bool v = isPlayerId(&contact->mOtherId);
    if (v) {
        mStateMachine.change(cState_Erase);
        v = true;
    }
    return v;
}

void spawnJewelRockBullet(sead::Vector3f* position, s32* angle, s32* parentId)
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
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjJewelRockBullet);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleY = *angle;
    ((ActorParam*)param)->mParentId = *parentId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjJewelRockBullet::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    move();
}

void ObjJewelRockBullet::move()
{
    f32 x;
    mPosition.setAdd(mPosition, mVelocity);
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
    mShadow->setPosition(&mPosition);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, mAngleX, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
}

void ObjJewelRockBullet::executeMove()
{
    sead::Vector3f offset;
    f32 x;
    f32 halfHeight = getShapeHalfSize(0, 1);
    offset.x = 0.0f;
    offset.y = halfHeight;
    offset.z = 0.0f;
    if (moveAndCollide(&offset, 0xDDF, halfHeight) != 0 || mPosition.y < mMinHeight) mStateMachine.change(cState_Erase);
}

ObjJewelRockBullet::ObjJewelRockBullet(ActorParam* param)
    : Actor(param)
{
    s32 ownerId;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mShape = createShape(0);
    mCollider = new Collider();
    mShadow = createShadow(0);
    mAngleX = 0x40000000;
    mMinHeight = 0.0f;
    s32 v4 = data_006A193C;
    mHitDelegate.mFunction[1] = data_006A1940;
    mHitDelegate.mFunction[0] = v4;
    mHitDelegate.mOwner = this;
    ActorProfile* rockProfile = ActorProfile::get(cActorId_EnemyJewelRock);
    ActorModel* actorModel = createActorModel(rockProfile, 0, 0, rockProfile->mModelResources[0]->findModelIndex("Jewel_Tail"), 0, 0);
    mModel = actorModel;
    mEventPlayer.mModel = actorModel;
    HitAttr* hitAttr = getHitAttr(0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    CollisionShape* shape = mShape;
    shape->mFlags |= 8;
    ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, param->mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
    sead::Vector3f* attackDirection = &mCollider->mAttr.mAttackDirection;
    makeVector(attackDirection, mAngle, 1.0f);
    attackDirection->y = 0.0f;
    move();
    Actor* rock = sActorMgr->mTable.findById(param->mParentId);
    if (rock) mMinHeight = rock->mPosition.y;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Move, "cState_Move", &ObjJewelRockBullet::enterMove, &ObjJewelRockBullet::executeMove, &ObjJewelRockBullet::exitMove);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjJewelRockBullet::enterErase, &ObjJewelRockBullet::executeErase, NULL);
    mStateMachine.change(cState_Move);
}

ObjJewelRockBullet::~ObjJewelRockBullet()
{

}
