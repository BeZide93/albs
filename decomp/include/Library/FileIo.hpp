#pragma once

#include "Types.hpp"

struct S_003C8908;
struct S_003C8908_;
struct S_003C8968;
struct S_003C8968_;
struct S_003C8968__0;
namespace nn { namespace fs { class FileBase; } }

// The lowest bit of the file's address says that something still has to be flushed.
// 0x14 bytes, as far as is known
class nn::fs::FileBase
{
public:
    s32 tryWrite(s32* outSize, void* buffer, s32 size, bool isFlushed); // 003C9DCC
    s32 tryRead(s32* outSize, void* buffer, s32 size); // 003C9C94
    s32 trySetPosition(s32 a1, s32 positionLow, s32 positionHigh, s32 origin); // 003C9D1C
    s32 tryFlush(); // 003C8BA4
    s32 tryOpen(const char16* path, s32 openMode); // 003C8874
    s32 tryGetSize(s32* outSize); // 0056137C
    s32 trySetPositionFromStart(s32 a1, s32 positionLow, s32 positionHigh); // 003C9BEC

    s32 mFile; // 0
    s32 mPosition[2]; // 4
    s32 mSize[2]; // C
};

// 0x4 bytes, as far as is known
struct S_003C8908_
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C8968_
{
    S_003C8968__0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003C8968__0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003C8908
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C8968
{
    s32 unk0; // 0
};

namespace nn { namespace fs { s32 readFile(s32* outSize, void* file, s32 positionLow, s32 positionHigh, void* buffer, s32 size); } } // 003C8908
namespace nn { namespace fs { s32 writeFile(s32* outSize, void* file, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed); } } // 003C8968
namespace nn { namespace fs { s32 tryCreateFile(const char16* path, s32 a1, s32 sizeLow, s32 sizeHigh); } } // 003C89CC
namespace nn { namespace fs { s32 tryDeleteFile(const char16* path); } } // 003C8A48
