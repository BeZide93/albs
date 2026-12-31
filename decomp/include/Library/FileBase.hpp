#pragma once

#include "Library/FileIo.hpp"
#include "Library/LinearTextureFormat.hpp"
#include "Types.hpp"

struct S_003C9C94;
struct S_003C9DCC;
struct S_003C9E74;
namespace nn { namespace fs { class FileStream; } }

// 0x4 bytes, as far as is known
struct S_003C9C94
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C9DCC
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_003C9E74
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// A file that can be read and written; it has the tables of an input and an output stream.
// 0x1c bytes, as far as is known
class nn::fs::FileStream
{
public:
    ~FileStream(); // 003C7AB0
    s32 trySetPosition(s32 a1, s32 positionLow, s32 positionHigh, s32 origin); // 003C7A80
    s32 tryWrite(s32* outSize, void* buffer, s32 size, bool isFlushed); // 003C7A98
    s32 tryRead(s32* outSize, void* buffer, s32 size); // 003C9C8C

    s32 unk0; // 0
    s32 unk4; // 4
    nn::fs::FileBase mFileBase; // 8
};

namespace nn { namespace fs { s32 checkInitialized(); } } // 003C9BCC
void func_003C9E74(S_003C9E74* a0); // 003C9E74
namespace nn { namespace gd { s32 convertLinearTexture(LinearTextureFormat format, u32 width, u32 height, void* source, void* destination, s32* outBlockFormat); } } // 003C9E8C
namespace nn { namespace gd { s32 reportError(s32 result, const char* text); } } // 003CA35C
