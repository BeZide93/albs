#include "Menu/ItemLevel.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Types.hpp"

// 0 if the player doesn't have it.
s32 getItemLevel(s32 item)
{
    PlayerMgr* playerMgr = sPlayerMgr;
    if (playerMgr) {
        switch (item - 2) {
        case 0:
            return playerMgr->getItemLevel(2);
        case 1:
            return playerMgr->getItemLevel(3);
        case 2:
            return playerMgr->getItemLevel(4);
        case 3:
            return playerMgr->getItemLevel(5);
        case 4:
            return playerMgr->getItemLevel(6);
        case 5:
            return playerMgr->getItemLevel(7);
        case 6:
            return playerMgr->getItemLevel(8);
        case 7:
            return playerMgr->getItemLevel(9);
        case 8:
            return playerMgr->getItemLevel(0xA);
        case 9:
            return playerMgr->getItemLevel(0xB);
        case 10:
            return playerMgr->getItemLevel(0xC);
        case 11:
            return playerMgr->getItemLevel(0xD);
        case 12:
            return playerMgr->getItemLevel(0xE);
        case 14:
            return playerMgr->getItemLevel(16);
        case 15:
            return playerMgr->getItemLevel(0x11);
        case 16:
            return playerMgr->getItemLevel(0x12);
        case 17:
            return playerMgr->getItemLevel(0x13);
        case 18:
            return playerMgr->getItemLevel(0x14);
        case 19:
            return playerMgr->getItemLevel(0x15);
        case 20:
            return playerMgr->getItemLevel(0x16);
        case 13: default:
            playerMgr = NULL;
            break;
        }
    }
    return (s32)playerMgr;
}
