#include "Resource/ResourceMgrDisposer.hpp"

#include "Resource/ResourceFactory.hpp"
#include "Resource/ResourceMgr.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

sead::ResourceMgrDisposer::~ResourceMgrDisposer()
{
    if (this != sResourceMgrDisposer) return;
    sResourceMgrDisposer = NULL;
    sead::ResourceMgr* mgr = sResourceMgr;
    if (mgr->mNullResourceFactory != NULL) {
        delete mgr->mNullResourceFactory;
        mgr->mNullResourceFactory = NULL;
    }
    sResourceMgr = NULL;
}
