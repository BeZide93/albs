#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class GroupInfoRecord; } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::GroupInfoRecord
{
public:
    u32 mFileId; // 0
};
