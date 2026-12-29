#include "Actor/Object/MojCubeBreak.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_0069CD0C;
extern s32 data_0069CD10;

bool MojCubeBreak::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (!otherAttr || otherAttr->mHitKind != cHitKind_Bomb) return false;
    if (mFlagNums[0] != 0) setFlag(0, true);
    ((EventPlayerHost&)*this).playBreak();
    mIsDead = true;
    playSE(sead::SafeString("SE_CubeBreak_BREAK"), NULL);
    return false;
}

bool MojCubeBreak::isInRange()
{
    s32 inRange = Actor::isInRange();
    mModel->setVisible(inRange);
    mCollisionBody->mIsEnabled = inRange;
    return inRange;
}

void MojCubeBreak::breakApart()
{
    if (mFlagNums[0] != 0) setFlag(0, true);
    ((EventPlayerHost&)*this).playBreak();
    mIsDead = true;
    playSE(sead::SafeString("SE_CubeBreak_BREAK"), NULL);
}

void MojCubeBreak::calc()
{
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1004, NULL, NULL);
}

MojCubeBreak::MojCubeBreak(ActorParam* param)
    : Actor(param)
{
    s32 b28;
    f32 x;
    mModel = NULL;
    mBodyShape = createShape(0);
    mHitShape = createShape(1);
    mCollisionBody = new CollisionBody();
    s32 v4 = data_0069CD0C;
    mHitDelegate.mFunction[1] = data_0069CD10;
    mHitDelegate.mFunction[0] = v4;
    mHitDelegate.mOwner = this;
    f32 x13 = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    f32 bodyY = getShapeHalfSize(0, 1) + y;
    sead::Vector3f* vector3f = &mBodyShape->mPosition;
    vector3f->x = x13;
    vector3f->y = bodyY;
    vector3f->z = z;
    mBodyShape->update();
    mCollisionBody->mShape = mBodyShape;
    b28 = mId;
    mCollisionBody->setOwner(&b28);
    mCollisionBody->mShape->mAttribute = 0xA4;
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mCollisionBody, 2);
    f32 x23 = mPosition.x;
    f32 y2 = mPosition.y;
    f32 z2 = mPosition.z;
    f32 hitY = getShapeHalfSize(0, 1) + y2;
    sead::Vector3f* vector3f2 = &mHitShape->mPosition;
    vector3f2->x = x23;
    vector3f2->y = hitY;
    vector3f2->z = z2;
    mHitShape->update();
    ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeMatrixY(&actorModel->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}

MojCubeBreak::~MojCubeBreak()
{

}
