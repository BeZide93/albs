#pragma once

#include "Types.hpp"

namespace nn { namespace fs { class IStream; } }

// 0x4 bytes, as far as is known
class nn::fs::IStream
{
public:
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual void close() = 0; // v08
    virtual s32 vf0C() = 0; // v0C
    virtual s32 vf10() = 0; // v10
    virtual s32 vf14() = 0; // v14
    virtual s32 vf18() = 0; // v18
    virtual s32 vf1C() = 0; // v1C
    virtual s32 vf20() = 0; // v20
    virtual s32 vf24() = 0; // v24
    virtual s32 tryRead(s32* outReadSize, void* buffer, u32 size) = 0; // v28
    virtual s32 vf2C() = 0; // v2C
    virtual s32 vf30() = 0; // v30
    virtual s32 tryWrite(s32* outWrittenSize, void* buffer, u32 size, bool isFlushed) = 0; // v34

};
