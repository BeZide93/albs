#include "Hud/MainGameScene.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/ItemSelectBalloon.hpp"
#include "Menu/ItemSlideTutorial.hpp"
#include "Menu/MainSystemItemTutorial.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SelectWarpPoint.hpp"
#include "Types.hpp"

void MenuMgr::hideMessage()
{
    s16 index = mTopSlot.mIndex;
    if (index == 0) {
        ((MainSystemItemTutorial*)mTopSlot.mWindow)->hide();
        return;
    }
    if (index != 1) return;
    ((ItemSlideTutorial*)mTopSlot.mWindow)->close();
}

void MenuMgr::decideWarpPoint()
{
    if (func_0058DEF4() != 0 && (u16)mTopSlot.mIndex == 3) {
        LayoutWindow* window = mTopSlot.mWindow;
        if (window) ((SelectWarpPoint*)window)->decide();
    }
}

void MenuMgr::closeItemSelectBalloon()
{
    ItemSelectBalloon* itemSelectBalloon = mItemSelectBalloon;
    if (!itemSelectBalloon) return;
    itemSelectBalloon->requestClose();
}

void MenuMgr::closeMainGameScene()
{
    MainGameScene* mainGameScene = mMainGameScene;
    if (!mainGameScene) return;
    mainGameScene->requestClose();
    mMainGameScene->skipOut();
}
