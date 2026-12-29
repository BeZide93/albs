#pragma once

#include "Types.hpp"

namespace nn { namespace cec { class RawMessageId; } }

// A message's id as it lies in a file, without a constructor.
// 0x8 bytes, as far as is known
class nn::cec::RawMessageId
{
public:
    s32 mWords[2]; // 0
};
