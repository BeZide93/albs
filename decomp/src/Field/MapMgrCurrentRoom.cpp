#include "Field/MapMgrCurrentRoom.hpp"

#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Menu/MapMgr.hpp"
#include "Types.hpp"

MapRoom* MapMgr::getCurrentMapRoom()
{
    MapRooms* rooms = mRooms;
    if (rooms) {
        s16 currentRoom = rooms->mCurrentRoom;
        rooms = currentRoom < 0 ? NULL : (MapRooms*)&rooms->mRooms[currentRoom];
    }
    return (MapRoom*)rooms;
}
