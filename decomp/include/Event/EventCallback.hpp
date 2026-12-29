#pragma once

#include "Types.hpp"

class EventCallback;
struct S_C_006EE328_1C;

// 0x4 bytes, as far as is known
class EventCallback
{
public:
    virtual void invoke() = 0; // v00

};

// 0x4 bytes, as far as is known
struct S_C_006EE328_1C
{
    s32* unk0; // 0
};
