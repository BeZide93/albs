#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_0010818C_5C;
struct S_0010818C_8;
struct S_00108784;
namespace nn { namespace err { class FatalErrorInfo; } }
namespace nn { namespace os { class CriticalSection; } }

// 0x8 bytes, as far as is known
struct S_00108784
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0010818C_8
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_0010818C_5C
{
    u8 unk0[0x40];
};

// The 3DS library's recursive lock.
// 0xc bytes, as far as is known
class nn::os::CriticalSection
{
public:
    void initialize(); // 0010DEB0
    void enter(); // 0010C0C0
    void leave(); // 0010C160
    bool tryLock(); // 003CD764
    bool tryEnter(); // 003CD8E8

    s32 mLock; // 0
    s32 mOwner; // 4
    s32 mLockCount; // 8
};

namespace nn { namespace os { void initializeSimpleLock(s32* lock); } } // 0010818C
namespace nn { namespace cfg { void finalizeSystemService(s32 a0, const char* a1, s32 a2); } } // 0010846C
namespace nn { namespace cfg { void finalizeInitService(s32 a0, const char* a1, s32 a2); } } // 001084D4
namespace nn { namespace cfg { s32 initializeSystemService(); } } // 00108534
namespace nn { namespace cfg { s32 initializeInitService(); } } // 001085B0
namespace nn { namespace cfg { s32 getConfig(void* out, s32 size, s32 block); } } // 00108630
namespace nn { namespace cfg { s32 cmdGetConfig(void* out, s32 size, s32 block); } } // 00108634
namespace nn { namespace dsp { void wakeUpIfPending(); } } // 00108680
namespace nn { namespace err { s32 throwUnlessStatus(s32 result, s32 address); } } // 0010873C
namespace nn { namespace err { s32 cmdThrow(s32* session, nn::err::FatalErrorInfo* info); } } // 00108784
namespace nn { namespace srv { s32 cmdGetServiceHandle(s32* outHandle, const char* name, s32 nameLength, s32 flags); } } // 00108878

extern s32 sCfgSession;
extern s32 sCfgInitSession;
extern s32 sCfgSystemSession;
