#include "Cutscene/DemoMgrDisposer.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

DemoMgrDisposer::~DemoMgrDisposer()
{
    if (this == sDemoMgrDisposer) {
        sDemoMgrDisposer = NULL;
        DemoMgr* sDemoMgr2 = sDemoMgr;
        (((sead::IDisposer*)sDemoMgr2))->~IDisposer();
        sDemoMgr = NULL;
    }
}
