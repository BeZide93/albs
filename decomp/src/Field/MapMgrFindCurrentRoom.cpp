#include "Field/MapMgrFindCurrentRoom.hpp"

#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Menu/MapMgr.hpp"
#include "Types.hpp"

MapRoom* MapMgr::findCurrentRoom()
{
    MapRooms* rooms = mRooms;
    if (rooms) {
        s16 currentRoom = rooms->mCurrentRoom;
        if (currentRoom >= 0 && rooms->mRoomNum > currentRoom) return &rooms->mRooms[currentRoom];
        rooms = NULL;
    }
    return (MapRoom*)rooms;
}
