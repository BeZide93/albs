#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

bool PlayerStateMgr::startResultState(s32 result)
{
    if (mPlayer->mWallInfo.mScale != 1.0f) return false;
    mHeldItem = 0;
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_CrossResult);
    if (arg != NULL) {
        switch (result) {
        case 0:
            arg->mAnim = cPlayerAnim_Skyward;
            break;
        case 1:
            arg->mAnim = cPlayerAnim_Dejected;
            break;
        case 2:
            arg->mAnim = cPlayerAnim_Sad;
            break;
        }
    }
    return true;
}
