#include "Actor/Player/PlayerStateMgrWalkSpeed.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

f32 PlayerStateMgr::getWalkSpeed(bool isMerged)
{
    f32 speed = (isMerged ? 0.0855f : 0.095f) * mInput->mStickPower;
    s32 carriedId = *mCurrentState->mCarriedId;
    if (carriedId != 0) {
        Actor* actor = sActorMgr->mTable.findById(carriedId);
        CarryObject* carryObject = sead::DynamicCast<CarryObject>(actor);
        if (carryObject) speed = carryObject->getCarrySpeedRate() * speed;
    }
    return speed;
}

void PlayerMgr::startLikeLikeChew()
{
    mStateMgr->startLikeLikeChew();
}

bool PlayerStateMgr::startLikeLikeChew()
{
    s32 v;
    if ((u16)mState == 0x23 && mCurrentState->changeState(cPlayerState_DamageChewUpLikeLike)) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}
