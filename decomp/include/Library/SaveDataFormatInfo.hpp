#pragma once

#include "Types.hpp"

struct S_003C7DEC;
struct S_003C7DEC_;

// 0x4 bytes, as far as is known
struct S_003C7DEC_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003C7DEC
{
    s32 unk0; // 0
};

namespace nn { namespace fs { s32 getSaveDataFormatInfo(s32* outFileNumMax, s32* outDirectoryNumMax, bool* outIsDuplicateAll); } } // 003C7DEC
