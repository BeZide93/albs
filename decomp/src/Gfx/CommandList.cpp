#include "Gfx/CommandList.hpp"
#include "Gfx/Graphics.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFixedPoint.hpp"
#include "Heap/Arena.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

CommandList::CommandList()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    beginCommands(&mCurrent, NULL);
    mPreviousList = 0;
    mJumpSize = 0;
    mIndex = 0;
    mIsInitialized = false;
    mIsRecording = false;
    mIsRecorded = false;
    mEnds[0] = 0;
    mStarts[0] = 0;
    mEnds[1] = 0;
    mStarts[1] = 0;
    mLists[0] = 0;
    mLists[1] = 0;
}

CommandList::~CommandList()
{
    s32 list;
    bool v = mIsInitialized;
    if (v) {
        sGraphics->lockDrawContext();
        mIsInitialized = false;
        for (s32 i = 0; i < 2; i++) {
            list = mLists[i];
            nngxDeleteCmdlists(1, &list);
        }
        sGraphics->unlockDrawContext();
    }
}
