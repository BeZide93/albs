#pragma once

#include "Types.hpp"

struct S_0010DC6C;
namespace nn { namespace fnd { class UnitHeap; } }

// 0xc bytes, as far as is known
struct S_0010DC6C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace nn { namespace fs { s32 getRomRequiredMemorySize(s32 maxFile, s32 maxDirectory, bool isCacheUsed, void* path); } } // 0010DC6C
namespace nn { namespace fs { s32 mountRom(const char* archiveName, s32 maxFile, s32 maxDirectory, void* memory, u32 memorySize, bool isCacheUsed); } } // 0010DDF0

extern u8 data_006EFAFC[];
extern nn::fnd::UnitHeap sFileStorageUnitHeap;
