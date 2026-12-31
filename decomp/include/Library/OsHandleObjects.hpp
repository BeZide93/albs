#pragma once

#include "Types.hpp"

class Event;
struct S_001023E8_0;
struct S_003CDBD8;
struct S_003CDC58;
namespace nn { namespace os { class AddressSpaceManager; } }
namespace nn { namespace os { class AutoStackManager; } }
namespace nn { namespace os { class Event; } }

// An event of the system, by its handle.
// 0x4 bytes, as far as is known
class nn::os::Event
{
public:
    Event(); // 003CDBA4
    ~Event(); // 003CDBB0

    s32 mHandle; // 0
};

// 0x4 bytes, as far as is known
struct S_003CDBD8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003CDC58
{
    s32 unk0; // 0
};

// Gives threads their stacks and takes them back when the threads end.
// 0xc bytes, as far as is known
class nn::os::AutoStackManager
{
public:
    ~AutoStackManager(); // 003CDB48

    S_001023E8_0* unk0; // 0
    s32 mHandle; // 4
    bool mIsInitialized; // 8
    u8 unk9[0x3];
};

namespace nn { namespace os { s32* closeHandle(s32* handle); } } // 003CDBD8
namespace nn { namespace os { s32* closeHandle_003CDC58(s32* handle); } } // 003CDC58

extern nn::os::AddressSpaceManager sSharedMemorySpace;
