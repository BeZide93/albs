#include "Layout/LayoutArchiveMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/Util/IAllocator.hpp"
#include "Resource/ResourceFactory.hpp"
#include "Types.hpp"

nw::font::RectDrawer::~RectDrawer()
{
    if (mIsOwnBuffer) {
        void* buffer = mBuffer;
        mIsOwnBuffer = false;
        finalize();
        if (buffer) nw::lyt::freeDeviceMemory(buffer);
    }
    if (mIsInitialized) finalize();
}

void nw::lyt::freeDeviceMemory(void* p)
{
    nw::os::IAllocator* sLayoutDeviceAllocator2 = sLayoutDeviceAllocator;
    sLayoutDeviceAllocator2->free(p);
}

void nw::font::RectDrawer::finalize()
{
    if (mIsInitialized) {
        mBuffer = NULL;
        mIsInitialized = false;
    }
}

LayoutArchiveMgrDisposer::~LayoutArchiveMgrDisposer()
{
    if (this == sLayoutArchiveMgrDisposer) {
        sLayoutArchiveMgrDisposer = NULL;
        LayoutArchiveMgr* sLayoutArchiveMgr2 = sLayoutArchiveMgr;
        (((sead::ResourceFactory*)&sLayoutArchiveMgr2->mFactory))->sead::ResourceFactory::~ResourceFactory();
        sLayoutArchiveMgr2->mRectDrawer.~RectDrawer();
        sLayoutArchiveMgr = NULL;
    }
}
