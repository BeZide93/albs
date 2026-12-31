#include "Actor/ActorModel.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Gfx/Shadow.hpp"

void ObjEyeBall::enterHide()
{
    mBallModel->setVisible(false);
    mShadow->setVisible(false);
}
