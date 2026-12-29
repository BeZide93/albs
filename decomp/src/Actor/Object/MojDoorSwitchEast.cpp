#include "Actor/Object/MojDoorSwitchEast.hpp"

#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MojDoorSwitchOpenBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionModelTransform.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays16.hpp"
#include "Types.hpp"

MojDoorSwitchEast::MojDoorSwitchEast(ActorParam* param)
    : MojDoorSwitchOpenBase(param)
{
    sead::Matrix33f rotation;
    sead::Matrix33f turn;
    s32 ownerId;
    if (isFlagOn(1)) {
        mIsDead = true;
    } else {
        updateModelMatrix();
        CollisionBody* body = new CollisionBody();
        mCollisionBody = body;
        if (body) {
            sead::FixedSafeString<64> path("Actor/DoorSwitchEast.kcl");
            mCollisionBody->loadModel(path);
            rotation.m[0][0] = 1.0f;
            rotation.m[0][1] = 0.0f;
            rotation.m[0][2] = 0.0f;
            rotation.m[1][0] = 0.0f;
            rotation.m[1][1] = 1.0f;
            rotation.m[1][2] = 0.0f;
            rotation.m[2][0] = 0.0f;
            rotation.m[2][1] = 0.0f;
            rotation.m[2][2] = 1.0f;
            makeRotationXYZ(&turn, 0, mAngle, 0);
            multiplyMatrix(&rotation, &rotation, &turn);
            mCollisionBody->mModel->setRotation(&rotation);
            mCollisionBody->mModel->setPosition(&mPosition);
            mCollisionBody->mModel->setScale(&param->mScale);
            ownerId = mId;
            mCollisionBody->setOwner(&ownerId);
            mCollisionBody->mRoom = (u16)mRoom;
            mCollisionBody->update();
            sCollisionMgr->addStaticBody(mCollisionBody, 0);
        }
        initSubAnimator(1);
        setSubAnimResource(0, sMojDoorSwitchWindMaterialAnimNames[0]);
        startSubAnimator();
        updateModelMatrix();
    }
}

MojDoorSwitchEast::~MojDoorSwitchEast()
{

}
