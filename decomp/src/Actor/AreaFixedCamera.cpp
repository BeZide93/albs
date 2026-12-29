#include "Actor/AreaFixedCamera.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionShape.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

bool AreaFixedCamera::isInRange()
{
    return Actor::isInRange();
}

void AreaFixedCamera::calc()
{
    if (!mHasCalculated) mHasCalculated = true;
}

AreaFixedCamera::AreaFixedCamera(ActorParam* param)
    : Actor(param)
{
    s32 b48[12];
    f32 x;
    void* rail;
    mHasCalculated = false;
    mShape = createShape(0);
    mActorNum = 0;
    mActorPlacementIds = NULL;
    if (mRailCount == 0) {
        f32 offsetX = (f32)mArgs[0];
        f32 offsetY = (f32)mArgs[1];
        f32 offsetZ = (f32)mArgs[2];
        if (mLinkCount == 0) {
            field<f32>(b48, 0x20) = offsetX;
            field<f32>(b48, 0x24) = offsetY;
            field<f32>(b48, 0x28) = offsetZ;
            sead::Vector3f* vector3f = &mShape->mPosition;
            ((sead::Vector3f*)((s32)b48 + 0x14))->setDiv(*(sead::Vector3f*)((s32)b48 + 32), 100.0f);
            copy<3>(b48, (void*)((s32)b48 + 0x14));
            mCameraPosition.setAdd(*vector3f, *(sead::Vector3f*)b48);
            mCameraPosition.y = mCameraPosition.y - field<f32>(mShape, 0x5C) * 0.5f;
        } else {
            field<f32>(b48, 0x10) = offsetX;
            field<f32>(b48, 0x14) = offsetY;
            field<f32>(b48, 0x18) = offsetZ;
            ((sead::Vector3f*)((s32)b48 + 0x1C))->setDiv(*(sead::Vector3f*)((s32)b48 + 16), 100.0f);
            copy<3>(&mCameraPosition, (void*)((s32)b48 + 0x1C));
            mActorPlacementIds = (s32*)operator new[](mLinkCount << 2);
            for (s32 i = 0; mLinkCount > i; i++) {
                s16 links = param->mLinks[i * 3];
                if (links > 0) {
                    mActorPlacementIds[mActorNum] = links;
                    mActorNum++;
                }
            }
        }
    } else {
        s32 railIndex = mRailIndex;
        s32 railPointIndex = mRailPointIndex;
        MapMgr* sMapMgr2 = sMapMgr;
        bool hasRails = sMapMgr2->hasRails();
        if ((hasRails ^ 1) == 0) {
            sead::PtrArrayImpl* rails = sMapMgr2->getRails();
            if ((u32)rails->mPtrNum > (u32)railIndex) {
                rail = rails->mPtrs[railIndex];
                goto L27;
            }
        }
        rail = NULL;
    L27:;
        s32 points = field<s32>(rail, 0x28);
        s32 point = points != 0 && (u32)field<s32>(rail, 0x20) > (u32)railPointIndex ? field<s32>(points, railPointIndex * 4) : 0;
        mCameraPosition.x = field<f32>(point, 0x18);
        mCameraPosition.y = field<f32>(point, 0x1C);
        mCameraPosition.z = field<f32>(point, 0x20);
    }
    mShape->update();
}

AreaFixedCamera::~AreaFixedCamera()
{

}
