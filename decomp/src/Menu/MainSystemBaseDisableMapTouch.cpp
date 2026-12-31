#include "Menu/DungeonMap.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MainSystemBase.hpp"

void MainSystemBase::disableMapTouch()
{
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap && mContents == fieldMap) {
        fieldMap->disableTouch();
        return;
    }
    DungeonMap* dungeonMap = mDungeonMap;
    if (!dungeonMap || mContents != dungeonMap) return;
    dungeonMap->disableTouch();
}
