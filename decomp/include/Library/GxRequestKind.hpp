#pragma once

#include "Types.hpp"

enum GxRequestKind : u8
{
    cGxRequestKind_Dma = 0,
    cGxRequestKind_3D = 1,
    cGxRequestKind_MemoryFill = 2,
    cGxRequestKind_DisplayTransfer = 3,
    cGxRequestKind_TextureCopy = 4,
};
