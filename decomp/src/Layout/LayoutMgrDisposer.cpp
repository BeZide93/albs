#include "Layout/LayoutMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/LayoutMgr.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

LayoutMgrDisposer::~LayoutMgrDisposer()
{
    if (this == sLayoutMgrDisposer) {
        sLayoutMgrDisposer = NULL;
        LayoutMgr* sLayoutMgr2 = sLayoutMgr;
        (((sead::IDisposer*)sLayoutMgr2))->~IDisposer();
        sLayoutMgr = NULL;
    }
}
