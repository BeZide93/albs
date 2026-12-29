#include "Menu/MenuMgr.hpp"
#include "Minigame/Stadium.hpp"
#include "Types.hpp"

bool MenuMgr::isStadiumClosed()
{
    Stadium* stadium = mStadium;
    return stadium && ((u8)stadium->mState != 0 || (u8)stadium->mNextState != 0) ? 0 : 1;
}
