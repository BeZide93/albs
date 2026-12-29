#include "Actor/Enemy/EnemySubModelHide.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemySubModel.hpp"

void EnemySubModel::hide()
{
    ActorModel* model = mModel;
    if (!model) return;
    mOwner->mParts.removeModel(model);
    mModel->setVisible(false);
    mIsShown = false;
}
