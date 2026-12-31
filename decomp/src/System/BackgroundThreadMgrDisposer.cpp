#include "System/BackgroundThreadMgrDisposer.hpp"

#include "Resource/BackgroundLoadRequest.hpp"
#include "Scene/TaskStage.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

BackgroundThreadMgrDisposer::~BackgroundThreadMgrDisposer()
{
    if (this == sBackgroundThreadMgrDisposer) {
        sBackgroundThreadMgrDisposer = NULL;
        sBackgroundThreadMgr->mCriticalSection.~CriticalSection();
        sBackgroundThreadMgr = NULL;
    }
}
