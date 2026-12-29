#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"

void PlayerMgr::setPlayerActiveInEvents()
{
    PlayerObject* player = mPlayer;
    player->mFlags |= 2;
}
