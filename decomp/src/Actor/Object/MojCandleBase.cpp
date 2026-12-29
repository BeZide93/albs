#include "Actor/Object/MojCandleBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void MojCandleBase::addCollisionBody(f32 forward)
{
    sead::Vector3f position;
    sead::Vector3f offset;
    sead::Vector3f forwardOffset;
    s32 ownerId;
    position = mPosition;
    f32 halfHeight = getShapeHalfSize(0, 1);
    position.y = halfHeight + position.y;
    updateDirections();
    forwardOffset.setMul(mForward, forward);
    offset = forwardOffset;
    position.setAdd(position, offset);
    CollisionShape* shape = mShape;
    shape->mPosition = position;
    mShape->update();
    mCollisionBody->mShape = mShape;
    ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->mShape->mAttribute = 0xA4;
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mCollisionBody, 2);
}

bool MojCandleBase::isInRange()
{
    s32 inRange = Actor::isInRange();
    mModel->setVisible(inRange);
    mCollisionBody->mIsEnabled = inRange;
    return inRange;
}

void MojCandleBase::calc()
{

}

MojCandleBase::MojCandleBase(ActorParam* param)
    : Actor(param)
{
    mModel = NULL;
    mShape = createShape(0);
    mCollisionBody = new CollisionBody();
}
