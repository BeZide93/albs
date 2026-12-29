#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Math/Vector.hpp"

void PlayerMgr::getHandsPosition(sead::Vector3f* out)
{
    mPlayer->getHandsPosition(out);
}
