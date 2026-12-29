#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool MapMgr::hasRails()
{
    s32 rooms = (s32)mRooms;
    if (rooms != 0) {
        rooms = field<s32>(rooms, 0x15B54);
        if (rooms != 0) rooms = 1;
    }
    return rooms;
}
