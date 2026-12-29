#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Types.hpp"

bool MenuMgr::isItemMenuOpen()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return (s32)mainSystemBase;
    return mainSystemBase->isItemMenuOpen();
}
