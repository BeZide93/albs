#include "Resource/GameResourceMgrPushHeaps.hpp"

#include "Heap/ExpHeap.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_00712540[];
extern u8 data_00712544[];
extern u8 data_007967F4[];
extern u8 data_007967FC[];
extern u8 data_00796804[];
extern u8 data_00796814[];
extern u8 data_0079681C[];
extern u8 data_00796824[];

void GameResourceMgr::pushHeaps(s32 level)
{
    s32 v3;
    s32 level2;
    if (((s32&)data_00712544 & 1) != 0) {
        if (((s32&)data_00712540 & 1) != 0) goto L3C;
    } else {
        s32 v = __cxa_guard_acquire((s32*)data_00712544);
        if (v == 0) {
            if (((s32&)data_00712540 & 1) != 0) goto L3C;
        } else {
            new ((void*)sResourceHeapNames) sead::SafeString("Res:Root");
            new ((void*)data_007967F4) sead::SafeString("Res:Game");
            new ((void*)data_007967FC) sead::SafeString("Res:Course");
            new ((void*)data_00796804) sead::SafeString("Res:StageHead");
            if (((s32&)data_00712540 & 1) != 0) goto L3C;
        }
    }
    v3 = __cxa_guard_acquire((s32*)data_00712540);
    if (v3 != 0) {
        new ((void*)sDebugHeapNames) sead::SafeString("Dbg:Root");
        new ((void*)data_00796814) sead::SafeString("Dbg:Game");
        new ((void*)data_0079681C) sead::SafeString("Dbg:Course");
        new ((void*)data_00796824) sead::SafeString("Dbg:StageHead");
    }
L3C:;
    if (mLevel >= level || level == 0) return;
    do {
        s32 v5 = mLevel + 1;
        mLevel = v5;
        ResourceLevel* resourceLevel = &mLevels[safeIndex(v5, 7)];
        resourceLevel->mHeap = sead::ExpHeap::tryCreate(0, sResourceHeapNames[v5], mCurrentHeap, 1, false);
        resourceLevel->mSubHeap = NULL;
        resourceLevel->mArchiveHeap = NULL;
        resourceLevel->mResources.mPtrNum = 0;
        level2 = mLevel;
        mCurrentHeap = mLevels[safeIndex(level2, 7)].mHeap;
        mCurrentResources = &mLevels[safeIndex(level2, 7)].mResources;
    } while (level2 < level);
    mVramHeaps->push(level);
}
