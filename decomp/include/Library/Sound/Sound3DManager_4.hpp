#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class Sound3DManager_4; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }

// 0x4 bytes, as far as is known
class nw::snd::Sound3DManager_4
{
public:
    virtual void sf00_4() = 0; // v00
    virtual void sf04_4() = 0; // v04
    virtual void* allocAmbientArg(u32 size) = 0; // v08
    virtual void freeAmbientArg(void* arg, nw::snd::internal::BasicSound* sound) = 0; // v0C

};
