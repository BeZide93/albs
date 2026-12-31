#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

namespace sead { class OffsetListHead; }

// A list whose nodes lie at a fixed offset in their objects; the offset is -1 until it is set.
// 0x10 bytes, as far as is known
class sead::OffsetListHead : public sead::ListImpl
{
public:
    OffsetListHead() : mOffset(-1) {} // 0010BDD8

    s32 mOffset; // C
};
