#include "Menu/MenuMgrDisposer.hpp"

#include "Layout/InOutWidget.hpp"
#include "Menu/MenuMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

MenuMgrDisposer::~MenuMgrDisposer()
{
    if (this == sMenuMgrDisposer) {
        sMenuMgrDisposer = NULL;
        MenuMgr* sMenuMgr2 = sMenuMgr;
        sMenuMgr2->vf00();
        sMenuMgr = NULL;
    }
}
