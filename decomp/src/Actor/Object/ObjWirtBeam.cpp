#include "Actor/Object/ObjWirtBeam.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A3148;
extern s32 data_006A314C;
extern u8 data_006A31A0[];

void ObjWirtBeam::executeLaser()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(mIsHit ? 3 : 1);
}

bool ObjWirtBeam::onLaserHit()
{
    mIsHit = true;
    return true;
}

void ObjWirtBeam::executeHeatPoint()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_WaterPillar);
}

void ObjWirtBeam::enterErase()
{

}

void ObjWirtBeam::enterLaser()
{
    mTimer.mDuration = 5;
    mTimer.mRate = 0.2f;
    mTimer.mTime = 0;
}

void ObjWirtBeam::executeWaterPillar()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Erase);
}

void ObjWirtBeam::updateShapes()
{
    sead::Vector3f direction;
    sead::Vector3f toHere;
    f32 x;
    f32 y;
    f32 z;
    if (mLaserCollider->mIsEnabled) {
        Actor* actor = sActorMgr->mTable.findById(mParentId);
        if (actor) {
            EnemyWirtBody* parent = sead::DynamicCast<EnemyWirtBody>(actor);
            if (parent) {
                toHere.setSub(mPosition, parent->mPosition);
                direction = toHere;
                direction.normalize();
                Collider* laserCollider = mLaserCollider;
                laserCollider->mAttr.mAttackDirection = direction;
                CollisionShape* laserShape = mLaserShape;
                CollisionShapeCapsule* capsule = sead::DynamicCast<CollisionShapeCapsule>(laserShape);
                y = parent->mPosition.y;
                z = parent->mPosition.z;
                f32 x9 = mPosition.x;
                f32 y2 = mPosition.y;
                f32 z2 = mPosition.z;
                capsule->mEnd.x = parent->mPosition.x;
                capsule->mEnd.y = y;
                capsule->mStart.x = x9;
                capsule->mStart.y = y2;
                capsule->mStart.z = z2;
                capsule->mEnd.z = z;
                capsule->mRadius = 0.2f;
                mLaserShape->update();
            }
        }
    }
    CollisionShape* pillarShape = mPillarShape;
    pillarShape->mPosition = mPosition;
    mPillarShape->update();
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mMatrix.m[0][0] = 1.0f;
    mMatrix.m[0][1] = 0.0f;
    mMatrix.m[0][2] = 0.0f;
    mMatrix.m[1][0] = 0.0f;
    mMatrix.m[1][1] = 1.0f;
    mMatrix.m[1][2] = 0.0f;
    mMatrix.m[2][0] = 0.0f;
    mMatrix.m[2][1] = 0.0f;
    mMatrix.m[2][2] = 1.0f;
    mMatrix.m[0][3] = mPosition.x;
    mMatrix.m[1][3] = mPosition.y;
    mMatrix.m[2][3] = mPosition.z;
}

void ObjWirtBeam::enterHeatPoint()
{
    mLaserCollider->mIsEnabled = false;
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
}

void ObjWirtBeam::enterWaterPillar()
{
    mPillarCollider->mIsEnabled = true;
    mTimer.mDuration = 0x1E;
    mTimer.mRate = 0.033333335f;
    mTimer.mTime = 0;
}

void ObjWirtBeam::calc()
{
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if (actor) {
        EnemyWirtBody* parent = sead::DynamicCast<EnemyWirtBody>(actor);
        if (!parent || (parent->mLife > 0 && (u8)parent->mStateMachine.mState != 0x14)) goto L2C;
    }
    mStateMachine.change(cState_Erase);
L2C:;
    mStateMachine.execute();
    updateShapes();
}

ObjWirtBeam::ObjWirtBeam(ActorParam* param)
    : Actor(param)
{
    s32 ownerId;
    s32 eventArg[9];
    mStateMachine.mOwner = NULL;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A31A0);
    mIsHit = false;
    CollisionShape* laserShape = createShape(1);
    mLaserShape = laserShape;
    s32 flags = laserShape->mFlags | 0x20000;
    laserShape->mFlags = flags;
    mLaserShape->mFlags = flags | 0x40000;
    Collider* laserCollider = new Collider();
    mLaserCollider = laserCollider;
    field<u8>(laserCollider, 0x61) = 1;
    s32 v4 = data_006A3148;
    s32 v5 = data_006A314C;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v4;
    mHitDelegate.mFunction[1] = v5;
    ownerId = mId;
    initCollider(mLaserCollider, mLaserShape, mHitAttr, &ownerId, param->mRoom, (ContactDelegate*)&mHitDelegate, 0x800);
    CollisionShape* pillarShape = createShape(0);
    mPillarShape = pillarShape;
    pillarShape->mFlags |= 0x8000;
    Collider* pillarCollider = new Collider();
    mPillarCollider = pillarCollider;
    field<u8>(pillarCollider, 0x61) = 0;
    initCollider(mPillarCollider, mPillarShape, mHitAttr, &param->mParentId, param->mRoom, NULL, 0x100);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Laser, "cState_Laser", &ObjWirtBeam::enterLaser, &ObjWirtBeam::executeLaser, NULL);
    mStateMachine.registerState(cState_HeatPoint, "cState_HeatPoint", &ObjWirtBeam::enterHeatPoint, &ObjWirtBeam::executeHeatPoint, NULL);
    mStateMachine.registerState(cState_WaterPillar, "cState_WaterPillar", &ObjWirtBeam::enterWaterPillar, &ObjWirtBeam::executeWaterPillar, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjWirtBeam::enterErase, &ObjWirtBeam::executeErase, NULL);
    new (eventArg) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)eventArg, this);
    mStateMachine.change(cState_Laser);
    updateShapes();
}

ObjWirtBeam::~ObjWirtBeam()
{

}
