#include "Actor/Player/PlayerObjectExitCourse.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"

void PlayerObject::exitCourse()
{
    mItems.leaveCourse();
    mStateMgr->mAreItemsDisabled = false;
}
