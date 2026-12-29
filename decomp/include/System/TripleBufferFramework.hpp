#pragma once

#include "Heap/HeapMgrInitialize.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class GameFrameworkCtrTriple; }

// The frame of a game that draws to one of three display buffers while the graphics chip is still busy with the frame before.
// 0x15c bytes, as far as is known
class sead::GameFrameworkCtrTriple : public sead::GameFrameworkCtr
{
public:
    SEAD_RTTI_OVERRIDE(sead::GameFrameworkCtrTriple, sead::GameFrameworkCtr);
    GameFrameworkCtrTriple(s32 a1); // 001097FC
    virtual void mainLoop(); // 0049AD58 v60
    virtual void procFrame(); // 0049A944 v64
    virtual void copyTopToDisplay(); // 0049AAC8 v70
    virtual void copyBottomToDisplay(); // 0049AA90 v74
    virtual void swapDisplayBuffers(); // 0049AB00 v78
    virtual void waitForVSync(); // 0049ABAC v7C
    virtual s32 vf84() { return 0; } // never called: not in the game, v84
    virtual s32 vf88() { return 0; } // never called: not in the game, v88
    virtual void onCmdlistDone(s32 a0); // 0049AD40 v8C

    s32 mCmdlists[2]; // 128
    s32 mTopTripleBuffers[3]; // 130
    s32 mBottomTripleBuffers[3]; // 13C
    s32 mCmdlistIndex; // 148
    s32 mFrameNum; // 14C
    sead::TickTime mCmdlistDoneTick; // 150
    u8 unk158; // 158
    u8 unk159[0x3];
};

void onCmdlistDone(s32 a0); // 0049AD24
