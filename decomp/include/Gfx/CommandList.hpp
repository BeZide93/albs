#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

// Commands that are recorded once in a frame and drawn for both eyes. It has two of the GPU's command lists: one is recorded while the other one is drawn.
// 0x48 bytes
class CommandList : public sead::IDisposer
{
public:
    CommandList(); // 002FEA9C
    ~CommandList(); // 002FEAFC
    void initialize(s32 size, s32 requestNum); // 002FE7B4
    u32** begin(); // 002FE9CC
    void end(); // 002FE86C
    void end(s32 jumpSize); // 002FEA3C
    void draw(); // 002FE918
    void clear(); // 002FE9A8

    u32* mCurrent; // 10
    u32* mStart; // 14
    u32* mBlockStart; // 18
    u32* mBlockSizeAddress; // 1C
    s32 mFirstBlockSize; // 20
    u32 mPreviousList; // 24
    u32 mLists[2]; // 28
    u32 mEnds[2]; // 30
    u32 mStarts[2]; // 38
    s32 mJumpSize; // 40
    u8 mIndex; // 44
    bool mIsInitialized; // 45
    bool mIsRecording; // 46
    bool mIsRecorded; // 47
};
