#include "Actor/Player/WarpFloorFade.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Field/MapEntrance.hpp"
#include "Types.hpp"

WarpFloorFade::~WarpFloorFade()
{

}

void WarpFloorFade::onCovered()
{
    StageEntrance* destination = mDestination;
    if (!destination) return;
    sPlayerMgr->setPosition(&destination->mPosition, destination->mAngle);
    mStateMgr->changeState(0x86);
    mDestination = NULL;
}
