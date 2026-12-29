#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_004FC5F8;

// 0x8 bytes, as far as is known
class FlowFileEntry
{
public:
    FlowFileEntry(); // 004AF178
    void copyFrom(S_004FC5F8* other); // 0058FB74

    sead::SafeString* mName; // 0
    s8 mArchive; // 4
    u8 unk5[0x3];
};
