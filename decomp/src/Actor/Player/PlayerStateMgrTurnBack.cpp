#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

bool PlayerStateMgr::isTurningBack()
{
    return (u16)mState == 0x7E && mModel->mUpperAnim.mAnim == cPlayerAnim_TurnBack ? 1 : 0;
}
