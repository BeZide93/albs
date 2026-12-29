#pragma once

#include "Types.hpp"

class ContactInfo;
class MapRooms;

// 0x10 bytes, as far as is known
class MapRoomsContactDelegate
{
public:
    MapRoomsContactDelegate() {}
    MapRoomsContactDelegate(MapRooms* owner, bool (MapRooms::*function)(ContactInfo*)) : mOwner(owner) { (bool (MapRooms::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684B24 v00

    MapRooms* mOwner; // 4
    s32 mFunction[2]; // 8
};
