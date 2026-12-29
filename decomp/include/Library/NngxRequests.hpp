#pragma once

#include "Library/GxRequestKind.hpp"
#include "Types.hpp"

struct S_00601F38_20;
struct S_00602214__34;
namespace nngx { class Cmdlist; }
namespace nngx { class Request; }

// One job for the graphics hardware. What the parameters are depends on the kind; for 3D commands they are address, size and flags.
// 0x1c bytes, as far as is known
class nngx::Request
{
public:
    GxRequestKind mKind; // 0
    bool mIsCallbackEnabled; // 1
    bool mIsLast; // 2
    u8 unk3[0x1];
    s32 mParameters[6]; // 4
};

// 0x4 bytes, as far as is known
struct S_00601F38_20
{
    u8 unk0[0x4];
};

// A buffer of register commands and the requests that are made of it. Commands from the split offset on belong to no request yet.
// 0x44 bytes, as far as is known
class nngx::Cmdlist
{
public:
    s32 mId; // 0
    s32 mBuffer; // 4
    s32 mBufferSize; // 8
    s32 mUsedSize; // C
    s32 mSavedOffset; // 10
    s32 mSplitOffset; // 14
    nngx::Request* mRequests; // 18
    s32 mMaxRequests; // 1C
    s32 mNumRequests; // 20
    s32 mNumStartedRequests; // 24
    s32 mNumFinishedRequests; // 28
    s32 mRunMode; // 2C
    s32 mSizeBeforeJump; // 30
    s32 mLastJump; // 34
    void* mCallback; // 38
    bool mIsCallbackForAll; // 3C
    bool mIsCacheFlushSkipped; // 3D
    u8 unk3E[0x2];
    nngx::Cmdlist* mNext; // 40
};

// 0xc bytes, as far as is known
struct S_00602214__34
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

namespace nngx { void addMemoryFillRequest(nngx::Cmdlist* cmdlist, s32 address0, s32 size0, s32 value0, s32 bits0, s32 address1, s32 size1, s32 value1, s32 bits1); } // 00601F38
namespace nngx { void on3DCommandsDone(); } // 0060206C
namespace nngx { void onUpperVBlank(); } // 006020AC
namespace nngx { void onLowerVBlank(); } // 006020F0
namespace nngx { void onDisplayTransferDone(); } // 00602138
namespace nngx { void onMemoryFill0Done(); } // 0060213C
namespace nngx { void onMemoryFill1Done(); } // 00602140
namespace nngx { void finishRequest(); } // 00602148
namespace nngx { void finishJump(nngx::Cmdlist* cmdlist, nngx::Request* request); } // 00602214
namespace nngx { s32 startNextRequests(); } // 0060226C

extern s32 sMaxRequestsInFlight;
extern bool sIsStopRequested;
