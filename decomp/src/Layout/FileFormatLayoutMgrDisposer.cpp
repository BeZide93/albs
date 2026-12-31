#include "Layout/FileFormatLayoutMgrDisposer.hpp"

#include "Layout/FileFormatLayoutMgr.hpp"
#include "Scene/TaskFileFormatCheck.hpp"
#include "Scene/TaskFileFormatCheckStates.hpp"
#include "Types.hpp"

FileFormatLayoutMgrDisposer::~FileFormatLayoutMgrDisposer()
{
    if (this == sFileFormatLayoutMgrDisposer) {
        sFileFormatLayoutMgrDisposer = NULL;
        FileFormatLayoutMgr* sFileFormatLayoutMgr2 = sFileFormatLayoutMgr;
        sFileFormatLayoutMgr2->vf00();
        sFileFormatLayoutMgr = NULL;
    }
}
