#include "Actor/ActorModel.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"

void ObjOmugaiShell::executeWater()
{
    mPosition.setAdd(mPosition, mVelocity);
    if (mFallMotion.updateWaterDrop()) mIsGone = true;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale = mScale;
    updateTransform();
}
