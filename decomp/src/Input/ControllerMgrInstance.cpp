#include "Input/ControllerMgrInstance.hpp"

#include "Input/ControllerMgr.hpp"

void sead::ControllerMgr::setInstance()
{
    if (!sControllerMgr) {
        sControllerMgr = this;
        mIsInstance = true;
    }
}
