#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CameraLimitArea;
struct S_C_00726684_0;

// 0x10 bytes, as far as is known
struct S_C_00726684_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
class CameraLimitArea
{
public:
    SEAD_RTTI_BASE(CameraLimitArea);
};
