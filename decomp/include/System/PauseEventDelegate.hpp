#pragma once

#include "Types.hpp"

struct S_C_006F5930_14;
struct S_C_006F5930_18;
namespace sead { class MethodTreeNode; }
namespace sead { class PauseEventDelegate; }

// 0x14 bytes, as far as is known
struct S_C_006F5930_14
{
    u8 unk0[0x10];
    sead::MethodTreeNode* unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_C_006F5930_18
{
    u8 unk0[0x10];
    S_C_006F5930_18* unk10; // 10
};

// 0x4 bytes, as far as is known
class sead::PauseEventDelegate
{
public:
    s32* unk0; // 0
};
