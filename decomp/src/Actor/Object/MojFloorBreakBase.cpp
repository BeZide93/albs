#include "Actor/Object/MojFloorBreakBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_0069D0F4;
extern s32 data_0069D0F8;

void MojFloorBreakBase::postCalc(s32 result)
{
    Event* current = sEventMgr->mCurrent;
    if (current) {
        if (sead::IsDerivedFrom<RoomChangeEvent>(current) && !isFlagOn(0)) checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x100, NULL, NULL);
    }
    Actor::postCalc(result);
}

bool MojFloorBreakBase::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && !mIsBroken) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind != cHitKind_Hammer && hitKind != cHitKind_Bomb) {
            if (hitKind != cHitKind_Body) return false;
            sead::Vector3f* playerPosition = EnemyBase::getPlayerPosition();
            if (!(playerPosition->y < mPosition.y) || !(sPlayerMgr->mPlayerVelocity->y > 0.0f)) return false;
            s32 actorId = getActorId();
            if (actorId != cActorId_MojFloorBreakGanon && (sPlayerMgr->isPlayerState(0x3C) || sPlayerMgr->isPlayerState(0x3B))) return false;
        }
        breakFloor();
    }
    return false;
}

void MojFloorBreakBase::requestBreak()
{
    if (mIsBroken) return;
    breakFloor();
}

void MojFloorBreakBase::breakFloor()
{
    mBrokenBody->mIsEnabled = mHasBrokenBody;
    mFloorBody->mIsEnabled = false;
    mModel->setVisible(false);
    setFlag(0, true);
    ((EventPlayerHost&)*this).playBreak();
    playSE(sead::SafeString("SE_FloorBreak_BREAK"), NULL);
    mIsBroken = true;
}

void MojFloorBreakBase::calc()
{
    if (mIsBroken) return;
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1508, NULL, NULL);
    mModel->updateMatrix();
}

MojFloorBreakBase::MojFloorBreakBase(ActorParam* param, bool hasBrokenBody)
    : Actor(param)
{
    s32 b4050;
    s32 b3050;
    s32 b50[1];
    f32 x;
    f32 y;
    f32 z;
    mModel = NULL;
    mFloorBody = new CollisionBody();
    mBrokenBody = new CollisionBody();
    mFloorShape = createShape(2);
    mHitShape = createShape(0);
    mBrokenShape = createShape(1);
    mIsBroken = false;
    mHasBrokenBody = hasBrokenBody;
    s32 v6 = data_0069D0F4;
    mHitDelegate.mFunction[1] = data_0069D0F8;
    mHitDelegate.mFunction[0] = v6;
    mHitDelegate.mOwner = this;
    field<s32>(b50, 0x0) = 1;
    ActorModel* actorModel = createModel(0, 0, 0, field<s32>(b50, 0x0), 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeRotationZXY(&actorModel->mMatrix, 0, mAngle, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][3] = mPosition.x;
    model->mMatrix.m[1][3] = mPosition.y;
    model->mMatrix.m[2][3] = mPosition.z;
    ActorModel* model2 = mModel;
    model2->setPriority(0x24);
    f32 x33 = mPosition.x;
    y = mPosition.y;
    z = mPosition.z;
    field<u16>(b50, 0x0) = 1;
    mFloorShape->mAttribute = 1;
    f32 floorY = y - getShapeHalfSize(2, 1);
    sead::Vector3f* floorPosition = &mFloorShape->mPosition;
    floorPosition->x = x33;
    floorPosition->y = floorY;
    floorPosition->z = z;
    mFloorShape->update();
    f32 x39 = mPosition.x;
    f32 y2 = mPosition.y;
    f32 z2 = mPosition.z;
    f32 hitY = y2 - getShapeHalfSize(0, 1) * 0.75f;
    sead::Vector3f* hitPosition = &mHitShape->mPosition;
    hitPosition->x = x39;
    hitPosition->y = hitY;
    hitPosition->z = z2;
    mHitShape->update();
    f32 x45 = mPosition.x;
    f32 y3 = mPosition.y;
    f32 z3 = mPosition.z;
    f32 brokenY = getShapeHalfSize(1, 1) + y3;
    sead::Vector3f* brokenPosition = &mBrokenShape->mPosition;
    brokenPosition->x = x45;
    brokenPosition->y = brokenY;
    brokenPosition->z = z3;
    mBrokenShape->mAttribute = 0x226;
    mBrokenShape->update();
    mFloorBody->mShape = mFloorShape;
    mFloorBody->update();
    b3050 = mId;
    mFloorBody->setOwner(&b3050);
    mFloorBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mFloorBody, 0);
    mBrokenBody->mShape = mBrokenShape;
    mBrokenBody->update();
    b4050 = mId;
    mBrokenBody->setOwner(&b4050);
    mBrokenBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mBrokenBody, 2);
    if (!isFlagOn(0)) {
        mBrokenBody->mIsEnabled = false;
    } else {
        mFloorBody->mIsEnabled = false;
        mModel->setVisible(false);
        mIsBroken = true;
    }
    mModel->updateMatrix();
}
