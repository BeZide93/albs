#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nn { namespace fnd { class ExpHeapBlock; } }
namespace nn { namespace fnd { class ExpHeapBlockLists; } }

// The free and the used blocks of a heap, and how it looks for a free one.
// 0x18 bytes, as far as is known
class nn::fnd::ExpHeapBlockLists
{
public:
    nn::fnd::ExpHeapBlock* mFirstFree; // 0
    nn::fnd::ExpHeapBlock* mLastFree; // 4
    nn::fnd::ExpHeapBlock* mFirstUsed; // 8
    nn::fnd::ExpHeapBlock* mLastUsed; // C
    u16 mGroupId; // 10
    u16 mAllocMode; // 12
    bool mUsesMarginOfAlignment; // 14
    u8 unk15[0x3];
};

// 0x10 bytes, as far as is known
class nn::fnd::ExpHeapBlock
{
public:
    u16 mSignature; // 0
    u16 mAttribute; // 2
    u32 mSize; // 4
    nn::fnd::ExpHeapBlock* mPrev; // 8
    nn::fnd::ExpHeapBlock* mNext; // C
};

namespace nn { namespace svc { void breakProgram(s32 reason); } } // 0010D0EC
namespace nn { namespace fs { s32 getRomRequiredMemorySize(s32 maxFile, s32 maxDirectory, bool isCacheUsed); } } // 0010D0F4
namespace nn { namespace fs { s32* getUserSession(); } } // 0010D11C
namespace nn { namespace fs { void mountRom(s32 maxFile, s32 maxDirectory, void* memory, u32 memorySize, bool isCacheUsed); } } // 0010D150
namespace nn { namespace fnd { void* convertFreeBlockToUsedBlock(nn::fnd::ExpHeapBlockLists* lists, nn::fnd::ExpHeapBlock* freeBlock, void* memory, s32 size, s32 isFromTail); } } // 0010D18C
