#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class IndexStream; } }

// The indices of a mesh.
// 0xc bytes, as far as is known
class nn::gr::IndexStream
{
public:
    IndexStream() : mAddress(0), mCount(0), mIsByte(false) {}
    s32 mAddress; // 0
    s32 mCount; // 4
    u8 mIsByte; // 8
    u8 unk9[0x3];
};
