#include "Menu/DungeonMap.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MainSystemBase.hpp"

void MainSystemBase::executeStepTutorialKinsta()
{

}

void MainSystemBase::disableMapTouchForKinsta()
{
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap && mContents == fieldMap) {
        fieldMap->disableTouchForKinsta();
        return;
    }
    DungeonMap* dungeonMap = mDungeonMap;
    if (!dungeonMap || mContents != dungeonMap) return;
    dungeonMap->disableTouch();
}
