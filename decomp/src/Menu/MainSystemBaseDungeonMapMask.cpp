#include "Menu/DungeonMap.hpp"
#include "Menu/MainSystemBase.hpp"

void MainSystemBase::updateDungeonMapMask()
{
    DungeonMap* dungeonMap = mDungeonMap;
    if (!dungeonMap || mContents != dungeonMap) return;
    dungeonMap->updateMask();
}
