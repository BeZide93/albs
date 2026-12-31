#include "Actor/Object/ObjGtEvBottleMessage.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 ObjGtEvBottleMessage::startAction(ActionInfo* info)
{
    info->mItemId = 0x49;
    mIsDead = true;
    return getAction(info);
}

void ObjGtEvBottleMessage::calc()
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
}

ObjGtEvBottleMessage::ObjGtEvBottleMessage(ActorParam* param)
    : InteractActor(param), mShadow(createShadow(0)), mShape(createShape(0))
{
    s32 ownerId[2];
    mModel = NULL;
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeMatrixY(&actorModel->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
    mShape->mPosition = mPosition;
    mShape->update();
    mShape->mAttribute = 0xA4;
    mBody.mShape = mShape;
    field<s32>(ownerId, 0x0) = mId;
    mBody.setOwner((s32*)ownerId);
    mBody.mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(&mBody, 2);
    createInteractShape(0);
    registerInteractCollider();
    CollisionShape* interactShape = mInteractShape;
    field<f32>(interactShape, 0x58) *= 0.2f;
    interactShape->update();
}

ObjGtEvBottleMessage::~ObjGtEvBottleMessage()
{

}

s32 ObjGtEvBottleMessage::getAction(ActionInfo* info)
{
    info->mItemId = 0x49;
    return 0x18;
}
