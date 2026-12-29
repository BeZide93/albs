#include "Scene/StageMgrDisposer.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

StageMgrDisposer::~StageMgrDisposer()
{
    if (this == sStageMgrDisposer) {
        sStageMgrDisposer = NULL;
        sStageMgr->~StageMgr();
        sStageMgr = NULL;
    }
}
