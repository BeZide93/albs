#include "Actor/ActorModel.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Collision/CollisionBody.hpp"
#include "Types.hpp"

void MapFixed::setVisible(bool isVisible)
{
    s32 isEnabled;
    CollisionBody* body = mBody;
    if (isVisible && isRoomActive()) {
        isEnabled = 1;
    } else {
        isEnabled = 0;
    }
    body->mIsEnabled = isEnabled;
    mModel->setVisible(isVisible);
    mModel->updateMatrix();
}
