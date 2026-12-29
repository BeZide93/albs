#include "Layout/LayoutArchiveMgr.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void LayoutArchiveMgr::unload(s32 archive)
{
    s32* loadedIndex;
    if (archive == 2) return;
    GameResource** archiveSlot = &mArchives[safeIndex(archive, 0x11)];
    if (!*archiveSlot) return;
    mLoadedAccessor.mAccessors[archive] = NULL;
    s32 index = 0;
    if (mLoadedAccessor.mLoadedNum > 0) {
        s32 loadedNum = mLoadedAccessor.mLoadedNum;
        s32* loadedIndices = mLoadedAccessor.mLoadedIndices;
        for (;;) {
            if ((u32)loadedNum <= (u32)index) {
                loadedIndex = loadedIndices;
            } else {
                s32 loadedMax = mLoadedAccessor.mLoadedMax;
                s32 slot = mLoadedAccessor.mLoadedHead + index;
                if (loadedMax <= slot) slot -= loadedMax;
                loadedIndex = &loadedIndices[slot];
            }
            if (*loadedIndex == archive) break;
            index++;
            if (loadedNum <= index) goto L41;
        }
        if (loadedNum > 0 && index >= 0 && loadedNum > index) {
            if (loadedNum - 1 > index) {
                do {
                    s32 nextIndex = index + 1;
                    s32 loadedMax2 = mLoadedAccessor.mLoadedMax;
                    s32 loadedHead = mLoadedAccessor.mLoadedHead;
                    s32 destination = loadedHead + index;
                    if (loadedMax2 <= destination) destination -= loadedMax2;
                    s32 source = nextIndex + loadedHead;
                    if (loadedMax2 <= source) source -= loadedMax2;
                    s32* loadedIndices2 = mLoadedAccessor.mLoadedIndices;
                    index++;
                    loadedIndices2[destination] = loadedIndices2[source];
                } while (mLoadedAccessor.mLoadedNum - 1 > index);
            }
            mLoadedAccessor.mLoadedNum--;
        }
    }
L41:;
    mArchives[safeIndex(archive, 0x11)] = NULL;
}
