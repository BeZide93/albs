#include "Layout/FileSelectLayoutMgrDisposer.hpp"

#include "Layout/FileSelectLayoutMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Types.hpp"

FileSelectLayoutMgrDisposer::~FileSelectLayoutMgrDisposer()
{
    if (this == sFileSelectLayoutMgrDisposer) {
        sFileSelectLayoutMgrDisposer = NULL;
        FileSelectLayoutMgr* sFileSelectLayoutMgr2 = sFileSelectLayoutMgr;
        sFileSelectLayoutMgr2->~FileSelectLayoutMgr();
        sFileSelectLayoutMgr = NULL;
    }
}
