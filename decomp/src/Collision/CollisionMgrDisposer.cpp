#include "Collision/CollisionMgrDisposer.hpp"

#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Resource/ResourceFactory.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

CollisionMgrDisposer::~CollisionMgrDisposer()
{
    if (this == sCollisionMgrDisposer) {
        sCollisionMgrDisposer = NULL;
        (((sead::ResourceFactory*)&sCollisionMgr->mKclResourceFactory))->sead::ResourceFactory::~ResourceFactory();
        sCollisionMgr = NULL;
    }
}
