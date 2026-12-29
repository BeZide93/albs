#include "Net/ShadowLinkRoomMessage.hpp"

#include "Actor/ShadowLinkRoom.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "Types.hpp"

// The name of the place where a Shadow Link is met; an unknown room counts as room 0.
bool getShadowLinkRoomMessage(MessageInfo* outMessage, s32 room)
{
    s32 wantedRoom = room;
    s32 found = 0;
    if ((u32)room >= 128) wantedRoom = 0;
    s32 i = found;
    do {
        if (sShadowLinkRooms[i].mRoom == wantedRoom) {
            found = i;
            break;
        }
        i++;
    } while (0x1D > i);
    return sMessageMgr->getMessage(outMessage, sCrossBoardMessageName, sShadowLinkRooms[found].mMessageLabel);
}
