#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Menu/MapMgr.hpp"
#include "Types.hpp"

f32 MapMgr::getFloorHeight()
{
    f32 floorHeight;
    MapRooms* rooms = mRooms;
    if (rooms) {
        s16 currentRoom = rooms->mCurrentRoom;
        if (currentRoom >= 0) {
            MapRoom* mapRoom = &rooms->mRooms[currentRoom];
            if (mapRoom) {
                floorHeight = mapRoom->mFloorHeight;
                return floorHeight;
            }
        }
    }
    floorHeight = 0.0f;
    return floorHeight;
}
