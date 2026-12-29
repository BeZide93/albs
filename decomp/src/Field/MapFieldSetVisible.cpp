#include "Actor/ActorModel.hpp"
#include "Collision/CollisionBody.hpp"
#include "Field/MapField.hpp"

void MapField::setVisible(bool isVisible)
{
    mIsVisibilitySet = true;
    mBody->mIsEnabled = isVisible;
    mModel->setVisible(isVisible);
    mModel->updateMatrix();
}
