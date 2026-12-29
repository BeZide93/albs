#include "Field/MapMgrDisposer.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

MapMgrDisposer::~MapMgrDisposer()
{
    if (this == sMapMgrDisposer) {
        sMapMgrDisposer = NULL;
        sMapMgr = NULL;
    }
}
