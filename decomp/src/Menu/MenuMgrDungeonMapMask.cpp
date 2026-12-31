#include "Menu/ItemSelectBalloon.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"

void MenuMgr::updateDungeonMapMask()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->updateDungeonMapMask();
}

void MenuMgr::decideItemSelectBalloon()
{
    ItemSelectBalloon* itemSelectBalloon = mItemSelectBalloon;
    if (!itemSelectBalloon) return;
    itemSelectBalloon->mDecideAnim.play(1.0f);
}
