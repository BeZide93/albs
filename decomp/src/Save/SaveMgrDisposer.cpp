#include "Save/SaveMgrDisposer.hpp"

#include "Save/FileOutputStream.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

SaveMgrDisposer::~SaveMgrDisposer()
{
    if (this == sSaveMgrDisposer) {
        sSaveMgrDisposer = NULL;
        sSaveMgr = NULL;
    }
}
