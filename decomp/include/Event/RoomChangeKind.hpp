#pragma once

#include "Types.hpp"

enum RoomChangeKind : u8
{
    cRoomChangeKind_None = 0,
    cRoomChangeKind_Next = 1,
    cRoomChangeKind_Floor = 2,
    cRoomChangeKind_NextStage = 3,
    cRoomChangeKind_FloorScaled = 4,
    cRoomChangeKind_Menu = 5,
};
