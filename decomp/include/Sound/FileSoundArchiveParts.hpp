#pragma once

#include "Types.hpp"

struct S_003C8B84;
struct S_003C8B84_0;
namespace nw { namespace snd { class FileSoundArchive; } }

// 0x4 bytes, as far as is known
struct S_003C8B84
{
    S_003C8B84_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_003C8B84_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

namespace nn { namespace fs { s32 setFilePriority(void* file, s32 priority); } } // 003C8B84
namespace nw { namespace snd { void onFileStreamError(s32 result, nw::snd::FileSoundArchive* archive); } } // 00410CBC
