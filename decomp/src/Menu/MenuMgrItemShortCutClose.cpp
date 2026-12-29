#include "Hud/MainGameScene.hpp"
#include "Menu/MenuMgr.hpp"

void MenuMgr::onItemShortCutClose()
{
    MainGameScene* mainGameScene = mMainGameScene;
    if (mainGameScene) mainGameScene->mGaugeFlags &= ~1;
}
