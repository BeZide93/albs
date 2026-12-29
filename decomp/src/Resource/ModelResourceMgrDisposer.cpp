#include "Resource/ModelResourceMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Resource/ResourceFactory.hpp"
#include "Types.hpp"

ModelResourceMgrDisposer::~ModelResourceMgrDisposer()
{
    if (this == sModelResourceMgrDisposer) {
        sModelResourceMgrDisposer = NULL;
        ModelResourceMgr* sModelResourceMgr2 = sModelResourceMgr;
        sModelResourceMgr2->mCopyLock.~CriticalSection();
        (((sead::ResourceFactory*)&sModelResourceMgr2->mTextureFactory))->sead::ResourceFactory::~ResourceFactory();
        (((sead::ResourceFactory*)&sModelResourceMgr2->mModelFactory))->sead::ResourceFactory::~ResourceFactory();
        sModelResourceMgr = NULL;
    }
}
