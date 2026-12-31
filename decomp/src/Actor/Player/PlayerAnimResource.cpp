#include "Actor/Player/PlayerAnimResource.hpp"

#include "Actor/ActorProfile.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Resource/ModelResource.hpp"

ModelResource* getPlayerAnimResource()
{
    ActorProfile* actorProfile = ActorProfile::get(cActorId_PlayerObject);
    return actorProfile->mModelResources[1];
}
