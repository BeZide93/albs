#include "Actor/Object/ObjWinder.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Types.hpp"

// Finds the rooms behind the placement numbers that each room is linked to, in both directions.
void MapRooms::linkRooms()
{
    for (s32 i = 0; mRoomNum > i; i++) {
        MapRoom* mapRoom = &mRooms[i];
        for (s32 j = 0; j < 0x60; j++) {
            s16 links = mapRoom->mParam.mLinks[j * 3];
            if (links <= 0) break;
            s32 roomNum = mRoomNum;
            s32 k = 0;
            if (roomNum > 0) {
                while (k == i || mRooms[k].mParam.mPlacementId != links) {
                    k++;
                    if (roomNum <= k) goto L3C;
                }
                s32 ptrNum = mapRoom->mLinkedRooms.mPtrNum;
                MapRoom* mapRoom2 = &mRooms[k];
                if (ptrNum < mapRoom->mLinkedRooms.mPtrNumMax) {
                    mapRoom->mLinkedRooms.mPtrs[ptrNum] = mapRoom2;
                    mapRoom->mLinkedRooms.mPtrNum++;
                }
                s32 ptrNum2 = mapRoom2->mShownRooms.mPtrNum;
                if (ptrNum2 < mapRoom2->mShownRooms.mPtrNumMax) {
                    mapRoom2->mShownRooms.mPtrs[ptrNum2] = mapRoom;
                    mapRoom2->mShownRooms.mPtrNum++;
                }
            }
        L3C:;
        }
    }
}

void MapRooms::addRoom(ActorParam* param)
{
    f32 z;
    f32 y = param->mScale.y;
    f32 halfDepth = param->mScale.z * 0.5f;
    f32 halfWidth = param->mScale.x * 0.5f;
    f32 centerY = param->mPosition.y + y * 0.5f;
    f32 halfHeight = y * 0.5f;
    z = param->mPosition.z;
    s16 roomIndex = param->mArgs[0];
    f32 centerX = param->mPosition.x;
    MapRoom* mapRoom = (MapRoom*)((u8*)this + (s16)roomIndex * (s16)0x143 * 4 + 0x183C);
    mapRoom->mMinX = centerX - halfWidth;
    mapRoom->mFloorHeight = centerY - halfHeight;
    mapRoom->mMinZ = z - halfDepth;
    mapRoom->mMax.x = centerX + halfWidth;
    mapRoom->mMax.y = centerY + halfHeight;
    mapRoom->mMax.z = z + halfDepth;
    mapRoom->setParam(param);
    s32 roomNum = mRoomNum;
    if (roomNum <= roomIndex + 1) roomNum = roomIndex + 1;
    mRoomNum = roomNum;
}
