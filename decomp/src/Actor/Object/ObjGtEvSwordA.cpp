#include "Actor/Object/ObjGtEvSwordA.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionShape.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Types.hpp"

s32 ObjGtEvSwordA::startAction(ActionInfo* info)
{
    info->mItemId = 0x3D;
    setFlag(0, true);
    mIsDead = true;
    return getAction(info);
}

ObjGtEvSwordA::ObjGtEvSwordA(ActorParam* param)
    : InteractActor(param)
{
    f32 x;
    mModel = NULL;
    mShadow = createShadow(0);
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeMatrixY(&actorModel->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
    createInteractShape(0);
    registerInteractCollider();
    CollisionShape* interactShape = mInteractShape;
    f32 z = interactShape->mPosition.z;
    f32 x25 = interactShape->mPosition.y + -1.0f;
    interactShape->mPosition.x = interactShape->mPosition.x;
    interactShape->mPosition.y = x25;
    interactShape->mPosition.z = z;
    interactShape->update();
}

ObjGtEvSwordA::~ObjGtEvSwordA()
{

}

s32 ObjGtEvSwordA::getAction(ActionInfo* info)
{
    info->mItemId = 0x3D;
    return 0x18;
}
