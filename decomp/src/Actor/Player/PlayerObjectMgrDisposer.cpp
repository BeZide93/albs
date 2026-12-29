#include "Actor/Player/PlayerObjectMgrDisposer.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

PlayerObjectMgrDisposer::~PlayerObjectMgrDisposer()
{
    if (this == sPlayerObjectMgrDisposer) {
        sPlayerObjectMgrDisposer = NULL;
        sPlayerObjectMgr = NULL;
    }
}
