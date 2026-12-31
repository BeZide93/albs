#pragma once

#include "Types.hpp"

struct S_003C9A1C;
struct S_003C9A4C;
struct S_003C9A84;
struct S_003C9ADC;
struct S_003C9B68;
struct S_003C9B68_;

// 0x4 bytes, as far as is known
struct S_003C9A1C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C9A4C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C9A84
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C9ADC
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C9B68
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003C9B68_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

namespace nn { namespace fs { s32 cmdSetFilePriority(s32* file, s32 priority); } } // 003C9A1C
namespace nn { namespace fs { s32 cmdOpenLinkFile(s32* file, s32* outFile); } } // 003C9A4C
namespace nn { namespace fs { s32 cmdReadFile(s32* file, s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size); } } // 003C9A84
namespace nn { namespace fs { s32 cmdCloseFile(s32* file); } } // 003C9ADC
namespace nn { namespace fs { s32 cmdWriteFile(s32* file, s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, s32 flags); } } // 003C9B08
namespace nn { namespace fs { s32 cmdGetFileSize(s32* file, s32* outSize); } } // 003C9B68
