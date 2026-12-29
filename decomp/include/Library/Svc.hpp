#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_001062E0;
struct S_001062E0_;
struct S_00106358;
struct S_00106370;
struct S_0010639C;
struct S_0010639C_;
struct S_001064D0_C;
namespace nn { namespace os { class AutoStackManager; } }
namespace nngx { class Buffer; }
namespace nngx { class TextureImage; }

// 0x4 bytes, as far as is known
struct S_001062E0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001062E0_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00106358
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00106370
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010639C
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_001064D0_C
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0xc bytes, as far as is known
struct S_0010639C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x44 bytes, as far as is known
class nngx::TextureImage
{
public:
    s32 mAddress; // 0
    s32 mMainMemoryAddress; // 4
    s32 unk8; // 8
    u8 unkC[0x30];
    s32 mArea; // 3C
    s32 mId; // 40
};

namespace nngx { void detachImage(nngx::TextureImage* image); } // 00106030
void nngxSetDisplayMode(s32 mode); // 001060C0
namespace nngx { void freeImage(s32 usage, nngx::TextureImage* image); } // 00106108
namespace nngx { void freeBuffer(nngx::Buffer* buffer); } // 001061F0
namespace nn { namespace os { void copyThreadParameter_001062E0(s32* in, s32* out); } } // 001062E0
namespace nn { namespace os { void invokeThreadFunction_001062F0(s32 function, s32* parameter); } } // 001062F0
namespace nn { namespace os { void destroyThreadParameter_001062FC(); } } // 001062FC
namespace nn { namespace os { void initializeThreadEnvironment(); } } // 00106300
namespace nn { namespace os { void initializeFpu(); } } // 00106314
namespace nn { namespace os { s32 destructAutoStack(s32 stackBottom); } } // 00106320
namespace nn { namespace os { void waitCycles(s32 count); } } // 00106348
namespace nn { namespace svc { s32 connectToPort(s32* outSession, s32 portName); } } // 00106358
namespace nn { namespace svc { s32 getProcessId(s32* outId, s32 process); } } // 00106370
namespace nn { namespace os { void yieldThread(); } } // 00106388
namespace nn { namespace svc { s32 sleepThread(s32 nanosecondsLow, s32 nanosecondsHigh); } } // 00106394
namespace nn { namespace svc { s32 waitSynchronizationN(s32* outIndex, s32* handles, s32 count, s32 isWaitAll, s32 timeoutLow, s32 timeoutHigh); } } // 0010639C

extern nn::os::AutoStackManager* sAutoStackManager;
