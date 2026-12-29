#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Scene/StrTreeMapDelegate.hpp"

void PlayerObject::onStageSwitch()
{
    if (sPlayerObjectMgr->mModelResources->loadStageAnims()) {
        mModel->mUpperAnim.reload();
        mModel->mLowerAnim.reload();
    }
    mStateMgr->updateStage();
}
