#include "Actor/ActorCircleMgrDisposer.hpp"

#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

ActorCircleMgrDisposer::~ActorCircleMgrDisposer()
{
    if (this == sActorCircleMgrDisposer) {
        sActorCircleMgrDisposer = NULL;
        sActorCircleMgr = NULL;
    }
}
