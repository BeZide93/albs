#include "Actor/Object/MapFloatFloor.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Collision/CollisionBody.hpp"
#include "Types.hpp"

void MapFloatFloor::postCalc(s32 result)
{
    if (mIsAppeared) {
        bool isVisible = isRoomActive();
        mCollisionBody->mIsEnabled = isVisible;
        mModel->setVisible(isVisible);
        if (mKind == 0 && isFlagOn(1)) mIsDead = true;
    }
    MapPartsMoveBase::postCalc(result);
}
