#include "System/SleepMgrDisposer.hpp"

#include "Save/FileOutputStream.hpp"
#include "Types.hpp"

SleepMgrDisposer::~SleepMgrDisposer()
{
    if (this == sSleepMgrDisposer) {
        sSleepMgrDisposer = NULL;
        sSleepMgr = NULL;
    }
}
