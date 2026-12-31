#include "Actor/Player/PlayerMgrDisposer.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Types.hpp"

PlayerMgrDisposer::~PlayerMgrDisposer()
{
    if (this == sPlayerMgrDisposer) {
        sPlayerMgrDisposer = NULL;
        sPlayerMgr = NULL;
    }
}
