#include "Resource/GameResourceMgrStage.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Raw.hpp"
#include "Resource/ArchiveResource.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

ArchiveResource* GameResourceMgr::loadStageArchive(GameLoadArg* arg, bool isCancelable)
{
    GameLoadArg loadArg;
    ArchiveResource* archiveResource;
    s32 otherLevel = 5 - mStageSide;
    sead::Heap* heap = mLevels[safeIndex(otherLevel, 7)].mHeap;
    heap->freeAll();
    sead::ExpHeap* newArchiveHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("ArcHeap"), mLevels[safeIndex(otherLevel, 7)].mHeap, 1, false);
    mLevels[safeIndex(otherLevel, 7)].mArchiveHeap = newArchiveHeap;
    field<s32>(&loadArg, 0x0) = (s32)data_006F5988;
    loadArg.mPath.mStringTop = arg->mPath.mStringTop;
    loadArg.mInstanceHeap = arg->mInstanceHeap;
    loadArg.mLoadDataHeap = arg->mLoadDataHeap;
    loadArg.mInstanceAlignment = arg->mInstanceAlignment;
    loadArg.mLoadDataAlignment = arg->mLoadDataAlignment;
    loadArg.mLoadDataBuffer = arg->mLoadDataBuffer;
    loadArg.mLoadDataBufferSize = arg->mLoadDataBufferSize;
    loadArg.mFactory = arg->mFactory;
    loadArg.mDevice = arg->mDevice;
    loadArg.mDivSize = arg->mDivSize;
    field<s32>(&loadArg, 0x2C) = (s32)data_006F5988;
    loadArg.mFolder.mStringTop = arg->mFolder.mStringTop;
    loadArg.mLevel = (u8)arg->mLevel;
    loadArg.mArchive = (u8)arg->mArchive;
    loadArg.unk36 = arg->unk36;
    loadArg.mCopiesData = arg->mCopiesData;
    bool isUnlisted = arg->mIsUnlisted;
    loadArg.mLoadDataHeap = newArchiveHeap;
    loadArg.mInstanceHeap = newArchiveHeap;
    loadArg.mIsUnlisted = isUnlisted;
    if (!isCancelable) {
        archiveResource = loadArchive(&loadArg, mCurrentHeap);
    } else {
        mIsCancelRequested = false;
        archiveResource = loadArchiveCancelable(&loadArg);
    }
    ArchiveResource* archive = archiveResource;
    if (archive) {
        archiveResource->mName.copy(arg->mPath);
        archive->mLevel = 3;
        archive->mKind = 4;
        sead::Heap* archiveHeap = mLevels[safeIndex(otherLevel, 7)].mArchiveHeap;
        archiveHeap->adjust();
        mLevels[safeIndex(otherLevel, 7)].mSubHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("Sub"), mLevels[safeIndex(otherLevel, 7)].mHeap, 1, false);
    }
    return archive;
}

void GameResourceMgr::switchStageHeap()
{
    s32 oldSide = mStageSide;
    s32 newLevel = 1 - oldSide + 4;
    mStageSide = 1 - oldSide;
    mLevel = newLevel;
    mCurrentHeap = mLevels[safeIndex(newLevel, 7)].mHeap;
    s32 level = mLevel;
    mCurrentResources = &mLevels[safeIndex(level, 7)].mResources;
    s32 level2 = mLevel;
    mCurrentHeap = mLevels[safeIndex(level2, 7)].mSubHeap;
    sead::PtrArrayImpl* oldResources = &mLevels[safeIndex(oldSide + 4, 7)].mResources;
    sead::Heap* reloadHeap = mLevels[6].mHeap;
    reloadHeap->freeAll();
    s32 ptrNum = oldResources->mPtrNum;
    for (s32 i = 0; ptrNum > i; i++) {
        void* resource = (u32)ptrNum > (u32)i ? oldResources->mPtrs[i] : NULL;
        vcall<void>(resource, 0x1C, (s32)reloadHeap);
        ptrNum = oldResources->mPtrNum;
    }
    mVramHeaps->pop(3);
    mVramHeaps->push(3);
}

sead::Heap* GameResourceMgr::resetLinkAnimHeap()
{
    sead::Heap* heap = mLinkAnimLevel.mHeap;
    heap->freeAll();
    return mLinkAnimLevel.mHeap;
}
