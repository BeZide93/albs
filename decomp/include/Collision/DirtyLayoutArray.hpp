#pragma once

#include "System/Container.hpp"

// 0x28c bytes, as far as is known
class DirtyLayoutArray : public sead::PtrArrayImpl
{
public:
    DirtyLayoutArray(); // 00688BA4

    void* mBuffer[160]; // C
};
