#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"

void PlayerMgr::stopPlayer()
{
    PlayerObject* player = mPlayer;
    player->mVelocity.x = 0.0f;
    player->mVelocity.y = 0.0f;
    player->mVelocity.z = 0.0f;
}
