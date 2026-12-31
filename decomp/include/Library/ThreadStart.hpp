#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class CommandBuffer;
struct S_00103BF0;
struct S_00103BF0_;
struct S_00103C68;
struct S_00103C80;
struct S_00103C80_;
struct S_00103CA4;
namespace nn { namespace os { class AddressSpaceManager; } }
namespace nn { namespace os { class SharedMemoryBlock; } }
namespace sead { class TaskBase; class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_00103BF0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00103BF0_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00103C68
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00103C80
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00103CA4
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
class CommandBuffer
{
public:
    void construct(); // 00103D1C

    s32 mNum; // 0
    s32 mMax; // 4
    s32* mCommands; // 8
};

// Hands out the addresses of one region to memory blocks.
// 0x18 bytes, as far as is known
class nn::os::AddressSpaceManager
{
public:
    void initialize(s32 address, s32 size); // 00103B8C
    s32 allocate(nn::os::SharedMemoryBlock* block, s32 size, s32 gap); // 001082BC
    void free(nn::os::SharedMemoryBlock* block); // 0010C0F8

    s32 mBegin; // 0
    s32 mEnd; // 4
    nn::os::SharedMemoryBlock* mBlocks; // 8
    nn::os::CriticalSection mLock; // C
};

// 0x14 bytes, as far as is known
struct S_00103C80_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

namespace nn { namespace os { void copyThreadParameter(s32* in, s32* out); } } // 00103BF0
namespace nn { namespace os { void invokeThreadFunction(s32 function, s32* parameter); } } // 00103C00
namespace nn { namespace os { void destroyThreadParameter(); } } // 00103C0C
sead::TaskBase* createTaskRoot(sead::TaskConstructArg* arg); // 00103C10
namespace nn { namespace svc { s32 createEvent(s32* outHandle, s32 resetType); } } // 00103C68
namespace nn { namespace svc { s32 createThread(s32* outHandle, s32 entry, s32 arg, s32 stackBottom, s32 priority, s32 processor); } } // 00103C80
namespace nn { namespace svc { s32 getResourceLimit(s32* outHandle, s32 process); } } // 00103CA4
s32 getStringLength(const char* text); // 00103CBC
