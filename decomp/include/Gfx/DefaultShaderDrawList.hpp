#pragma once

#include "System/Container.hpp"

// 0x1c bytes, as far as is known
class DefaultShaderDrawList : public sead::PtrArrayImpl
{
public:
    DefaultShaderDrawList(); // 00688BD4

    void* mBuffer[4]; // C
};
