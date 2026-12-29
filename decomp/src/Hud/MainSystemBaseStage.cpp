#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/DungeonMap.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MainSystemBase.hpp"

void MainSystemBase::enterStage()
{
    InOutWidget* contents = mContents;
    if (contents) {
        DungeonMap* dungeonMap = mDungeonMap;
        if (contents != dungeonMap) {
            FieldMap* fieldMap = mFieldMap;
            if (contents == fieldMap) fieldMap->prepareStage();
        } else {
            dungeonMap->enterStage();
        }
    }
    updateBButtonIcon();
    mIconAnim.mLayout = mLayout;
    mIconAnim.mIndex = 0;
    mIconAnim.mMode = 0;
    mIconAnim.showLastFrame();
}
