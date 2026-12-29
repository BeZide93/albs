#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class GroupInfo; } }

// 0x8 bytes, as far as is known
class nw::snd::GroupInfo
{
public:
    u32 mFileId; // 0
    s32 mFileSize; // 4
};
