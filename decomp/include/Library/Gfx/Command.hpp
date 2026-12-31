#pragma once

#include "Types.hpp"

namespace nn { namespace gxlow { class Command; } }

// 0x20 bytes, as far as is known
class nn::gxlow::Command
{
public:
    s32 mHeader; // 0
    s32 mArgs[7]; // 4
};
