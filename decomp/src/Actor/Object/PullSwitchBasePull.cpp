#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/PullSwitchBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"

// Whether the player just began to pull, not only at this switch.
bool PullSwitchBase::isPullStarting()
{
    return sPlayerMgr->isPullStarting();
}
