#include "Actor/Npc/NpcDressWoman.hpp"

#include "Types.hpp"

bool NpcDressWoman::updateTalkAction(s32 action)
{
    s32 flags;
    if (action == 0) {
        flags = mNpcFlags | 0x1000;
    } else {
        if (action != 1) return true;
        flags = mNpcFlags & ~0x1000;
    }
    mNpcFlags = flags;
    return true;
}

NpcDressWoman::~NpcDressWoman()
{

}
