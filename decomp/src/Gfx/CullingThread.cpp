#include "Gfx/CullingThread.hpp"

#include "Actor/ActorModel.hpp"
#include "Gfx/CullingMgrUnregister.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PartCullerSubmit.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/Startup.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_006D6C54[];
extern s32 sCullingIntervalGuard;
extern s64 sCullingInterval;
extern s32 data_0070B93C;

void PartCuller::cullAll(sead::CriticalSection* lock)
{
    s32 num = mNum;
    for (s32 i = 0; i < num; i++) {
        PartCullingEntry* partCullingEntry = (u32)mNum <= (u32)i ? mEntries : &mEntries[i];
        if (partCullingEntry->mIsUsed && partCullingEntry->mModel) {
            bool isReleased = partCullingEntry->mIsReleased;
            if (!isReleased) {
                if (lock) lock->lock();
                partCullingEntry->mLock.lock();
                partCullingEntry->mModel->cullParts(&partCullingEntry->mBounds, &partCullingEntry->mVisibleRuns, &partCullingEntry->mMatrix, this);
                s32 j = 0;
                s32 partNum = partCullingEntry->mPartNum;
                s32 nextPart = 0;
                while (partNum > nextPart) {
                    u8 runNum = partCullingEntry->mVisibleRuns.mParts[j].mNum;
                    *((u32)partCullingEntry->mPartNum > (u32)j ? &partCullingEntry->mIsPartHidden[j] : partCullingEntry->mIsPartHidden) = runNum == 0 ? 1 : 0;
                    j++;
                    partNum = partCullingEntry->mPartNum;
                    nextPart = j;
                }
                if (lock) lock->unlock();
                partCullingEntry->mLock.unlock();
            }
        }
    }
    mIsRequested = false;
    mIsDone = true;
}

void CullingMgr::cullOtherBuffer()
{
    mIndexLock.lock();
    s32 otherIndex = 1 - mBufferIndex;
    mIndexLock.unlock();
    PartCuller* partCuller = (PartCuller*)((u8*)this + (s16)otherIndex * (s16)0x1707 * 4 + 0x10);
    if (partCuller->mIsRequested && field<u8>(partCuller, 0x1609) != 0) {
        s32 modelNum = field<s32>(partCuller, 0x160C);
        for (s32 i = 0; i < modelNum; i++) {
            sead::Matrix34f* modelEntry = (u32)field<s32>(partCuller, 0x160C) <= (u32)i ? (sead::Matrix34f*)field<s32>(partCuller, 0x1614) : (sead::Matrix34f*)(field<s32>(partCuller, 0x1614) + (i * 7 << 3));
            if (field<u8>(modelEntry, 0x34) != 0 && field<s32>(modelEntry, 0x30) != 0) {
                u8 isReleased = field<u8>(modelEntry, 0x36);
                if (isReleased == 0) {
                    if (&mEntryLock) mEntryLock.lock();
                    field<u8>(modelEntry, 0x35) = ((ActorModel*)field<s32>(modelEntry, 0x30))->isInFrustum(modelEntry, (Frustum*)((u8*)partCuller + 0x158C)) ^ 1;
                    if (&mEntryLock) mEntryLock.unlock();
                }
            }
        }
        field<u8>(partCuller, 0x1609) = 0;
        field<u8>(partCuller, 0x1608) = 1;
        partCuller->cullAll(&mEntryLock);
        if (mIsThreaded) {
            mIndexLock.lock();
            field<s32>(partCuller, 0x5C18) = mFrame;
            mIndexLock.unlock();
        }
    }
}

void CullingThread::calc(s32 message)
{
    if (mIsEnabled) sCullingMgr->cullOtherBuffer();
    if ((sCullingIntervalGuard & 1) == 0 && __cxa_guard_acquire(&sCullingIntervalGuard) != 0) {
        s32 v4 = (s32&)sTicksPerSecond;
        s32 v5 = (s32)((s64)((u64)(u32)1 * (u32)v4));
        s32 v6 = data_0071545C * 1 + (v4 * 0 + (s32)(((s64)((u64)(u32)1 * (u32)v4)) >> 32));
        (s32&)sCullingInterval = (s32)(join(v5, v6) / join(0x3E8, 0));
        data_0070B93C = (s32)((join(v5, v6) / join(0x3E8, 0)) >> 32);
    }
    sead::Thread::sleep((s32&)sCullingInterval, data_0070B93C);
}

CullingThread::CullingThread()
    : sead::Thread("Culling", NULL, 16, 1, 0x7FFFFFFF, 0x1000, 32)
{
    mIsEnabled = false;
    unk18 = (s32)data_006D6C54;
    setCore(1);
}

CullingThread::~CullingThread()
{

}
