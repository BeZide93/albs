#include "Actor/Object/PullSwitchBase.hpp"
#include "Collision/CollisionShape.hpp"
#include "Types.hpp"

void PullSwitchBase::moveBack()
{
    if (!mIsFixed) {
        mPrevHandlePosition = mHandlePosition;
        f32 startX = mHandleStartPosition.x;
        f32 startZ = mHandleStartPosition.z;
        f32 diffX = mHandlePosition.x - startX;
        f32 speedZ = mVelocity.z;
        f32 diffZ = mHandlePosition.z - startZ;
        f32 speedX = mVelocity.x;
        if (diffX * diffX + diffZ * diffZ < speedX * speedX + speedZ * speedZ) {
            mHandlePosition.x = startX;
            mHandlePosition.z = startZ;
        } else {
            mHandlePosition.setSub(mHandlePosition, mVelocity);
        }
        f32 minZ = mHandleStartPosition.z;
        f32 newZ = mHandlePosition.z;
        f32 maxZ = mEndPosition.z;
        if (newZ < minZ) {
            newZ = minZ;
        } else if (newZ > maxZ) {
            newZ = maxZ;
        }
        mHandlePosition.z = newZ;
        f32 newPrevZ = mPrevHandlePosition.z;
        if (newPrevZ < minZ) {
            newPrevZ = minZ;
        } else if (newPrevZ > maxZ) {
            newPrevZ = maxZ;
        }
        mPrevHandlePosition.z = newPrevZ;
        CollisionShape* interactShape = mInteractShape;
        interactShape->mPosition = mHandlePosition;
    }
}
