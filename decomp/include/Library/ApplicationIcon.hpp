#pragma once

#include "Types.hpp"

namespace nn { namespace cfg { class ApplicationIcon; } }

// The file "icon" of a program: its titles, settings and pictures.
// 0x2030 bytes, as far as is known
class nn::cfg::ApplicationIcon
{
public:
    nn::cfg::ApplicationIcon* unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x2024];
    u8 mEulaVersionLow; // 202C
    u8 mEulaVersionHigh; // 202D
    u8 unk202E[0x2];
};

void func_003C7ED8(); // 003C7ED8
void func_003C7EE8(); // 003C7EE8
namespace nn { namespace cfg { s32 readApplicationIcon(nn::cfg::ApplicationIcon* out); } } // 003C7EEC
