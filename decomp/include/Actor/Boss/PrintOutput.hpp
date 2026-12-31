#pragma once

#include "Types.hpp"

namespace sead { class PrintOutput; }

// 0x4 bytes, as far as is known
class sead::PrintOutput
{
public:
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual void print(const char* text, s32 length) = 0; // v08

};
