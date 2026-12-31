#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/PullSwitchBase.hpp"
#include "Actor/Player/PlayerStateHookShot.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

s32 PlayerStateHookShot::getHeldActorId()
{
    Actor* actor = sActorMgr->mTable.findById(mSwitchId);
    PullSwitchBase* pullSwitchBase = sead::DynamicCast<PullSwitchBase>(actor);
    return pullSwitchBase ? pullSwitchBase->mId : 0;
}
