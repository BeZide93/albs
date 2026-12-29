#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Menu/MapMgr.hpp"
#include "Types.hpp"

MapRoom* MapMgr::getRoom(s32 room)
{
    MapRooms* rooms = mRooms;
    if (rooms) rooms = (MapRooms*)&rooms->mRooms[room];
    return (MapRoom*)rooms;
}
