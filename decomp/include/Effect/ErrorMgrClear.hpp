#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

namespace xlink { class ErrorMgr; }
namespace xlink { class UserResourceNodeELink; }

// The last errors of the effect link, to be shown on the screen.
// 0x3c8 bytes, as far as is known
class xlink::ErrorMgr
{
public:
    void add(u8 type, xlink::UserResourceNodeELink* user, const char* message); // 00111C58
    void clear(xlink::UserResourceNodeELink* user); // 004A3C5C

    u8 unk0[0x4];
    sead::BufferedSafeString unk4; // 4
    u8 unk10[0x3b4];
    s32 mCallback; // 3C4
};
