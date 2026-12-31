#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateHammer.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool PlayerStateMgr::startHammerRecoil(f32 speed)
{
    if (sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_Hammer) return false;
    return ((PlayerStateHammer*)mCurrentState)->startRecoil(NULL, speed);
}

bool PlayerMgr::startHammerRecoil(sead::Vector3f* position, f32 speed)
{
    return mStateMgr->startHammerRecoil(position, speed);
}

bool PlayerStateMgr::startHammerRecoil(sead::Vector3f* position, f32 speed)
{
    if (sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_Hammer) return false;
    return ((PlayerStateHammer*)mCurrentState)->startRecoil(position, speed);
}
