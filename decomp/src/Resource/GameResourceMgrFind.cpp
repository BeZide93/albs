#include "Resource/GameResourceMgrFind.hpp"

#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ArchiveResource.hpp"
#include "Resource/ArchiveResourceFactory.hpp"
#include "Resource/DirectResource.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/FileHandle.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/SZSDecompressor.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

// With level -1 it starts at the current level and goes on with those below.
GameResource* GameResourceMgr::find(const sead::SafeString& path, s32 level)
{
    GameResourceMgr* self = this;
    const sead::SafeString* path_ = &path;
    GameResourceMgr* gameResourceMgr;
    sead::SafeString* safeString;
    void* resource;
    for (;;) {
        gameResourceMgr = self;
        safeString = (sead::SafeString*)path_;
        s32 searchedLevel = level != -1 ? level : (s8)gameResourceMgr->mLevel;
        resource = NULL;
        if (searchedLevel == 7) break;
        ResourceLevel* resourceLevel3 = &gameResourceMgr->mLevels[safeIndex(searchedLevel, 7)];
        if (resourceLevel3->mResources.mPtrNum != 0) {
            ResourceLevel* resourceLevel4 = &gameResourceMgr->mLevels[safeIndex(searchedLevel, 7)];
            s32 k = 0;
            if (resourceLevel4->mResources.mPtrNum > 0) {
                for (;;) {
                    s32 difference = compareResourceName((GameResource*)resourceLevel4->mResources.mPtrs[k], *safeString);
                    if (difference == 0) break;
                    k++;
                    if (resourceLevel4->mResources.mPtrNum <= k) {
                        resource = NULL;
                        goto L2B;
                    }
                }
                resource = resourceLevel4->mResources.mPtrs[k];
                if (resource) return (GameResource*)resource;
            }
        L2B:;
            if (searchedLevel != 1) {
                if (searchedLevel != 2) {
                    if (searchedLevel != 4 && searchedLevel != 5) return (GameResource*)resource;
                    level = 2;
                    if (gameResourceMgr->mLevels[2].mResources.mPtrNum != 0) goto L36;
                }
                level = 1;
                if (gameResourceMgr->mLevels[1].mResources.mPtrNum != 0) goto L36;
            }
            level = 0;
            if (gameResourceMgr->mLevels[0].mResources.mPtrNum == 0) return (GameResource*)resource;
        L36:;
            path_ = safeString;
            self = gameResourceMgr;
            continue;
        }
        return (GameResource*)resource;
    }
    s32 levelIndex = 0;
    for (;;) {
        ResourceLevel* resourceLevel = &gameResourceMgr->mLevels[safeIndex(levelIndex, 7)];
        if (resourceLevel->mResources.mPtrNum != 0) {
            ResourceLevel* resourceLevel2 = &gameResourceMgr->mLevels[safeIndex(levelIndex, 7)];
            s32 j = 0;
            if (resourceLevel2->mResources.mPtrNum > 0) {
                for (;;) {
                    s32 difference2 = compareResourceName((GameResource*)resourceLevel2->mResources.mPtrs[j], *safeString);
                    if (difference2 == 0) break;
                    j++;
                    if (resourceLevel2->mResources.mPtrNum <= j) goto L57;
                }
                resource = resourceLevel2->mResources.mPtrs[j];
                if (resource) return (GameResource*)resource;
                goto L58;
            }
        L57:;
            resource = NULL;
        }
    L58:;
        levelIndex++;
        if (levelIndex >= 7) return (GameResource*)resource;
    }
}

ArchiveResource* GameResourceMgr::loadArchive(GameLoadArg* arg, sead::Heap* workHeap)
{
    enum { cDefaultWorkSize = 0x50000, cWorkAlignment = 128, cReservedSize = 0x381 };
    sead::Heap* const cUnchanged = (sead::Heap*)1;

    GameLoadArg loadArg = *arg;

    // The buffer for unpacking: what the heap for it has left, or a small one.
    u32 workSize = cDefaultWorkSize;
    u8* workBuffer = NULL;
    if (workHeap != NULL) {
        u32 freeSize = (workHeap->getMaxAllocatableSize(cWorkAlignment) - cReservedSize) & ~(cWorkAlignment - 1);
        if (freeSize > cDefaultWorkSize) {
            workSize = freeSize;
            workBuffer = new (workHeap, -cWorkAlignment) u8[workSize];
        }
    }
    if (workSize == cDefaultWorkSize) workBuffer = new (loadArg.mInstanceHeap, -cWorkAlignment) u8[workSize];

    sead::SZSDecompressor decompressor(workSize, workBuffer);
    ArchiveResourceFactory factory;
    factory.mListNode.mPrev = NULL;
    factory.mListNode.mNext = NULL;
    factory.mListObject = &factory;
    factory.mList = 0;
    loadArg.mFactory = &factory;

    mCriticalSection.lock();
    sead::Heap* previousHeap = loadArg.mInstanceHeap != NULL ? sHeapMgr->setCurrentHeap(loadArg.mInstanceHeap) : cUnchanged;
    ArchiveResource* archive = sead::DynamicCast<ArchiveResource>(sResourceMgr->tryLoad(&loadArg, "sharc", &decompressor));
    deleteObject(workBuffer);
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    mCriticalSection.unlock();
    return archive;
}

// Reads and unpacks piece by piece, so that it can stop while less than 30% are done.
ArchiveResource* GameResourceMgr::loadArchiveCancelable(GameLoadArg* arg)
{
    s32 fileHandle[21];
    sead::SZSDecompContext decompContext;
    new (fileHandle) sead::IDisposer();
    field<s32>(fileHandle, 0x10) = 0;
    field<s32>(fileHandle, 0x14) = 0;
    field<s32>(fileHandle, 0x0) = (s32)data_006F4EA8;
    field<s32>(fileHandle, 0x38) = 0;
    if (!mFileDevice->tryOpen((sead::FileHandle*)fileHandle, arg->mPath, 0, 0)) {
        field<s32>(fileHandle, 0x0) = (s32)data_006F4EA8;
        sead::FileDevice* fileDevice = (sead::FileDevice*)field<s32>(fileHandle, 0x14);
        if (fileDevice) fileDevice->tryClose((sead::FileHandle*)fileHandle);
        (((sead::IDisposer*)(sead::IDisposer*)fileHandle))->sead::IDisposer::~IDisposer();
        return NULL;
    }
    void* readBuffer = operator new[](0x25800, arg->mInstanceHeap, -0x80);
    field<s32>(fileHandle, 0x50) = (s32)readBuffer;
    sead::Heap* loadDataHeap = arg->mLoadDataHeap;
    void* archive = NULL;
    u32 readSize = ((sead::FileHandle*)fileHandle)->read((u8*)readBuffer, 0x25800);
    u32 rawSize = sead::SZSDecompressor::getDecompSize((void*)field<s32>(fileHandle, 0x50));
    sead::SZSDecompressor::getDecompAlignment((void*)field<s32>(fileHandle, 0x50));
    if (!mIsCancelRequested) {
        s32 allocSize = (s32)rawSize + 0x7F & ~0x7F;
        field<s32>(fileHandle, 0x3C) = allocSize;
        void* rawData = operator new[](allocSize, loadDataHeap, 128);
        field<s32>(fileHandle, 0x44) = (s32)rawData;
        decompContext.initialize(rawData);
        u32 totalRead = readSize;
        decompContext.mForceDestCount = rawSize;
        if ((s32)totalRead != 0) {
            for (;;) {
                if (mIsCancelRequested && (f32)(u32)totalRead / (f32)(u32)rawSize < 0.3f) goto L6B;
                s32 bytesLeft = sead::SZSDecompressor::streamDecomp(&decompContext, (void*)field<s32>(fileHandle, 0x50), readSize);
                if (bytesLeft == 0) break;
                if (bytesLeft < 0 || (mIsCancelRequested && (f32)(u32)totalRead / (f32)(u32)rawSize < 0.3f)) goto L6B;
                readSize = ((sead::FileHandle*)fileHandle)->read((u8*)field<s32>(fileHandle, 0x50), 0x25800);
                totalRead += readSize;
                if ((s32)readSize == 0) goto L6B;
            }
            archive = new (arg->mInstanceHeap, 4) ArchiveResource();
            ((sead::DirectResource*)((u8*)archive + 0x10))->create((u8*)field<s32>(fileHandle, 0x44), rawSize, field<s32>(fileHandle, 0x3C), true, arg->mInstanceHeap);
            goto L81;
        }
    L6B:;
        deleteObject((void*)field<s32>(fileHandle, 0x44));
    }
L81:;
    deleteObject((void*)field<s32>(fileHandle, 0x50));
    mIsCancelRequested = false;
    field<s32>(fileHandle, 0x0) = (s32)data_006F4EA8;
    sead::FileDevice* fileDevice2 = (sead::FileDevice*)field<s32>(fileHandle, 0x14);
    if (fileDevice2) fileDevice2->tryClose((sead::FileHandle*)fileHandle);
    (((sead::IDisposer*)(sead::IDisposer*)fileHandle))->sead::IDisposer::~IDisposer();
    return (ArchiveResource*)archive;
}

void GameResourceMgr::resetSceneHeap()
{
    popHeaps(1);
    pushHeaps(1);
    mGetItemLevel.mHeap = sead::ExpHeap::tryCreate(0xF000, sead::SafeString("Res:Get"), mCurrentHeap, 1, false);
    mGetItemLevel.mResources.mPtrNum = 0;
    mPlayerItemLevel.mHeap = sead::ExpHeap::tryCreate(0xB4000, sead::SafeString("Res:PlayerItem"), mCurrentHeap, 1, false);
    mPlayerItemLevel.mResources.mPtrNum = 0;
    mLinkAnimLevel.mHeap = sead::ExpHeap::tryCreate(0x18000, sead::SafeString("Res:LinkAnm2"), mCurrentHeap, 1, false);
    mLinkAnimLevel.mResources.mPtrNum = 0;
}
