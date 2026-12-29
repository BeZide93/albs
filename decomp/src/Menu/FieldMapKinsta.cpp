#include "Menu/FieldMapKinsta.hpp"

#include "Layout/InOutWidget.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MapKinStaButton.hpp"
#include "Menu/MenuMgr.hpp"

void FieldMap::executeKinsta()
{
    MenuMgr* sMenuMgr2 = sMenuMgr;
    if (!mIsWarpRequested) {
        if (sMenuMgr2->isKinStaWindowClosed() && (sMenuMgr->isItemSelectionDone() || mIsDisabledForKinsta) && sMenuMgr->isItemTutorialClosed() && sMenuMgr->isCollectMenuClosed()) sMenuMgr->openKinStaWindow();
        MapKinStaButton* kinStaButton = mKinStaButton;
        if ((kinStaButton->mIsToggled || !kinStaButton->mIsOn) && sMenuMgr->isItemSelectionDone() && sMenuMgr->isFieldMapReady()) mStateMachine.change(cState_EndKinsta);
    } else {
        if (sMenuMgr2->isWarpChoicesClosed()) sMenuMgr->openWarpMap();
        mStateMachine.change(cState_SwitchWarp);
    }
}
