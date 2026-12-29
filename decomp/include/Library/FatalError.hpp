#pragma once

#include "Types.hpp"

struct S_0010467C_2C;
struct S_0010467C_30;
struct S_00104710;
struct S_00104710_;
struct S_00104710__;
struct S_00104710___;
struct S_00104710____;
struct S_00104710_____;
namespace nn { namespace err { class FatalErrorInfo; } }
namespace nn { namespace fnd { class ExpHeapHead; } }

// 0x4 bytes, as far as is known
struct S_00104710
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00104710_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00104710__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00104710___
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00104710____
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00104710_____
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0010467C_30
{
    u8 unk0[0xc];
    S_0010467C_2C* unkC; // C
};

// 0xc bytes, as far as is known
struct S_0010467C_2C
{
    u8 unk0[0x8];
    S_0010467C_30* unk8; // 8
};

// 0x80 bytes, as far as is known
class nn::err::FatalErrorInfo
{
public:
    u8 mType; // 0
    u8 mRevisionHigh; // 1
    u16 mRevisionLow; // 2
    s32 mResult; // 4
    s32 mAddress; // 8
    s32 mProcessId; // C
    u8 unk10[0x70];
};

namespace nn { namespace err { s32 sendFatalError(nn::err::FatalErrorInfo* info); } } // 00104560
namespace nn { namespace fnd { nn::fnd::ExpHeapHead* createExpHeap(nn::fnd::ExpHeapHead* head, s32 address, s32 size, s32 flags); } } // 0010467C
namespace nn { namespace hid { s32 cmdGetIpcHandles(s32* sharedMemory, s32* padEvent, s32* touchEvent, s32* accelerometerEvent, s32* gyroscopeEvent, s32* debugPadEvent); } } // 00104710
namespace nn { namespace ndm { s32 suspendDaemons(s32 mask); } } // 00104788
