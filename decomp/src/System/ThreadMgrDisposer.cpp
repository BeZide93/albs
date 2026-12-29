#include "System/ThreadMgrDisposer.hpp"

#include "Raw.hpp"
#include "System/HeapFunctions.hpp"
#include "System/ThreadMgr.hpp"
#include "Types.hpp"

sead::ThreadMgrDisposer::~ThreadMgrDisposer()
{
    if (this == sThreadMgrDisposer) {
        sThreadMgrDisposer = NULL;
        sead::ThreadMgr* sThreadMgr2 = sThreadMgr;
        vcall<void>(sThreadMgr2, 0x4);
        sThreadMgr = NULL;
    }
}
