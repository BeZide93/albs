#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_001020C4;
struct S_0010412C;
struct S_00104244;
namespace nn { namespace os { class LightEvent; } }
namespace nn { namespace os { class Thread; } }

// 0x4 bytes, as far as is known
struct S_0010412C
{
    S_001020C4* unk0; // 0
};

// 0x8 bytes, as far as is known
class nn::os::LightEvent
{
public:
    void initialize(bool isManualReset); // 00104164
    void clearSignal(); // 0010A8D4
    void wait(); // 0010A7BC
    void signal(); // 001080D4
    bool tryWait(); // 0010A884

    s32 unk0; // 0
    u8 unk4[0x4];
};

// 0x20 bytes, as far as is known
struct S_00104244
{
    u8 unk0[0x20];
};

// A thread by its handle.
// 0x8 bytes, as far as is known
class nn::os::Thread
{
public:
    ~Thread(); // 003CDC00
    void join(); // 0010C180

    s32 mHandle; // 0
    bool mIsJoined; // 4
    u8 unk5[0x3];
};

namespace nn { namespace fs { s32 cmdInitializeWithSdkVersion(s32* session, s32 version); } } // 0010412C
namespace nn { namespace os { void clearThreadLocalStorage(); } } // 00104198
namespace nn { namespace os { s32 initializeThreadLibrary(); } } // 001041E4
namespace nn { namespace os { s32 startThread(s32 thread, s32 typeInfo, s32 function, s32 param, s32 stackBottom, s32 priority, s32 processor, s32 isAutoStack); } } // 00104248
