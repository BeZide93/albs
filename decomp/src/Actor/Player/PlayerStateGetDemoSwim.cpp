#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGetDemo.hpp"

bool PlayerStateGetDemo::isSwimming()
{
    return mModel->mUpperAnim.mAnim == cPlayerAnim_ItemGetW ? 1 : 0;
}
