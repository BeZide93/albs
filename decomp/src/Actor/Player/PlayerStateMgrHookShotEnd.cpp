#include "Actor/Player/PlayerStateMgrHookShotEnd.hpp"

#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateHookShot.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// Called while the player stands on the raft; true while the hookshot is out, that is, while it pulls them and the raft.
bool PlayerStateMgr::pullRaft()
{
    s16 state = mState;
    mIsOnRaft = true;
    return state == 0x4D || state == 0x4E ? 1 : 0;
}

void PlayerMgr::onHookShotEnd(sead::Vector3f* tip, s32 material, s32 code)
{
    mStateMgr->onHookShotEnd(tip, material, code);
}

void PlayerStateMgr::onHookShotEnd(sead::Vector3f* tip, s32 material, s32 code)
{
    if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_HookShot) {
        PlayerState* currentState = mCurrentState;
        if (currentState) ((PlayerStateHookShot*)currentState)->onHookShotEnd(tip, material, code);
    }
}

bool PlayerMgr::isOnRaft()
{
    return mStateMgr->isOnRaft();
}

bool PlayerStateMgr::isOnRaft()
{
    return mWasOnRaft;
}
