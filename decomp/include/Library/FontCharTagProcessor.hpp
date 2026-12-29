#pragma once

#include "Types.hpp"

namespace nw { namespace font { class CharTagProcessor; } }

// For text of 1-byte characters, which the game has none of; only its destructor is left.
// 0x4 bytes, as far as is known
class nw::font::CharTagProcessor
{
public:
    CharTagProcessor(); // 006806F0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual ~CharTagProcessor(); // 00680700 v04

};
