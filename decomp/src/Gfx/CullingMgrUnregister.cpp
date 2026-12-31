#include "Gfx/CullingMgrUnregister.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PartCullerSubmit.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "Types.hpp"

void CullingMgr::unregisterParts(s32 index)
{
    s32 i = 0;
    s32 v = i;
    do {
        CullingBuffer* cullingBuffer = &mBuffers[i];
        s32 num = cullingBuffer->mParts.mNum;
        PartCullingEntry* entries = cullingBuffer->mParts.mEntries;
        if ((u32)num > (u32)index) entries = &entries[index];
        if (entries->mIsUsed) {
            PartCullingEntry* entries2 = cullingBuffer->mParts.mEntries;
            if ((u32)num > (u32)index) entries2 = &entries2[index];
            sead::CriticalSection* entryLock = &entries2->mLock;
            entries2->mLock.lock();
            PartCullingEntry* entries3 = cullingBuffer->mParts.mEntries;
            if ((u32)cullingBuffer->mParts.mNum > (u32)index) entries3 = &entries3[index];
            entries3->mIsReleased = true;
            PartCullingEntry* entries4 = cullingBuffer->mParts.mEntries;
            if ((u32)cullingBuffer->mParts.mNum > (u32)index) entries4 = &entries4[index];
            entries4->mIsUsed = v;
            entryLock->unlock();
        }
        i++;
    } while (i < 2);
}
