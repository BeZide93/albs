#pragma once

#include "Gfx/RenderStateCommands.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Library/GxMemoryArea.hpp"
#include "Library/GxMemoryUse.hpp"
#include "Raw.hpp"
#include "System/GameFramework.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_006005BC;
struct S_C_006F6D28_124;
namespace nngx { class Displaybuffer; }
namespace sead { class DefaultGfxMemoryMgrCtr; }
namespace sead { class FrameBuffer; }
namespace sead { class GameFrameworkCtr; }
namespace sead { class Heap; }

// 0x4 bytes, as far as is known
struct S_C_006F6D28_124
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_006005BC
{
    s32 unk0; // 0
};

// The console's main loop: waits for the display, calculates, draws both screens and copies them to the display buffers.
// 0x128 bytes, as far as is known
class sead::GameFrameworkCtr : public sead::GameFramework
{
public:
    SEAD_RTTI_OVERRIDE(sead::GameFrameworkCtr, sead::GameFramework);
    GameFrameworkCtr(s32 createArg); // 0010B880
    virtual sead::FrameBuffer* getMethodFrameBuffer(s32 methodType); // 0057F3D0 v18
    virtual void initRun(); // 00496674 v28
    virtual void run(); // 00496678 v2C
    virtual sead::MethodTreeMgr* createMethodTreeMgr(sead::Heap* heap); // 004964D4 v30
    virtual s32 vf5C() { return 0; } // never called: not in the game, v5C
    virtual void mainLoop(); // 004966D4 v60
    virtual void procFrame(); // 004960AC v64
    virtual void procDraw(); // 004967C4 v68
    virtual void procCalc(); // 00496734 v6C
    virtual void copyTopToDisplay(); // 005FF580 v70
    virtual void copyBottomToDisplay(); // 00496160 v74
    virtual void swapDisplayBuffers(); // 004961C4 v78
    virtual void waitForVSync(); // 00496238 v7C
    virtual void clearFrameBuffer(s32 methodType); // 004963A8 v80
    virtual s32 vf4C() { return 0; } // never called: not in the game, v4C

    s32 mTopBufferWidth; // 50
    s32 mTopBufferHeight; // 54
    s32 mBottomBufferWidth; // 58
    s32 mBottomBufferHeight; // 5C
    s32 mTopX; // 60
    s32 mTopY; // 64
    s32 mBottomX; // 68
    s32 mBottomY; // 6C
    s32 mVSyncsPerFrame; // 70
    u8 unk74[0x10]; // 74, the color that the screens are cleared with
    s32 mCmdlistBufferSize; // 84
    s32 mMaxCmdlistRequests; // 88
    sead::DefaultGfxMemoryMgrCtr* mGfxMemoryMgr; // 8C
    s32 mGfxMemoryMgrHeapSize; // 90
    s32 mDisplayBufferFormat; // 94
    u8 unk98[0x8];
    s32 mLastVSyncCount; // A0
    u8 unkA4[0x4];
    s64 mFrameTime; // A8
    sead::TickTime mFrameStartTick; // B0
    sead::TickTime mLastVSyncTick; // B8
    s32 unkC0; // C0
    s32 mTopDisplayBuffers[2]; // C4
    s32 mBottomDisplayBuffers[2]; // CC
    sead::RenderBuffer mRenderBuffer; // D4
    sead::FrameBuffer* mTopFrameBuffer; // 11C
    sead::FrameBuffer* mBottomFrameBuffer; // 120
    s32 mDisplayBufferIndex; // 124
};

namespace sead { void copyToDisplayBuffer(s32 displayBuffer, sead::RenderBuffer* renderBuffer, s32 x, s32 y, s32 transferMode, bool isFlipped); } // 004964F8
s32 allocateGraphicsMemory(GxMemoryArea area, GxMemoryUse use, s32 id, s32 size); // 0049663C
namespace sead { class Graphics; }
namespace sead { struct Color4f; }
namespace sead { void clearCurrentFrameBuffer(sead::Graphics* graphics, u32 flags, sead::Color4f* color, u8 stencil, f32 depth); } // 0049F3C4
void nngxBindDisplaybuffer(s32 buffer); // 005FF5DC
s32 nngxCheckVSync(s32 display); // 005FF6E4
void nngxClearCmdlist(); // 005FF760
void nngxGetDisplaybufferParameteri(s32 name, s32* value); // 006005BC

extern s64 sTicksPerSecond;
extern s32 data_0071545C;
extern nngx::Displaybuffer* sBoundDisplaybuffers[3];
extern s32 sUpperVBlankCount;
extern s32 sLowerVBlankCount;
