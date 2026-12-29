#include "Actor/ActorModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Types.hpp"

void PlayerMover::setFrescoVisible(bool isVisible)
{
    mFresco->setVisible(isVisible);
}

void PlayerFresco::setVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
    for (s32 i = 0; i < 4; i++) {
        ActorModel* model = mModels[i].mModel;
        if (model) model->setVisible(isVisible);
    }
}
